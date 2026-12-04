#include "main_window/main_window.h"

#include "logging/logger.h"
#include "main_window/main_window_support.h"
#include "settings/shortcut_manager.h"
#include "settings/user_preferences.h"
#include "rendering/preview_performance_metrics.h"
#include "workspaces/render/ui/render_workspace.h"
#include "ui/workspace/workspace_transition_controller.h"

#include <QDateTime>
#include <QDialog>
#include <QAbstractItemView>
#include <QFileInfo>
#include <QCloseEvent>
#include <QDockWidget>
#include <QHBoxLayout>
#include <QLabel>
#include <QListWidget>
#include <QPushButton>
#include <QResizeEvent>
#include <QSettings>
#include <QStatusBar>
#include <QTimer>
#include <QVBoxLayout>

#include <algorithm>
#include <limits>
#include <memory>
#include <vector>
#include <QCoreApplication>

namespace {

QString snapshotDateText(const project::AutosaveSnapshot& snapshot) {
    const auto modified = QFileInfo(
        main_window_detail::fromUtf8(
            main_window_detail::pathToUtf8(snapshot.path))).lastModified();
    return modified.isValid()
        ? modified.toLocalTime().toString(Qt::TextDate)
        : QStringLiteral("Unknown time");
}

} // namespace

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent),
      shortcut_manager_(std::make_unique<settings::ShortcutManager>()) {
    media_task_pool_.setMaxThreadCount(1);
    media_task_pool_.setExpiryTimeout(-1);
    setWindowTitle(QCoreApplication::translate("MainWindow", "Video Editor"));
    QSettings settings;
    const auto saved_preview_quality = settings.value(
        "preview/playback_quality", 0).toInt();
    playback_preview_quality_ = saved_preview_quality == 1
        ? playback::PreviewQuality::Half
        : saved_preview_quality == 2
            ? playback::PreviewQuality::Quarter
            : playback::PreviewQuality::Full;
    const auto saved_geometry = settings.value(
        "workspace/window_geometry").toByteArray();
    const bool restored_geometry = !saved_geometry.isEmpty() &&
        restoreGeometry(saved_geometry);
    if (!restored_geometry) {
        resize(1280, 720);
        initial_window_layout_pending_ = true;
        setWindowState(windowState() | Qt::WindowMaximized);
    } else if (settings.value(
                   "workspace/window_maximized", false).toBool()) {
        setWindowState(windowState() | Qt::WindowMaximized);
    }
    setDockOptions(QMainWindow::AnimatedDocks |
                   QMainWindow::AllowNestedDocks |
                   QMainWindow::AllowTabbedDocks |
                   QMainWindow::GroupedDragging);
    setStyleSheet(
        "QMainWindow::separator {"
        " background: #4d4d4d;"
        " width: 5px;"
        " height: 5px;"
        "}"
        "QMainWindow::separator:hover {"
        " background: #66b7ed;"
        "}");

    createWorkspace();
    createMenus();
    restoreWorkspaceLayout();
    if (preview_dock_ != nullptr) {
        connect(preview_dock_, &QDockWidget::dockLocationChanged,
                this, [this](Qt::DockWidgetArea) {
                    schedulePreviewDockLayoutUpdate();
                });
        preview_dock_->installEventFilter(this);
        schedulePreviewDockLayoutUpdate();
    }
    expanded_dock_layout_restore_pending_ =
        settings.contains("workspace/media_pool_width") ||
        settings.contains("workspace/media_pool_expanded_width") ||
        settings.contains("workspace/media_pool_normal_width") ||
        settings.contains("workspace/inspector_width");
    initializePlayback();
    initializeLinkedImageCompatibility();
    configurePreviewPerformanceMetrics(
        settings::previewPerformanceMetricsEnabled());

    project_controller_.establishBaseline(currentProjectDocument());
    updateProjectDirtyState();

    configureProjectAutosave(
        settings::projectAutosaveEnabled(),
        settings::projectAutosaveIntervalSeconds());

    statusBar()->showMessage(QCoreApplication::translate("MainWindow", "Ready"));

    if (initial_window_layout_pending_) {
        QTimer::singleShot(0, this, [this]() { applyInitialWindowLayout(); });
    }
    QTimer::singleShot(0, this, [this]() { runStartupProjectAction(); });
}

