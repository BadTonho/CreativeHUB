#include "main_window/main_window.h"
#include "main_window_support.h"

#include "logging/logger.h"
#include "ui/preview/preview_widget.h"
#include "workspaces/audio/ui/audio_workspace.h"
#include "workspaces/render/ui/render_workspace.h"
#include "workspaces/color/ui/color_workspace.h"
#include "project/project_file.h"
#include "settings/settings_dialog.h"
#include "settings/user_preferences.h"
#include "timeline/timeline_widget.h"
#include "ui/media_browser/media_browser_list_widget.h"

#include <QAction>
#include <QCheckBox>
#include <QCloseEvent>
#include <QDockWidget>
#include <QFileDialog>
#include <QFileInfo>
#include <QDesktopServices>
#include <QDoubleSpinBox>
#include <QComboBox>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QInputDialog>
#include <QKeySequence>
#include <QLabel>
#include <QAbstractItemView>
#include <QListWidget>
#include <QListWidgetItem>
#include <QLineEdit>
#include <QMenu>
#include <QMenuBar>
#include <QMetaObject>
#include <QMessageBox>
#include <QPushButton>
#include <QPointer>
#include <QProgressDialog>
#include <QRunnable>
#include <QSize>
#include <QSignalBlocker>
#include <QScopedValueRollback>
#include <QScrollArea>
#include <QScrollBar>
#include <QSlider>
#include <QStatusBar>
#include <QUrl>
#include <QVariantMap>
#include <QVBoxLayout>
#include <QWidget>
#include <QTreeWidget>
#include <QTreeWidgetItem>

#include <algorithm>
#include <cmath>
#include <filesystem>
#include <functional>
#include <iterator>
#include <limits>
#include <string_view>
#include <stdexcept>
#include <system_error>
#include <utility>
#include <QCoreApplication>


using namespace main_window_detail;

