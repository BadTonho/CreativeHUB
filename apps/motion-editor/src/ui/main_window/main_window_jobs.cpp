#include "ui/translation_helpers.h"
#include "main_window.h"
#include "main_window_support.h"

#include "persistence/motion_document_store.h"
#include "ui/dialogs/audio_keyframe_dialog.h"
#include "ui/workers/audio_keyframe_generation.h"
#include "export/motion_video_export.h"
#include "ui/media_pool/media_pool_widget.h"
#include "ui/dialogs/motion_video_export_dialog.h"
#include "ui/dialogs/motion_png_sequence_export_dialog.h"
#include "ui/timeline/timeline_navigator.h"
#include "settings/gpu_composition_preferences.h"

#include <creative_suite/animation/animation.h>
#include <creative_suite/composition/opengl_frame_compositor.h>
#include <creative_suite/diagnostics/logger.h>

#include <QFileDialog>
#include <QFileInfo>
#include <QDir>
#include <QMessageBox>
#include <QMetaObject>
#include <QOffscreenSurface>
#include <QPointer>
#include <QProgressDialog>
#include <QSaveFile>
#include <QStatusBar>
#include <QStandardPaths>
#include <QTimer>

#include <algorithm>
#include <atomic>
#include <filesystem>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <type_traits>
#include <vector>