void MainWindow::openProjectOnStartup(const std::filesystem::path& project_path) {
    startup_project_path_ = project_path;
}

void MainWindow::runStartupProjectAction() {
    if (!startup_project_path_.has_value()) {
        offerUnsavedProjectRecovery();
        return;
    }
    // Unsaved-project snapshots stay on disk and are offered at the next plain startup.
    const auto project_path = std::move(*startup_project_path_);
    startup_project_path_.reset();
    openProjectFile(project_path);
}

MainWindow::~MainWindow() {
    delete voice_isolation_coordinator_; voice_isolation_coordinator_ = nullptr;
    if (autosave_timer_ != nullptr) autosave_timer_->stop();
    if (linked_image_poll_timer_ != nullptr) linked_image_poll_timer_->stop();
    if (linked_motion_poll_timer_ != nullptr) linked_motion_poll_timer_->stop();
    cancelTimelineAudioWaveforms();
    if (active_media_import_cancel_) {
        active_media_import_cancel_->store(true, std::memory_order_relaxed);
    }
    if (project_load_cancel_) {
        project_load_cancel_->store(true, std::memory_order_relaxed);
    }
    media_task_pool_.waitForDone();
    configurePreviewPerformanceMetrics(false);
    shutdownPlayback();
}

void MainWindow::closeEvent(QCloseEvent* event) {
    if (!confirmProjectChange()) {
        event->ignore();
        return;
    }

    if (render_workspace_ != nullptr) {
        render_workspace_->prepareForApplicationClose();
    }

    if (workspace_transition_controller_ != nullptr) {
        workspace_transition_controller_->prepareForClose();
    }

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
    cleanupRestoredAutosave();
    persistPreviewSidePanelWidths();
    saveWorkspaceLayout();
    saveWindowGeometry();
    event->accept();
}