namespace {

struct NewProjectConfiguration {
    int canvas_width = 1920;
    int canvas_height = 1080;
    timeline::FrameRate frame_rate{30, 1};
};

std::optional<NewProjectConfiguration> chooseNewProjectConfiguration(
    QWidget* parent) {
    QDialog dialog(parent);
    dialog.setObjectName(QStringLiteral("newProjectDialog"));
    dialog.setWindowTitle(QCoreApplication::translate("MainWindow", "New Project"));
    dialog.setModal(true);

    auto* layout = new QVBoxLayout(&dialog);
    auto* form = new QFormLayout();
    auto* canvas_combo = new QComboBox(&dialog);
    canvas_combo->setObjectName(QStringLiteral("newProjectCanvasCombo"));
    canvas_combo->addItem(QStringLiteral("16:9 — 1920 × 1080"), QSize(1920, 1080));
    canvas_combo->addItem(QStringLiteral("9:16 — 1080 × 1920"), QSize(1080, 1920));
    form->addRow(QCoreApplication::translate("MainWindow", "Canvas"), canvas_combo);

    auto* frame_rate_combo = new QComboBox(&dialog);
    frame_rate_combo->setObjectName(QStringLiteral("newProjectFrameRateCombo"));
    for (const int rate : {24, 25, 30, 48, 50, 60}) {
        frame_rate_combo->addItem(
            QCoreApplication::translate("MainWindow", "%1 fps").arg(rate), rate);
    }
    frame_rate_combo->setCurrentIndex(2);
    form->addRow(QCoreApplication::translate("MainWindow", "Frame rate"), frame_rate_combo);
    layout->addLayout(form);

    auto* buttons = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
    buttons->button(QDialogButtonBox::Ok)->setText(
        QCoreApplication::translate("MainWindow", "Create"));
    buttons->button(QDialogButtonBox::Cancel)->setText(
        QCoreApplication::translate("MainWindow", "Cancel"));
    buttons->button(QDialogButtonBox::Ok)->setObjectName(
        QStringLiteral("newProjectCreateButton"));
    QObject::connect(buttons, &QDialogButtonBox::accepted,
                     &dialog, &QDialog::accept);
    QObject::connect(buttons, &QDialogButtonBox::rejected,
                     &dialog, &QDialog::reject);
    layout->addWidget(buttons);

    if (dialog.exec() != QDialog::Accepted) return std::nullopt;
    const auto canvas = canvas_combo->currentData().toSize();
    const auto rate = frame_rate_combo->currentData().toInt();
    if (!project::isSupportedCanvasSize(canvas.width(), canvas.height()) ||
        rate <= 0) {
        return std::nullopt;
    }
    return NewProjectConfiguration{
        canvas.width(), canvas.height(), {rate, 1}};
}

QVariantMap frameRateData(timeline::FrameRate rate) {
    rate = timeline::reducedFrameRate(rate);
    return {{QStringLiteral("numerator"), QVariant::fromValue<qlonglong>(rate.numerator)},
            {QStringLiteral("denominator"), QVariant::fromValue<qlonglong>(rate.denominator)}};
}

std::optional<timeline::FrameRate> frameRateFromData(const QVariant& data) {
    const auto value = data.toMap();
    const timeline::FrameRate rate{
        value.value(QStringLiteral("numerator")).toLongLong(),
        value.value(QStringLiteral("denominator")).toLongLong()};
    return timeline::validFrameRate(rate)
        ? std::optional<timeline::FrameRate>(timeline::reducedFrameRate(rate))
        : std::nullopt;
}

std::optional<NewProjectConfiguration> chooseProjectSettings(
    QWidget* parent,
    int current_canvas_width,
    int current_canvas_height,
    timeline::FrameRate current_frame_rate) {
    QDialog dialog(parent);
    dialog.setObjectName(QStringLiteral("projectSettingsDialog"));
    dialog.setWindowTitle(QCoreApplication::translate("MainWindow", "Project Settings"));
    dialog.setModal(true);

    auto* layout = new QVBoxLayout(&dialog);
    auto* form = new QFormLayout();
    auto* canvas_combo = new QComboBox(&dialog);
    canvas_combo->setObjectName(QStringLiteral("projectSettingsCanvasCombo"));
    canvas_combo->addItem(QStringLiteral("16:9 — 1920 × 1080"), QSize(1920, 1080));
    canvas_combo->addItem(QStringLiteral("9:16 — 1080 × 1920"), QSize(1080, 1920));
    const int current_canvas_index = current_canvas_width == 1080 &&
            current_canvas_height == 1920
        ? 1 : 0;
    canvas_combo->setCurrentIndex(current_canvas_index);
    form->addRow(QCoreApplication::translate("MainWindow", "Canvas"), canvas_combo);

    auto* frame_rate_combo = new QComboBox(&dialog);
    frame_rate_combo->setObjectName(QStringLiteral("projectSettingsFrameRateCombo"));
    const std::array<timeline::FrameRate, 6> standard_rates{{
        {24, 1}, {25, 1}, {30, 1}, {48, 1}, {50, 1}, {60, 1}}};
    int selected_rate_index = -1;
    for (const auto rate : standard_rates) {
        const int index = frame_rate_combo->count();
        frame_rate_combo->addItem(
            QCoreApplication::translate("MainWindow", "%1 fps").arg(rate.numerator), frameRateData(rate));
        if (timeline::reducedFrameRate(current_frame_rate) == rate) {
            selected_rate_index = index;
        }
    }
    if (selected_rate_index < 0 && timeline::validFrameRate(current_frame_rate)) {
        current_frame_rate = timeline::reducedFrameRate(current_frame_rate);
        frame_rate_combo->addItem(
            QCoreApplication::translate("MainWindow", "Current — %1 fps (%2/%3)")
                .arg(current_frame_rate.asDouble(), 0, 'f', 3)
                .arg(current_frame_rate.numerator)
                .arg(current_frame_rate.denominator),
            frameRateData(current_frame_rate));
        selected_rate_index = frame_rate_combo->count() - 1;
    }
    frame_rate_combo->setCurrentIndex(selected_rate_index);
    form->addRow(QCoreApplication::translate("MainWindow", "Frame rate"), frame_rate_combo);
    auto* hint = new QLabel(
        QCoreApplication::translate("MainWindow", "Frame rate changes preserve timeline time. Clip transforms are kept when the canvas changes."),
        &dialog);
    hint->setWordWrap(true);
    layout->addLayout(form);
    layout->addWidget(hint);

    auto* buttons = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
    buttons->button(QDialogButtonBox::Ok)->setText(QCoreApplication::translate("MainWindow", "Apply"));
    buttons->button(QDialogButtonBox::Cancel)->setText(
        QCoreApplication::translate("MainWindow", "Cancel"));
    buttons->button(QDialogButtonBox::Ok)->setObjectName(
        QStringLiteral("projectSettingsApplyButton"));
    QObject::connect(buttons, &QDialogButtonBox::accepted,
                     &dialog, &QDialog::accept);
    QObject::connect(buttons, &QDialogButtonBox::rejected,
                     &dialog, &QDialog::reject);
    layout->addWidget(buttons);

    if (dialog.exec() != QDialog::Accepted) return std::nullopt;
    const auto canvas = canvas_combo->currentData().toSize();
    const auto frame_rate = frameRateFromData(frame_rate_combo->currentData());
    if (!project::isSupportedCanvasSize(canvas.width(), canvas.height()) ||
        !frame_rate.has_value()) {
        return std::nullopt;
    }
    return NewProjectConfiguration{
        canvas.width(), canvas.height(), *frame_rate};
}

QString autosaveSnapshotDateText(
    const project::AutosaveSnapshot& snapshot) {
    const auto modified = QFileInfo(
        main_window_detail::fromUtf8(
            main_window_detail::pathToUtf8(snapshot.path))).lastModified();
    return modified.isValid()
        ? modified.toLocalTime().toString(Qt::TextDate)
        : QStringLiteral("Unknown time");
}

} // namespace