namespace motion::ui {
using creative_suite::animation::TransformProperty;
using detail::pathFromQString;
using detail::pathForLog;

void MainWindow::startVideoExport()
{
    finishPendingTransformEdit();
    finishPendingContentEdit();
    if (!document_ || !media_pool_ || export_worker_ || audio_keyframe_worker_) return;

    // A linked publication transmits only the last saved revision, never unsaved in-memory edits,
    // whether it was started by Save, by a linked-image refresh, or by Export Video.
    const bool linked_publication = linked_handoff_.has_value();
    if (linked_publication && !saved_data_.has_value()) {
        statusBar()->showMessage(MotionUiTranslation::tr(
            "Save the composition to publish it to the Video Editor."), 7000);
        return;
    }
    std::optional<MotionExportSettings> export_settings;
    if (linked_publication) {
        const auto& handoff = *linked_handoff_;
        const auto& saved = saved_data_->composition;
        export_settings = MotionExportSettings{
            detail::pathFromQString(handoff.published_output_path),
            handoff.container.toUtf8().toStdString(),
            handoff.codec.toUtf8().toStdString(),
            saved.canvas_size.width,
            saved.canvas_size.height,
            saved.frame_rate,
            handoff.bitrate_mbps};
    } else {
        MotionVideoExportDialog dialog(document_->canvasSize(), document_->frameRate(), this);
        if (dialog.exec() != QDialog::Accepted) return;
        export_settings = dialog.exportSettings();
    }
    if (!export_settings.has_value()) return;
    if (linked_publication) {
        linked_publication_pending_ = false;
        setLinkedPublicationMarker(true);
    }

    const bool gpu_composition_enabled = motion::settings::gpuCompositionEnabled();
    gpu_export_surface_.reset();
    if (gpu_composition_enabled) {
        gpu_export_surface_ =
            creative_suite::composition::OpenGlFrameCompositor::createSurface();
    }

    MotionExportSnapshot snapshot;
    if (linked_publication) {
        const auto& saved = *saved_data_;
        snapshot.canvas_size = saved.composition.canvas_size;
        snapshot.frame_rate = saved.composition.frame_rate;
        snapshot.layers = saved.layers;
        snapshot.masks = saved.masks;
    } else {
        snapshot.canvas_size = document_->canvasSize();
        snapshot.frame_rate = document_->frameRate();
        snapshot.layers = document_->layers();
        snapshot.masks = document_->masks();
    }
    for (const auto& layer : snapshot.layers) {
        if (layer.kind == model::LayerKind::Image) {
            const auto linked = linked_image_frames_.find(layer.id);
            snapshot.still_frames.emplace(layer.id,
                linked == linked_image_frames_.end()
                    ? media_pool_->sharedFirstFrameForPath(layer.source_path)
                    : linked->second);
        }
    }

    export_progress_ = new QProgressDialog(
        MotionUiTranslation::tr("Preparing video export..."), MotionUiTranslation::tr("Cancel"), 0, 100, this);
    export_progress_->setObjectName(QStringLiteral("motion-export-progress"));
    export_progress_->setWindowTitle(MotionUiTranslation::tr("Export Video"));
    export_progress_->setWindowModality(Qt::NonModal);
    export_progress_->setAutoClose(false);
    export_progress_->setAutoReset(false);
    export_progress_->setValue(0);
    connect(export_progress_, &QProgressDialog::canceled, this, [this] {
        if (!export_worker_) return;
        export_worker_->cancel();
        export_progress_->setLabelText(MotionUiTranslation::tr("Canceling video export..."));
        export_progress_->setCancelButton(nullptr);
    });

    QPointer<MainWindow> owner(this);
    export_worker_ = std::make_unique<MotionExportWorker>(
        this, std::move(snapshot), *export_settings,
        [owner](int progress) {
            if (!owner.isNull() && owner->export_progress_ != nullptr) {
                owner->export_progress_->setLabelText(
                    MotionUiTranslation::tr("Rendering video... %1%").arg(progress));
                owner->export_progress_->setValue(progress);
            }
        },
        [owner](MotionExportResult result) mutable {
            if (!owner.isNull()) owner->finishExport(std::move(result));
        },
        MotionExportRenderOptions{
            gpu_composition_enabled,
            gpu_export_surface_.get()});
    updateDocumentState();
    export_progress_->show();
    export_worker_->start();
}

void MainWindow::startPngSequenceExport()
{
    finishPendingTransformEdit();
    finishPendingContentEdit();
    if (!document_ || !media_pool_ || export_worker_ || audio_keyframe_worker_) return;

    QString initial_parent;
    QString initial_name = QStringLiteral("Motion_Sequence");
    if (document_path_) {
        const QFileInfo document_info(detail::pathForDisplay(*document_path_));
        initial_parent = document_info.absolutePath();
        const auto composition_name = document_info.completeBaseName();
        if (!composition_name.isEmpty())
            initial_name = composition_name + QStringLiteral("_frames");
    }
    if (initial_parent.isEmpty() || !QFileInfo(initial_parent).isDir())
        initial_parent = QStandardPaths::writableLocation(QStandardPaths::PicturesLocation);
    if (initial_parent.isEmpty() || !QFileInfo(initial_parent).isDir())
        initial_parent = QDir::homePath();

    MotionPngSequenceExportDialog dialog(initial_parent, initial_name, this);
    if (dialog.exec() != QDialog::Accepted) return;
    const auto settings = dialog.exportSettings();
    if (!settings) return;

    MotionExportSnapshot snapshot;
    snapshot.canvas_size = document_->canvasSize();
    snapshot.frame_rate = document_->frameRate();
    snapshot.layers = document_->layers();
    snapshot.masks = document_->masks();
    for (const auto& layer : snapshot.layers) {
        if (layer.kind == model::LayerKind::Image) {
            const auto linked = linked_image_frames_.find(layer.id);
            snapshot.still_frames.emplace(layer.id,
                linked == linked_image_frames_.end()
                    ? media_pool_->sharedFirstFrameForPath(layer.source_path)
                    : linked->second);
        }
    }

    const bool gpu_composition_enabled = motion::settings::gpuCompositionEnabled();
    gpu_export_surface_.reset();
    if (gpu_composition_enabled) {
        gpu_export_surface_ =
            creative_suite::composition::OpenGlFrameCompositor::createSurface();
    }

    export_progress_ = new QProgressDialog(
        MotionUiTranslation::tr("Preparing PNG sequence export..."),
        MotionUiTranslation::tr("Cancel"), 0, 100, this);
    export_progress_->setObjectName(QStringLiteral("motion-export-progress"));
    export_progress_->setWindowTitle(MotionUiTranslation::tr("Export PNG Sequence"));
    export_progress_->setWindowModality(Qt::NonModal);
    export_progress_->setAutoClose(false);
    export_progress_->setAutoReset(false);
    export_progress_->setValue(0);
    connect(export_progress_, &QProgressDialog::canceled, this, [this] {
        if (!export_worker_) return;
        export_worker_->cancel();
        export_progress_->setLabelText(MotionUiTranslation::tr(
            "Canceling PNG sequence export..."));
        export_progress_->setCancelButton(nullptr);
    });

    QPointer<MainWindow> owner(this);
    export_worker_ = std::make_unique<MotionExportWorker>(
        this, std::move(snapshot), *settings,
        [owner](int progress) {
            if (!owner.isNull() && owner->export_progress_ != nullptr) {
                owner->export_progress_->setLabelText(
                    MotionUiTranslation::tr("Rendering PNG frames... %1%").arg(progress));
                owner->export_progress_->setValue(progress);
            }
        },
        [owner](MotionExportResult result) mutable {
            if (!owner.isNull()) owner->finishExport(std::move(result));
        },
        MotionExportRenderOptions{
            gpu_composition_enabled,
            gpu_export_surface_.get()});
    updateDocumentState();
    export_progress_->show();
    export_worker_->start();
}

void MainWindow::startLinkedPublication()
{
    if (!linked_handoff_.has_value()) return;
    linked_publication_pending_ = true;
    setLinkedPublicationMarker(true);
    statusBar()->showMessage(
        MotionUiTranslation::tr("Publishing the saved Motion composition..."), 5000);
    startVideoExport();
}

void MainWindow::scheduleLinkedRepublication()
{
    if (!linked_handoff_.has_value() || linked_republication_scheduled_) return;
    linked_republication_scheduled_ = true;
    QTimer::singleShot(0, this, [this] {
        linked_republication_scheduled_ = false;
        if (!linked_handoff_.has_value() || !document_path_.has_value()) return;
        startLinkedPublication();
    });
}

void MainWindow::setLinkedPublicationMarker(bool pending)
{
    if (!linked_handoff_.has_value()) return;
    const auto marker = detail::linkedPublicationMarkerPath(
        detail::pathFromQString(linked_handoff_->published_output_path));
    if (!pending) {
        std::error_code error;
        std::filesystem::remove(marker, error);
        if (error) {
            creative_suite::diagnostics::Logger::instance().log(
                creative_suite::diagnostics::Level::Warning,
                "motion_handoff", "clear_pending_publication", error.message(),
                {{"path", pathForLog(marker)}});
        }
        return;
    }
    QSaveFile file(detail::pathForDisplay(marker));
    const QByteArray contents = QByteArray::number(
        static_cast<qlonglong>(document_revision_)) + '\n';
    if (!file.open(QIODevice::WriteOnly) || file.write(contents) != contents.size() ||
        !file.commit()) {
        creative_suite::diagnostics::Logger::instance().log(
            creative_suite::diagnostics::Level::Warning,
            "motion_handoff", "record_pending_publication",
            file.errorString().toUtf8().toStdString(), {{"path", pathForLog(marker)}});
    }
}

bool MainWindow::linkedPublicationIsStale() const
{
    if (!linked_handoff_.has_value()) return false;
    const auto render = detail::pathFromQString(linked_handoff_->published_output_path);
    std::error_code error;
    if (std::filesystem::exists(detail::linkedPublicationMarkerPath(render), error)) return true;
    const auto render_time = std::filesystem::last_write_time(render, error);
    if (error) return true;
    if (!document_) return false;
    for (const auto& layer : document_->layers()) {
        if (layer.kind != model::LayerKind::Image || !layer.linked_image.has_value()) continue;
        std::error_code image_error;
        const auto image_time = std::filesystem::last_write_time(
            layer.linked_image->published_output_path, image_error);
        if (!image_error && image_time > render_time) return true;
    }
    return false;
}
void MainWindow::finishExport(MotionExportResult result)
{
    if (export_worker_) {
        export_worker_->wait();
        export_worker_.reset();
    }
    gpu_export_surface_.reset();
    if (export_progress_ != nullptr) {
        export_progress_->close();
        export_progress_->deleteLater();
        export_progress_ = nullptr;
    }
    updateDocumentState();
    const bool video_export = result.kind == MotionExportKind::Video;
    const bool linked_video_export = video_export && linked_handoff_.has_value();
    const bool publish_again = linked_video_export && linked_publication_pending_;
    if (linked_video_export && result.succeeded && !publish_again)
        setLinkedPublicationMarker(false);
    if (result.succeeded) {
        const auto output_path = pathForLog(result.output_path);
        statusBar()->showMessage(linked_video_export
            ? MotionUiTranslation::tr("Motion render published. The Video Editor will refresh the linked item.")
            : MotionUiTranslation::tr(video_export ? "Video exported to %1" :
                "PNG sequence exported to %1")
                .arg(QString::fromUtf8(output_path.data(),
                    static_cast<qsizetype>(output_path.size()))), 8000);
    } else if (result.cancelled) {
        statusBar()->showMessage(linked_video_export
            ? MotionUiTranslation::tr("Publication is pending; the previous linked render remains available.")
            : MotionUiTranslation::tr(video_export ? "Video export canceled." :
                "PNG sequence export canceled."), 6000);
    } else {
        if (linked_video_export) {
            statusBar()->showMessage(
                MotionUiTranslation::tr("Publication is pending; the previous linked render remains available."), 7000);
        }
        QMessageBox::warning(this, MotionUiTranslation::tr(video_export
                ? "Video Export Failed" : "PNG Sequence Export Failed"),
            linked_video_export
                ? MotionUiTranslation::tr("The linked render could not be published. The previous render was preserved; see the Motion Studio log for details.")
                : MotionUiTranslation::tr(video_export
                    ? "The video could not be exported. See the Motion Studio log for details."
                    : "The PNG sequence could not be exported. See the Motion Studio log for details."));
    }
    if (publish_again) QTimer::singleShot(0, this, [this] { startLinkedPublication(); });
}
void MainWindow::generateKeyframesFromAudio()
{
    finishPendingTransformEdit();
    if (!document_ || audio_keyframe_worker_ || export_worker_) return;
    const auto selected = std::find_if(document_->layers().begin(), document_->layers().end(),
        [this](const auto& layer) { return layer.id == selected_layer_id_; });
    if (selected == document_->layers().end() || selected->duration_frames <= 0) return;

    AudioKeyframeDialog dialog(QString::fromUtf8(
        selected->name.data(), static_cast<qsizetype>(selected->name.size())), this,
        selected->kind != model::LayerKind::Null);
    if (dialog.exec() != QDialog::Accepted) return;
    const auto settings = dialog.settings();

    const auto maximum_keyframes = persistence::MotionDocumentStore::maximum_keyframe_count;
    std::size_t other_keyframes = 0;
    const auto add_other_keyframes = [&other_keyframes, maximum_keyframes](std::size_t count) {
        other_keyframes = count > maximum_keyframes - other_keyframes
            ? maximum_keyframes : other_keyframes + count;
    };
    for(const auto& mask:document_->masks()){for(const auto& keys:mask.keyframes)add_other_keyframes(keys.size());if(mask.path)add_other_keyframes(model::pathKeyframeCost(*mask.path));}
    for (const auto& layer : document_->layers()) {
        if(const auto* shape=std::get_if<model::ShapeLayerContent>(&layer.content)){if(shape->path)add_other_keyframes(model::pathKeyframeCost(*shape->path));add_other_keyframes(model::trimKeyframeCost(shape->trim_paths.get()));}
        add_other_keyframes(layer.anchor_keyframes[0].size());add_other_keyframes(layer.anchor_keyframes[1].size());
        for(const auto& effect:layer.effects)std::visit([&](const auto& e){
            using E=std::decay_t<decltype(e)>;
            if constexpr(std::is_same_v<E,model::GaussianBlurEffect>)add_other_keyframes(e.radius_keyframes.size());
            else if constexpr(std::is_same_v<E,model::DropShadowEffect>){for(const auto& keys:e.keyframes)add_other_keyframes(keys.size());}
            else if constexpr(std::is_same_v<E,model::GlowEffect>){for(const auto& keys:e.keyframes)add_other_keyframes(keys.size());}
            else {add_other_keyframes(e.brightness_keyframes.size());add_other_keyframes(e.contrast_keyframes.size());add_other_keyframes(e.saturation_keyframes.size());}
        },effect);
        if(layer.scale_y && (layer.id!=selected->id || settings.property!=TransformProperty::Scale))
            add_other_keyframes(layer.scale_y->keyframes.size());
        if (layer.id != selected->id) {
            add_other_keyframes(layer.keyframes.position_x.size());
            add_other_keyframes(layer.keyframes.position_y.size());
            add_other_keyframes(layer.keyframes.scale.size());
            add_other_keyframes(layer.keyframes.rotation.size());
            add_other_keyframes(layer.keyframes.opacity.size());
            continue;
        }
        if (settings.property != TransformProperty::PositionX)
            add_other_keyframes(layer.keyframes.position_x.size());
        if (settings.property != TransformProperty::PositionY)
            add_other_keyframes(layer.keyframes.position_y.size());
        if (settings.property != TransformProperty::Scale)
            add_other_keyframes(layer.keyframes.scale.size());
        if (settings.property != TransformProperty::Rotation)
            add_other_keyframes(layer.keyframes.rotation.size());
        if (settings.property != TransformProperty::Opacity)
            add_other_keyframes(layer.keyframes.opacity.size());
    }
    const auto available_keyframes = other_keyframes < maximum_keyframes
        ? maximum_keyframes - other_keyframes : 0;
    const auto analysis_limit = std::min<std::uint64_t>(
        static_cast<std::uint64_t>(selected->duration_frames),
        static_cast<std::uint64_t>(available_keyframes) + 1U);
    if (available_keyframes == 0 || analysis_limit == 0) {
        QMessageBox::warning(this, MotionUiTranslation::tr("Audio Keyframes"),
            MotionUiTranslation::tr("This composition has reached its supported keyframe limit."));
        return;
    }

    AudioKeyframeGenerationRequest request;
    request.audio_path = pathFromQString(settings.audio_path);
    request.layer_id = selected->id;
    request.frame_rate = document_->frameRate();
    request.layer_duration_frames = selected->duration_frames;
    request.analysis_frame_limit = static_cast<std::int64_t>(analysis_limit);
    request.property = settings.property;
    request.minimum_value = settings.minimum_value;
    request.maximum_value = settings.maximum_value;
    request.maximum_keyframe_count = available_keyframes;

    audio_keyframe_progress_ = new QProgressDialog(
        MotionUiTranslation::tr("Analyzing audio..."), MotionUiTranslation::tr("Cancel"), 0, 100, this);
    audio_keyframe_progress_->setObjectName(QStringLiteral("motion-audio-keyframe-progress"));
    audio_keyframe_progress_->setWindowTitle(MotionUiTranslation::tr("Generate Audio Keyframes"));
    audio_keyframe_progress_->setWindowModality(Qt::WindowModal);
    audio_keyframe_progress_->setAutoClose(false);
    audio_keyframe_progress_->setAutoReset(false);
    audio_keyframe_progress_->setMinimumDuration(250);
    audio_keyframe_progress_->setValue(0);
    connect(audio_keyframe_progress_, &QProgressDialog::canceled, this, [this] {
        if (!audio_keyframe_worker_) return;
        audio_keyframe_worker_->cancel();
        audio_keyframe_progress_->setLabelText(MotionUiTranslation::tr("Canceling audio analysis..."));
        audio_keyframe_progress_->setCancelButton(nullptr);
    });

    QPointer<MainWindow> owner(this);
    audio_keyframe_worker_ = std::make_unique<AudioKeyframeGenerationWorker>(
        this, std::move(request),
        [owner](int progress) {
            if (owner.isNull() || owner->audio_keyframe_progress_ == nullptr) return;
            owner->audio_keyframe_progress_->setLabelText(
                MotionUiTranslation::tr("Analyzing audio... %1%").arg(progress));
            owner->audio_keyframe_progress_->setValue(progress);
        },
        [owner](AudioKeyframeGenerationResult result) mutable {
            if (!owner.isNull()) owner->finishAudioKeyframeGeneration(std::move(result));
        });
    updateDocumentState();
    audio_keyframe_progress_->show();
    audio_keyframe_worker_->start();
}
void MainWindow::finishAudioKeyframeGeneration(AudioKeyframeGenerationResult result)
{
    if (audio_keyframe_worker_) {
        audio_keyframe_worker_->wait();
        audio_keyframe_worker_.reset();
    }
    if (audio_keyframe_progress_ != nullptr) {
        audio_keyframe_progress_->close();
        audio_keyframe_progress_->deleteLater();
        audio_keyframe_progress_ = nullptr;
    }
    updateDocumentState();
    // A publication requested while the analysis ran could not start; run it now.
    if (linked_publication_pending_ && linked_handoff_.has_value() && !export_worker_)
        QTimer::singleShot(0, this, [this] { startLinkedPublication(); });

    if (result.cancelled) {
        statusBar()->showMessage(MotionUiTranslation::tr("Audio keyframe generation canceled."), 5000);
        return;
    }
    if (!result.succeeded) {
        QMessageBox::warning(this, MotionUiTranslation::tr("Audio Keyframes Failed"),
            MotionUiTranslation::tr("Keyframes could not be generated. See the Motion Studio log for details."));
        return;
    }
    if (result.silent) {
        statusBar()->showMessage(
            MotionUiTranslation::tr("No audio samples or signal were found; the layer was not changed."),
            6000);
        return;
    }
    if (!document_) return;
    const auto selected = std::find_if(document_->layers().begin(), document_->layers().end(),
        [&result](const auto& layer) { return layer.id == result.layer_id; });
    if (selected == document_->layers().end()) return;

    auto before = captureEditState();
    try {
        if (!document_->replaceLayerKeyframes(
                result.layer_id, result.property, result.keyframes)) {
            throw std::runtime_error("The generated keyframes failed document validation.");
        }
    } catch (const std::exception& error) {
        creative_suite::diagnostics::Logger::instance().log(
            creative_suite::diagnostics::Level::Error,
            "motion_audio", "apply_keyframes", error.what(),
            {{"path", pathForLog(result.audio_path)},
             {"layer_id", std::to_string(result.layer_id)}});
        QMessageBox::warning(this, MotionUiTranslation::tr("Audio Keyframes Failed"),
            MotionUiTranslation::tr("Keyframes could not be applied. See the Motion Studio log for details."));
        return;
    }

    (void)recordCompositionEdit(std::move(before));
    selected_layer_id_ = result.layer_id;
    timeline_->setLayerExpanded(result.layer_id, true);
    timeline_->setTransformGroupExpanded(result.layer_id, true);
    selectCurveSegment(result.layer_id, result.property, 0);
    refreshTimeline();
    syncTransformInspector();
    updateDocumentState();
    requestPreview();
    statusBar()->showMessage(
        MotionUiTranslation::tr("Generated %1 audio keyframes.").arg(result.keyframes.size()), 6000);
}

} // namespace motion::ui