void MainWindow::showEvent(QShowEvent* event) {
    QMainWindow::showEvent(event);
    if (preview_side_layout_restore_pending_) {
        QTimer::singleShot(100, this, [this] {
            preview_side_layout_restore_pending_ = false;
            if (preview_side_width_restore_pending_ && preview_dock_ != nullptr &&
                !preview_dock_->isHidden() && !preview_dock_->isFloating()) {
                const auto area = dockWidgetArea(preview_dock_);
                const auto preview_origin = preview_dock_->mapTo(this, QPoint(0, 0));
                const auto preview_rect = QRect(preview_origin, preview_dock_->size());
                const auto client_rect = contentsRect();
                constexpr int kOuterEdgeTolerance = 64;
                const bool at_outer_edge =
                    (area == Qt::LeftDockWidgetArea &&
                     preview_rect.left() <= client_rect.left() + kOuterEdgeTolerance) ||
                    (area == Qt::RightDockWidgetArea &&
                     preview_rect.right() >= client_rect.right() - kOuterEdgeTolerance);
                QSettings settings;
                if (at_outer_edge) {
                    preview_side_panel_layout_change_in_progress_ = true;
                    const int media_width = settings.value(
                        "workspace/preview_side_media_pool_width", 0).toInt();
                    const int toolbox_width = settings.value(
                        "workspace/preview_side_toolbox_width", 0).toInt();
                    const int effects_width = settings.value(
                        "workspace/preview_side_effects_width", 0).toInt();
                    const auto dockRect = [this](QDockWidget* dock) {
                        return dock == nullptr ? QRect{} : QRect(
                            dock->mapTo(this, QPoint(0, 0)), dock->size());
                    };
                    const auto nearestCompanion = [this, &dockRect](
                        const QRect& group_rect,
                        const std::vector<QDockWidget*>& group) -> QDockWidget* {
                        const std::vector<QDockWidget*> candidates{
                            bins_dock_, media_dock_, toolbox_dock_, favorites_dock_,
                            effects_dock_, preview_dock_, inspector_dock_, timeline_dock_};
                        QDockWidget* best = nullptr;
                        int best_gap = std::numeric_limits<int>::max();
                        for (auto* candidate : candidates) {
                            if (candidate == nullptr || !candidate->isVisible() ||
                                std::find(group.begin(), group.end(), candidate) != group.end()) {
                                continue;
                            }
                            const auto rect = dockRect(candidate);
                            const int overlap = std::max(0,
                                std::min(group_rect.bottom(), rect.bottom()) -
                                std::max(group_rect.top(), rect.top()) + 1);
                            if (overlap < std::min(group_rect.height(), rect.height()) / 3) {
                                continue;
                            }
                            const int gap = std::max(0,
                                std::max(group_rect.left() - rect.right(),
                                         rect.left() - group_rect.right()) - 1);
                            if (gap < best_gap) {
                                best_gap = gap;
                                best = candidate;
                            }
                        }
                        return best;
                    };
                    if (media_width > 0 && bins_dock_ != nullptr && media_dock_ != nullptr) {
                        const std::vector<QDockWidget*> group{bins_dock_, media_dock_};
                        const auto rect = dockRect(bins_dock_).united(dockRect(media_dock_));
                        if (auto* companion = nearestCompanion(rect, group)) {
                            const int current = std::max(bins_dock_->width(), media_dock_->width());
                            resizeDocks(
                                {bins_dock_, companion},
                                {media_width, std::max(companion->minimumWidth(),
                                    companion->width() + current - media_width)},
                                Qt::Horizontal);
                        }
                    }
                    if (toolbox_width > 0 && effects_width > 0 &&
                        toolbox_dock_ != nullptr && effects_dock_ != nullptr) {
                        const std::vector<QDockWidget*> group{
                            toolbox_dock_, favorites_dock_, effects_dock_};
                        const auto rect = dockRect(toolbox_dock_)
                            .united(dockRect(favorites_dock_))
                            .united(dockRect(effects_dock_));
                        if (auto* companion = nearestCompanion(rect, group)) {
                            const int current = toolbox_dock_->width() + effects_dock_->width();
                            const int saved = toolbox_width + effects_width;
                            resizeDocks(
                                {toolbox_dock_, effects_dock_, companion},
                                {toolbox_width, effects_width,
                                 std::max(companion->minimumWidth(),
                                     companion->width() + current - saved)},
                                Qt::Horizontal);
                        }
                    }
                    layout()->activate();
                    preview_side_panel_layout_change_in_progress_ = false;
                }
                preview_side_width_restore_pending_ = false;
            }
            schedulePreviewDockLayoutUpdate();
        });
    } else {
        schedulePreviewDockLayoutUpdate();
    }
    if (!expanded_dock_layout_restore_pending_) return;
    expanded_dock_layout_restore_pending_ = false;
    QTimer::singleShot(0, this, [this] {
        QTimer::singleShot(0, this, [this] {
            restoreExpandedDockLayout();
        });
    });
}

void MainWindow::resizeEvent(QResizeEvent* event) {
    QMainWindow::resizeEvent(event);
    schedulePreviewDockLayoutUpdate();
}

void MainWindow::configureProjectAutosave(bool enabled, int interval_seconds) {
    if (autosave_timer_ == nullptr) {
        autosave_timer_ = new QTimer(this);
        connect(autosave_timer_, &QTimer::timeout,
                this, &MainWindow::autosaveProject);
    }

    autosave_timer_->setInterval(std::max(1, interval_seconds) * 1000);
    if (enabled) autosave_timer_->start();
    else autosave_timer_->stop();
}