project::ProjectDocument MainWindow::currentProjectDocument() const {
    const application::TimelinePresentationState presentation{
        editUi().timeline != nullptr ? editUi().timeline->zoomFactor() : 1.0,
        editUi().timeline != nullptr
            ? editUi().timeline->trackRowHeight(timeline::TrackKind::Video)
            : timeline::kDefaultTrackRowHeight,
        editUi().timeline != nullptr
            ? editUi().timeline->trackRowHeight(timeline::TrackKind::Audio)
            : timeline::kDefaultTrackRowHeight};
    return project_controller_.document(presentation);
}

void MainWindow::autosaveProject() {
    const application::TimelinePresentationState presentation{
        editUi().timeline != nullptr ? editUi().timeline->zoomFactor() : 1.0,
        editUi().timeline != nullptr
            ? editUi().timeline->trackRowHeight(timeline::TrackKind::Video)
            : timeline::kDefaultTrackRowHeight,
        editUi().timeline != nullptr
            ? editUi().timeline->trackRowHeight(timeline::TrackKind::Audio)
            : timeline::kDefaultTrackRowHeight};
    const auto result = project_controller_.autosave(
        settings::projectAutosaveEnabled(),
        settings::projectAutosaveRetention(),
        presentation);
    if (!result.succeeded()) {
        logging::Logger::instance().log(
            logging::Level::Warning,
            "project",
            "autosave",
            result.cause,
            { {"project_path", project_path_.has_value()
                    ? pathToUtf8(*project_path_)
                    : ""},
              {"cause", result.cause},
              {"error_code", result.system_error.has_value()
                    ? std::to_string(*result.system_error)
                    : ""} });
    }
}

std::vector<settings::AutosaveSnapshotItem>
MainWindow::autosaveSnapshotsForSettings() const {
    std::vector<project::AutosaveSnapshot> snapshots;
    if (project_path_.has_value()) {
        snapshots = project_controller_.validSnapshotsForProject(*project_path_);
    }
    auto unsaved_snapshots = project_controller_.unsavedSnapshots();
    snapshots.insert(
        snapshots.end(),
        std::make_move_iterator(unsaved_snapshots.begin()),
        std::make_move_iterator(unsaved_snapshots.end()));
    std::sort(
        snapshots.begin(), snapshots.end(),
        [](const project::AutosaveSnapshot& left,
           const project::AutosaveSnapshot& right) {
            if (left.modified_time != right.modified_time) {
                return left.modified_time > right.modified_time;
            }
            return left.path > right.path;
        });

    std::vector<settings::AutosaveSnapshotItem> rows;
    rows.reserve(snapshots.size());
    for (const auto& snapshot : snapshots) {
        const bool saved_project = !snapshot.project_path.empty();
        settings::AutosaveSnapshotItem row;
        row.project_name = saved_project
            ? fromUtf8(pathToUtf8(snapshot.project_path.filename()))
            : QStringLiteral("Unsaved project");
        row.type = saved_project
            ? QStringLiteral("Saved project")
            : QStringLiteral("Unsaved project");
        row.modified = autosaveSnapshotDateText(snapshot);
        row.snapshot_name = fromUtf8(pathToUtf8(snapshot.path.filename()));
        row.snapshot_path = fromUtf8(pathToUtf8(snapshot.path));
        row.project_path = saved_project
            ? fromUtf8(pathToUtf8(snapshot.project_path))
            : QString();
        row.folder_path = fromUtf8(pathToUtf8(snapshot.path.parent_path()));
        rows.push_back(std::move(row));
    }
    return rows;
}

bool MainWindow::restoreAutosaveSnapshot(
    const QString& snapshot_path,
    const QString& project_path) {
    if (snapshot_path.isEmpty()) return false;
    // Save/Discard in this prompt must not delete the snapshot being selected.
    QScopedValueRollback<bool> confirming(autosave_restore_confirmation_, true);
    if (!confirmProjectChange()) return false;

    const auto snapshot = QFileInfo(snapshot_path).filesystemFilePath();
    if (!project_path.isEmpty()) {
        const auto active_project = QFileInfo(project_path).filesystemFilePath();
        return openProjectPath(snapshot, active_project, std::nullopt,
            [this, snapshot, active_project](bool succeeded) {
                if (!succeeded) return;
                restored_autosave_ = project::AutosaveSnapshot{snapshot, {}, active_project};
            });
    }

    project::ProjectDocument blank_document;
    blank_document.bins = {"Unsorted"};
    return openProjectPath(snapshot, std::nullopt, std::move(blank_document),
        [this, snapshot](bool succeeded) {
            if (!succeeded) return;
            restored_autosave_ = project::AutosaveSnapshot{snapshot, {}, {}};
        });
}

void MainWindow::cleanupRestoredAutosave() {
    if (!restored_autosave_ || autosave_restore_confirmation_) return;
    try {
        if (restored_autosave_->project_path.empty()) {
            project_controller_.removeUnsavedSnapshotsForSession(restored_autosave_->path);
        } else {
            project_controller_.removeSnapshotsForProject(restored_autosave_->project_path);
        }
        restored_autosave_.reset();
    } catch (const project::ProjectError& error) {
        logging::Logger::instance().log(
            logging::Level::Warning, "project", "autosave_cleanup", error.what(),
            {{"snapshot_path", pathToUtf8(restored_autosave_->path)},
             {"error_code", std::to_string(static_cast<int>(error.code()))}});
    }
}

void MainWindow::deleteAutosaveSnapshot(const QString& snapshot_path) {
    if (snapshot_path.isEmpty()) return;
    const auto result = QMessageBox::question(
        this,
        QCoreApplication::translate("MainWindow", "Delete Autosave Snapshot"),
        QCoreApplication::translate("MainWindow", "Delete the selected recovery snapshot?"),
        QMessageBox::Yes | QMessageBox::No,
        QMessageBox::No);
    if (result != QMessageBox::Yes) return;

    const auto path = QFileInfo(snapshot_path).filesystemFilePath();
    try {
        project_controller_.removeSnapshot(path);
        statusBar()->showMessage(QCoreApplication::translate("MainWindow", "Autosave snapshot deleted."));
    } catch (const project::ProjectError& error) {
        logging::Logger::instance().log(
            logging::Level::Warning,
            "project",
            "autosave_remove",
            error.what(),
            {{"snapshot_path", pathToUtf8(path)},
             {"cause", error.what()}});
        statusBar()->showMessage(QCoreApplication::translate("MainWindow", "Could not delete autosave snapshot."));
    }
}

void MainWindow::openAutosaveFolder(const QString& folder_path) {
    if (folder_path.isEmpty()) return;
    const auto path = QFileInfo(folder_path).filesystemFilePath();
    if (QDesktopServices::openUrl(QUrl::fromLocalFile(
            main_window_detail::fromUtf8(pathToUtf8(path))))) {
        return;
    }
    logging::Logger::instance().log(
        logging::Level::Warning,
        "project",
        "autosave_open_folder",
        "The recovery folder could not be opened.",
        {{"folder_path", pathToUtf8(path)}});
    statusBar()->showMessage(QCoreApplication::translate("MainWindow", "Could not open autosave folder."));
}

void MainWindow::updateProjectDirtyState() {
    const application::TimelinePresentationState presentation{
        editUi().timeline != nullptr ? editUi().timeline->zoomFactor() : 1.0,
        editUi().timeline != nullptr
            ? editUi().timeline->trackRowHeight(timeline::TrackKind::Video)
            : timeline::kDefaultTrackRowHeight,
        editUi().timeline != nullptr
            ? editUi().timeline->trackRowHeight(timeline::TrackKind::Audio)
            : timeline::kDefaultTrackRowHeight};
    static_cast<void>(project_controller_.updateDirtyState(presentation));

    setWindowTitle(project_dirty_ ? QCoreApplication::translate("MainWindow", "Video Editor *") : QCoreApplication::translate("MainWindow", "Video Editor"));
    if (save_project_action_ != nullptr) {
        save_project_action_->setEnabled(!project_path_.has_value() || project_dirty_);
    }
    if (save_project_as_action_ != nullptr) save_project_as_action_->setEnabled(true);
}

bool MainWindow::saveProjectTo(
    const std::filesystem::path& project_path,
    const char* operation) {
    const application::TimelinePresentationState presentation{
        editUi().timeline != nullptr ? editUi().timeline->zoomFactor() : 1.0,
        editUi().timeline != nullptr
            ? editUi().timeline->trackRowHeight(timeline::TrackKind::Video)
            : timeline::kDefaultTrackRowHeight,
        editUi().timeline != nullptr
            ? editUi().timeline->trackRowHeight(timeline::TrackKind::Audio)
            : timeline::kDefaultTrackRowHeight};
    const auto result = project_controller_.saveTo(project_path, presentation);
    if (!result.succeeded()) {
        logging::Context context{
            {"project_path", pathToUtf8(result.path.empty() ? project_path : result.path)},
            {"cause", result.cause}};
        if (result.system_error.has_value()) {
            context.emplace_back("error_code", std::to_string(*result.system_error));
        }
        logging::Logger::instance().log(
            logging::Level::Error,
            "project",
            operation,
            result.cause,
            context);
        QMessageBox::warning(this, QCoreApplication::translate("MainWindow", "Could not save project"), fromUtf8(result.cause));
        statusBar()->showMessage(QCoreApplication::translate("MainWindow", "Could not save project."));
        return false;
    }
    cleanupRestoredAutosave();
    try {
        if (!autosave_restore_confirmation_) {
            project_controller_.removeCurrentUnsavedSnapshots();
        }
    } catch (const project::ProjectError& error) {
        logging::Logger::instance().log(
            logging::Level::Warning,
            "project",
            "autosave_cleanup",
            error.what(),
            {{"cause", error.what()}});
    }
    updateProjectDirtyState();
    statusBar()->showMessage(std::string_view(operation) == "save_as"
        ? QCoreApplication::translate("MainWindow", "Project saved as.")
        : QCoreApplication::translate("MainWindow", "Project saved."));
    return true;
}

void MainWindow::saveProject() {
    if (!project_path_.has_value()) {
        saveProjectAs();
        return;
    }
    static_cast<void>(saveProjectTo(*project_path_, "save"));
}