std::optional<std::filesystem::path> MainWindow::chooseRecoverySnapshot(
    const std::vector<project::AutosaveSnapshot>& snapshots,
    const QString& project_name) {
    if (snapshots.empty()) return std::nullopt;

    QDialog dialog(this);
    dialog.setWindowTitle(QCoreApplication::translate("MainWindow", "Project Recovery"));
    dialog.setModal(true);
    dialog.resize(620, 360);
    auto* layout = new QVBoxLayout(&dialog);
    auto* description = new QLabel(
        QString(QCoreApplication::translate("MainWindow", "Recovery snapshots were found for %1. Select one to restore, ") +
                QCoreApplication::translate("MainWindow", "or ignore them for now.")).arg(project_name),
        &dialog);
    description->setWordWrap(true);
    auto* list = new QListWidget(&dialog);
    list->setSelectionMode(QAbstractItemView::SingleSelection);

    auto available_snapshots = snapshots;
    for (const auto& snapshot : available_snapshots) {
        new QListWidgetItem(
            QString(QCoreApplication::translate("MainWindow", "%1 — %2"))
                .arg(snapshotDateText(snapshot),
                     main_window_detail::fromUtf8(
                         main_window_detail::pathToUtf8(snapshot.path.filename()))),
            list);
    }
    if (list->count() > 0) list->setCurrentRow(0);

    auto* buttons = new QHBoxLayout();
    auto* restore = new QPushButton(QCoreApplication::translate("MainWindow", "Restore"), &dialog);
    auto* ignore = new QPushButton(QCoreApplication::translate("MainWindow", "Ignore"), &dialog);
    auto* remove = new QPushButton(QCoreApplication::translate("MainWindow", "Delete"), &dialog);
    buttons->addWidget(restore);
    buttons->addWidget(remove);
    buttons->addStretch();
    buttons->addWidget(ignore);
    layout->addWidget(description);
    layout->addWidget(list, 1);
    layout->addLayout(buttons);

    std::optional<std::filesystem::path> selected_path;
    connect(restore, &QPushButton::clicked, &dialog, [&]() {
        const auto row = list->currentRow();
        if (row < 0 || row >= static_cast<int>(available_snapshots.size())) return;
        selected_path = available_snapshots[static_cast<std::size_t>(row)].path;
        dialog.accept();
    });
    connect(ignore, &QPushButton::clicked, &dialog, &QDialog::reject);
    connect(remove, &QPushButton::clicked, &dialog, [&]() {
        auto* item = list->currentItem();
        if (item == nullptr) return;
        const auto row = list->row(item);
        if (row < 0 || row >= static_cast<int>(available_snapshots.size())) return;
        const auto path = available_snapshots[static_cast<std::size_t>(row)].path;
        try {
            project_controller_.removeSnapshot(path);
            available_snapshots.erase(
                available_snapshots.begin() + row);
            delete list->takeItem(row);
            if (list->count() == 0) dialog.reject();
            else list->setCurrentRow(0);
        } catch (const project::ProjectError& error) {
            logging::Logger::instance().log(
                logging::Level::Warning,
                "project",
                "autosave_remove",
                error.what(),
                {{"snapshot_path", main_window_detail::pathToUtf8(path)}});
        }
    });

    if (dialog.exec() != QDialog::Accepted) return std::nullopt;
    return selected_path;
}

void MainWindow::offerUnsavedProjectRecovery() {
    if (!settings::projectAutosaveEnabled()) return;
    const auto snapshots = project_controller_.unsavedSnapshots();
    if (snapshots.empty()) return;

    const auto selected = chooseRecoverySnapshot(
        snapshots, QStringLiteral("an unsaved project"));
    if (!selected.has_value()) return;

    project::ProjectDocument blank_document;
    blank_document.bins = {"Unsorted"};
    static_cast<void>(openProjectPath(
        *selected,
        std::nullopt,
        std::move(blank_document),
        [this, snapshot = *selected](bool succeeded) {
            if (!succeeded) return;
            restored_autosave_ = project::AutosaveSnapshot{snapshot, {}, {}};
        }));
}