void MainWindow::saveProjectAs() {
    const QString initial_path = project_path_.has_value()
        ? fromUtf8(pathToUtf8(*project_path_))
        : QString();
    QString selected_path = QFileDialog::getSaveFileName(
        this,
        QCoreApplication::translate("MainWindow", "Save Project As"),
        initial_path,
        QCoreApplication::translate("MainWindow", "Creative Suite Project (*.csp);;All Files (*)"));
    if (selected_path.isEmpty()) return;

    if (!selected_path.endsWith(".csp", Qt::CaseInsensitive)) {
        selected_path += ".csp";
    }
    static_cast<void>(saveProjectTo(
        normalizedPath(QFileInfo(selected_path).filesystemFilePath()),
        "save_as"));
}

bool MainWindow::confirmProjectChange() {
    if (!project_dirty_) return true;

    QMessageBox prompt(this);
    prompt.setIcon(QMessageBox::Warning);
    prompt.setWindowTitle(QCoreApplication::translate("MainWindow", "Unsaved Changes"));
    prompt.setText(QCoreApplication::translate("MainWindow", "The current project has unsaved changes."));
    prompt.setInformativeText(QCoreApplication::translate("MainWindow", "Do you want to save the project before continuing?"));
    auto* save_button = prompt.addButton(QCoreApplication::translate("MainWindow", "Save"), QMessageBox::AcceptRole);
    auto* discard_button = prompt.addButton(QCoreApplication::translate("MainWindow", "Discard"), QMessageBox::DestructiveRole);
    auto* cancel_button = prompt.addButton(QCoreApplication::translate("MainWindow", "Cancel"), QMessageBox::RejectRole);
    prompt.setDefaultButton(save_button);
    prompt.exec();

    if (prompt.clickedButton() == save_button) {
        saveProject();
        return !project_dirty_;
    }
    if (prompt.clickedButton() == discard_button) {
        cleanupRestoredAutosave();
        return true;
    }
    static_cast<void>(cancel_button);
    return false;
}

void MainWindow::clearProjectState(
    int canvas_width,
    int canvas_height,
    timeline::FrameRate frame_rate) {
    cancelTimelineAudioWaveforms();
    try {
        project_controller_.removeCurrentUnsavedSnapshots();
    } catch (const project::ProjectError& error) {
        logging::Logger::instance().log(
            logging::Level::Warning,
            "project",
            "autosave_cleanup",
            error.what(),
            { {"cause", error.what()} });
    }
    if (edit_workspace_ != nullptr && edit_workspace_->controller() != nullptr) {
        edit_workspace_->controller()->clearHistory();
    } else {
        timeline_command_service_.clearHistory();
    }
    if (playback_controller_ != nullptr) {
        playback_controller_->invalidate(true);
    }
    if (audio_workspace_ != nullptr) audio_workspace_->clearSoloState();
    playback_is_playing_ = false;

    project_controller_.reset(canvas_width, canvas_height, frame_rate);
    restored_autosave_.reset();
    ++project_generation_;
    pending_color_still_capture_.reset();
    copied_color_grade_.reset();
    if (color_workspace_ != nullptr) {
        color_workspace_->setCapturePending(false);
        color_workspace_->setCanApplyCopiedGrade(false);
    }
    clearActiveTimelineSelection();
    playback_frame_index_ = 0;
    if (editUi().timeline != nullptr) {
        editUi().timeline->setZoomFactor(1.0);
        editUi().timeline->setTrackRowHeight(timeline::kDefaultTrackRowHeight);
    }
    if (editUi().timeline_scroll != nullptr) {
        editUi().timeline_scroll->horizontalScrollBar()->setValue(0);
    }

    {
        const QSignalBlocker blocker(media_list_);
        media_list_->clear();
    }
    populateMediaBrowser();
    preview_widget_->clearFrame("Preview area\n\nImport media to display its first frame.");
    updateTimelineState();
    if (render_workspace_ != nullptr) {
        render_workspace_->refreshProjectSettings();
    }
    updatePlaybackControls();
    updatePlaybackStatus();
    updateHistoryActions();
    refreshLinkedImageTargets();
}

void MainWindow::newProject() {
    const auto configuration = chooseNewProjectConfiguration(this);
    if (!configuration.has_value()) return;
    if (!confirmProjectChange()) return;

    try {
        clearProjectState(
            configuration->canvas_width,
            configuration->canvas_height,
            configuration->frame_rate);
        statusBar()->showMessage(QCoreApplication::translate("MainWindow", "New project created."));
    } catch (const std::exception& error) {
        logging::Logger::instance().log(
            logging::Level::Error,
            "project",
            "new",
            error.what(),
            {{"project_path", project_path_.has_value()
                    ? pathToUtf8(*project_path_)
                    : ""}});
        QMessageBox::warning(this, QCoreApplication::translate("MainWindow", "Could not create project"), QCoreApplication::translate("MainWindow", "The new project could not be created."));
        statusBar()->showMessage(QCoreApplication::translate("MainWindow", "Could not create project."));
    }
}

void MainWindow::showProjectSettingsDialog() {
    const auto configuration = chooseProjectSettings(
        this,
        editor_session_.canvasWidth(),
        editor_session_.canvasHeight(),
        timeline_model_.frameRate());
    if (!configuration.has_value()) return;

    const auto result = timeline_command_service_.execute(
        application::SetProjectSettingsCommand{
            configuration->canvas_width,
            configuration->canvas_height,
            configuration->frame_rate});
    if (result.status == application::EditStatus::NoChange) return;
    if (!result.changed()) {
        statusBar()->showMessage(
            QCoreApplication::translate("MainWindow", "Project settings could not be applied to the current Timeline."));
        QMessageBox::warning(
            this, QCoreApplication::translate("MainWindow", "Could not apply Project Settings"),
            QCoreApplication::translate("MainWindow", "The selected frame rate would make a clip or transition invalid."));
        return;
    }

    applyTimelineEditResult(result, true);
    updateTimelineState();
    if (timeline_model_.hasClip()) refreshPlaybackComposition();
    updatePlaybackControls();
    updatePlaybackStatus();
    statusBar()->showMessage(QCoreApplication::translate("MainWindow", "Project settings updated."));
}

void MainWindow::openProject() {
    const QString selected_file = QFileDialog::getOpenFileName(
        this,
        QCoreApplication::translate("MainWindow", "Open Project"),
        QString(),
        QCoreApplication::translate("MainWindow", "Creative Suite Project (*.csp);;All Files (*)"));
    if (selected_file.isEmpty()) return;
    openProjectFile(QFileInfo(selected_file).filesystemFilePath());
}

void MainWindow::openProjectFile(const std::filesystem::path& selected_project) {
    if (!confirmProjectChange()) return;

    const auto selected_project_path = normalizedPath(selected_project);
    std::filesystem::path source_path = selected_project_path;
    if (settings::projectAutosaveEnabled()) {
        const auto snapshots = project_controller_.recoverableSnapshotsForProject(
            selected_project_path);
        if (const auto selected_snapshot = chooseRecoverySnapshot(
                snapshots,
                main_window_detail::fromUtf8(
                    pathToUtf8(selected_project_path.filename())));
            selected_snapshot.has_value()) {
            source_path = *selected_snapshot;
        }
    }

    const auto recovered = source_path != selected_project_path;
    static_cast<void>(openProjectPath(
        source_path,
        selected_project_path,
        std::nullopt,
        [this, source_path, selected_project_path, recovered](bool succeeded) {
            if (!succeeded) return;
            if (recovered) {
                restored_autosave_ = project::AutosaveSnapshot{
                    source_path, {}, selected_project_path};
            }
            try {
                project_controller_.removeCurrentUnsavedSnapshots();
            } catch (const project::ProjectError& error) {
            logging::Logger::instance().log(
                logging::Level::Warning,
                "project",
                "autosave_cleanup",
                error.what(),
                {{"project_path", pathToUtf8(selected_project_path)},
                 {"cause", error.what()}});
            }
        }));
}

bool MainWindow::openProjectPath(
    const std::filesystem::path& source_path,
    std::optional<std::filesystem::path> active_project_path,
    std::optional<project::ProjectDocument> saved_baseline,
    std::function<void(bool)> completion) {
    if (project_load_pending_) return false;

    cancelTimelineAudioWaveforms();
    if (active_media_import_cancel_) {
        active_media_import_cancel_->store(true, std::memory_order_relaxed);
    }
    const auto work_id = next_project_work_id_++;
    active_project_work_id_ = work_id;
    project_load_pending_ = true;
    active_project_source_path_ = media::MediaLibrary::canonicalPath(source_path);
    project_open_completion_ = std::move(completion);
    project_load_cancel_ = std::make_shared<std::atomic_bool>(false);
    setProjectLoadingState(true);

    auto* progress = new QProgressDialog(
        QCoreApplication::translate("MainWindow", "Preparing project…"), QCoreApplication::translate("MainWindow", "Cancel"), 0, 0, this);
    progress->setWindowTitle(QCoreApplication::translate("MainWindow", "Open Project"));
    progress->setWindowModality(Qt::NonModal);
    progress->setAutoClose(false);
    progress->setAutoReset(false);
    progress->setMinimumDuration(150);
    const auto cancel = project_load_cancel_;
    connect(progress, &QProgressDialog::canceled, this, [cancel, progress]() {
        cancel->store(true, std::memory_order_relaxed);
        progress->setLabelText(QCoreApplication::translate("MainWindow", "Cancelling project preparation…"));
        progress->setCancelButton(nullptr);
    });
    project_load_progress_ = progress;
    progress->show();

    const auto project_generation = project_generation_;
    const auto source = active_project_source_path_;
    QPointer<MainWindow> guard(this);
    media_task_pool_.start(QRunnable::create(
        [guard, work_id, project_generation, source,
         active_project_path = std::move(active_project_path),
         saved_baseline = std::move(saved_baseline), cancel]() mutable {
            application::ProjectOpenService service;
            auto result = service.prepare(
                source,
                std::move(active_project_path),
                std::move(saved_baseline),
                *cancel,
                [guard, work_id](std::size_t completed,
                                 std::size_t total,
                                 const std::filesystem::path& path) {
                    if (guard.isNull()) return;
                    const auto path_text = pathToUtf8(path.filename());
                    QMetaObject::invokeMethod(
                        guard.data(),
                        [guard, work_id, completed, total, path_text]() {
                            if (guard.isNull() || guard->active_project_work_id_ != work_id ||
                                guard->project_load_progress_ == nullptr) return;
                            guard->project_load_progress_->setRange(
                                0, static_cast<int>(total));
                            guard->project_load_progress_->setValue(
                                static_cast<int>(completed));
                            guard->project_load_progress_->setLabelText(
                                QString(QCoreApplication::translate("MainWindow", "Preparing %1 of %2: %3"))
                                    .arg(completed + 1).arg(total)
                                    .arg(fromUtf8(path_text)));
                        },
                        Qt::QueuedConnection);
                });
            if (guard.isNull()) return;
            QMetaObject::invokeMethod(
                guard.data(),
                [guard, work_id, project_generation, result = std::move(result)]() mutable {
                    if (!guard.isNull()) {
                        guard->finishProjectOpen(
                            work_id, project_generation, std::move(result));
                    }
                },
                Qt::QueuedConnection);
        }));
    statusBar()->showMessage(QCoreApplication::translate("MainWindow", "Preparing project in the background..."));
    return true;
}

void MainWindow::setProjectLoadingState(bool loading) {
    if (loading) {
        if (edit_workspace_ != nullptr) {
            edit_workspace_->setProjectLoading(true);
        }
        project_loading_widget_states_.clear();
        project_loading_action_states_.clear();
        const auto remember_widget = [this](QWidget* widget) {
            if (widget == nullptr) return;
            project_loading_widget_states_.emplace_back(widget, widget->isEnabled());
            widget->setEnabled(false);
        };
        remember_widget(centralWidget());
        const auto docks = findChildren<QDockWidget*>();
        for (auto* dock : docks) remember_widget(dock);
        const auto actions = findChildren<QAction*>();
        for (auto* action : actions) {
            if (!action->property("disabledDuringProjectLoad").toBool()) continue;
            project_loading_action_states_.emplace_back(action, action->isEnabled());
            action->setEnabled(false);
        }
        return;
    }

    for (const auto& [widget, was_enabled] : project_loading_widget_states_) {
        if (widget != nullptr) widget->setEnabled(was_enabled);
    }
    for (const auto& [action, was_enabled] : project_loading_action_states_) {
        if (action != nullptr) action->setEnabled(was_enabled);
    }
    project_loading_widget_states_.clear();
    project_loading_action_states_.clear();
    if (edit_workspace_ != nullptr) {
        edit_workspace_->setProjectLoading(false);
    }
}

void MainWindow::finishProjectOpen(
    std::uint64_t work_id,
    std::uint64_t project_generation,
    application::ProjectOpenResult result) {
    if (work_id != active_project_work_id_) return;
    project_load_pending_ = false;
    if (project_load_progress_ != nullptr) {
        project_load_progress_->hide();
        project_load_progress_->deleteLater();
        project_load_progress_ = nullptr;
    }
    project_load_cancel_.reset();
    setProjectLoadingState(false);

    const auto finish_callback = [this](bool succeeded) {
        auto callback = std::move(project_open_completion_);
        project_open_completion_ = {};
        if (callback) callback(succeeded);
        if (!succeeded) requestTimelineAudioWaveforms();
    };
    if (project_generation != project_generation_) {
        statusBar()->showMessage(QCoreApplication::translate("MainWindow", "Project opening result was superseded."));
        finish_callback(false);
        return;
    }
    for (const auto& warning : result.warnings) {
        logging::Context context{
            {"path", pathToUtf8(warning.path)},
            {"cause", warning.cause}};
        if (warning.error_code.has_value()) {
            context.emplace_back("error_code", std::to_string(*warning.error_code));
        }
        logging::Logger::instance().log(
            logging::Level::Warning,
            warning.kind == application::ProjectOpenIssueKind::Media ? "media" : "project",
            "open_recovery_baseline",
            warning.cause,
            context);
    }

    if (result.status == application::ProjectOpenStatus::Cancelled) {
        statusBar()->showMessage(QCoreApplication::translate("MainWindow", "Project opening cancelled. The current project is unchanged."));
        finish_callback(false);
        return;
    }
    if (result.status == application::ProjectOpenStatus::Failed || !result.prepared) {
        const auto issue = result.failure.value_or(application::ProjectOpenIssue{
            application::ProjectOpenIssueKind::Unexpected,
            active_project_source_path_,
            "The project could not be prepared.",
            std::nullopt,
            std::nullopt});
        logging::Context context{
            {"project_path", pathToUtf8(active_project_source_path_)},
            {"path", pathToUtf8(issue.path)},
            {"cause", issue.cause}};
        if (issue.error_code.has_value()) {
            context.emplace_back("error_code", std::to_string(*issue.error_code));
        }
        if (issue.project_error_code.has_value()) {
            context.emplace_back(
                "project_error_code",
                std::to_string(static_cast<int>(*issue.project_error_code)));
        }
        const auto subsystem = issue.kind == application::ProjectOpenIssueKind::Media
            ? "media"
            : "project";
        logging::Logger::instance().log(
            logging::Level::Error,
            subsystem,
            "open",
            issue.cause,
            context);
        QMessageBox::warning(this, QCoreApplication::translate("MainWindow", "Could not open project"), fromUtf8(issue.cause));
        statusBar()->showMessage(QCoreApplication::translate("MainWindow", "Could not open project. The current project is unchanged."));
        finish_callback(false);
        return;
    }

    try {
        applyLoadedProject(std::move(*result.prepared));
        statusBar()->showMessage(QCoreApplication::translate("MainWindow", "Project opened."));
        finish_callback(true);
    } catch (const std::exception& error) {
        logging::Logger::instance().log(
            logging::Level::Error,
            "project",
            "open_commit",
            error.what(),
            {{"project_path", pathToUtf8(active_project_source_path_)},
             {"cause", error.what()}});
        QMessageBox::warning(this, QCoreApplication::translate("MainWindow", "Could not open project"), QCoreApplication::translate("MainWindow", "The prepared project could not be applied."));
        statusBar()->showMessage(QCoreApplication::translate("MainWindow", "Could not open project."));
        finish_callback(false);
    }
}
void MainWindow::applyLoadedProject(application::PreparedProject prepared) {
    const auto& loaded_document = prepared.document;
    if (edit_workspace_ != nullptr && edit_workspace_->controller() != nullptr) {
        edit_workspace_->controller()->clearHistory();
    } else {
        timeline_command_service_.clearHistory();
    }
    if (playback_controller_ != nullptr) {
        playback_controller_->invalidate(true);
    }
    if (audio_workspace_ != nullptr) audio_workspace_->clearSoloState();
    playback_is_playing_ = false;

    project_controller_.commitPrepared(
        std::move(prepared.media_library),
        std::move(prepared.image_editor_links),
        std::move(prepared.motion_links),
        std::move(prepared.timeline),
        std::move(prepared.active_project_path),
        loaded_document,
        std::move(prepared.saved_baseline));
    restored_autosave_.reset();
    ++project_generation_;
    pending_color_still_capture_.reset();
    copied_color_grade_.reset();
    if (color_workspace_ != nullptr) {
        color_workspace_->setCapturePending(false);
        color_workspace_->setCanApplyCopiedGrade(false);
    }
    clearActiveTimelineSelection();
    playback_frame_index_ = 0;
    if (editUi().timeline != nullptr) {
        editUi().timeline->setZoomFactor(loaded_document.timeline_zoom);
        editUi().timeline->setTrackRowHeights(
            loaded_document.timeline_video_row_height,
            loaded_document.timeline_audio_row_height);
    }
    if (editUi().timeline_scroll != nullptr) {
        editUi().timeline_scroll->horizontalScrollBar()->setValue(0);
    }

    populateMediaBrowser();
    refreshLinkedImageTargets();

    if (render_workspace_ != nullptr) {
        render_workspace_->refreshProjectSettings();
    }

    preview_widget_->clearFrame("Preview area\n\nImport media to display its first frame.");
    updateProjectDirtyState();

    if (timeline_model_.hasClip()) {
        std::optional<timeline::ClipLocation> first_clip_location;
        for (std::size_t track_index = 0;
             track_index < timeline_model_.trackCount() && !first_clip_location.has_value();
             ++track_index) {
            if (timeline_model_.clipCount(track_index) > 0) {
                first_clip_location = timeline::ClipLocation{track_index, 0};
            }
        }

        if (!first_clip_location.has_value()) {
            updateTimelineState();
            updatePlaybackControls();
            updatePlaybackStatus();
            updateHistoryActions();
            return;
        }

        setActiveTimelineSelection(*first_clip_location);
        const auto& clip = timeline_model_.tracks()[first_clip_location->track_index]
            .clips[first_clip_location->clip_index];
        if (timeline::isGeneratedClipKind(clip.kind)) {
            activateTimelineClipAt(
                first_clip_location->track_index,
                first_clip_location->clip_index,
                0,
                false);
        } else {
            const auto media_index = media_controller_.library().indexForPath(clip.source_path);
            if (media_index == media_controller_.library().size()) {
                throw std::runtime_error("The prepared project lost a timeline media item.");
            }
            const auto& media = media_items_[media_index];
            populateMediaBrowser(clip.source_path);
            if (!media.offline) preview_widget_->setFrame(media.first_frame);
            if (!media.offline) {
                activateTimelineClipAt(
                    first_clip_location->track_index,
                    first_clip_location->clip_index,
                    0,
                    false);
            }
        }
    } else if (!media_items_.empty()) {
        media_list_->setCurrentRow(0);
        updateMediaDetails(0);
    } else {
        updateTimelineState();
        updatePlaybackControls();
        updatePlaybackStatus();
    }

    updateTimelineState();
    updatePlaybackControls();
    updatePlaybackStatus();
    updateHistoryActions();
}
