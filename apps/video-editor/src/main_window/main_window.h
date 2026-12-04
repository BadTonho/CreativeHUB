#pragma once

#include "media/audio_waveform_cache.h"
#include "media/media_library.h"
#include "media/video_metadata.h"
#include "application/editor_session.h"
#include "application/voice_isolation_coordinator.h"
#include "application/media_controller.h"
#include "application/media_import_service.h"
#include "application/project_controller.h"
#include "application/project_open_service.h"
#include "application/timeline_command_service.h"
#include "playback/playback_controller.h"
#include "project/autosave_manager.h"
#include "project/project_document.h"
#include "system/performance_usage.h"
#include "timeline/timeline_history.h"
#include "timeline/timeline_model.h"
#include "ui/workspace/workspace_page_id.h"
#include "workspaces/edit/ui/edit_workspace.h"
#include "settings/shortcut_manager.h"

#include <QMainWindow>
#include <QByteArray>
#include <QString>
#include <QVariantMap>
#include <QThreadPool>
#include <QtGlobal>

#include <array>
#include <atomic>
#include <cstdint>
#include <filesystem>
#include <functional>
#include <memory>
#include <optional>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

class QDockWidget;
class QAction;
class QCloseEvent;
class QCheckBox;
class QComboBox;
class QDoubleSpinBox;
class QFontComboBox;
class QLabel;
class QPlainTextEdit;
class QPushButton;
class QProgressDialog;
class QPoint;
class QSlider;
class QSpinBox;
class QTabWidget;
class QScrollArea;
class QTimer;
class QToolButton;
class MediaBrowserBinTreeWidget;
class MediaBrowserListWidget;
class QListWidgetItem;
class QTreeWidgetItem;
class QVBoxLayout;
class PreviewWidget;
class SystemMemoryIndicator;
class EffectsToolboxWidget;
class EffectsListWidget;
class EffectsFavoritesWidget;
class QWidget;
namespace ui {
class FunctionPalette;
class EditWorkspace;
class AudioWorkspace;
class ColorWorkspace;
class FusionWorkspace;
class RenderWorkspace;
class WorkspaceHost;
class WorkspaceTransitionController;
}

namespace timeline {
class TimelineWidget;
class TimelineTrackHeaderOverlay;
}

namespace settings {
struct AutosaveSnapshotItem;
}

class MainWindowIntegrationTest;
class WorkspaceLayoutGalleryTest;
class QShowEvent;
class QResizeEvent;

class MainWindow final : public QMainWindow {
public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() override;

    // Opens a .csp project passed on the command line (for example by the Hub) once the event loop
    // starts, instead of offering unsaved-project recovery. Call before the event loop runs.
    void openProjectOnStartup(const std::filesystem::path& project_path);

protected:
    void closeEvent(QCloseEvent* event) override;
    void showEvent(QShowEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;
    bool eventFilter(QObject* watched, QEvent* event) override;

private:
    friend class MainWindowIntegrationTest;
    friend class WorkspaceLayoutGalleryTest;

    using ImportedMedia = application::ImportedMedia;
    using ActiveTransition = timeline::TransitionSelection;
    struct MediaImportIntent {
        enum class Destination { Browser, Timeline } destination = Destination::Browser;
        std::string bin_path;
        timeline::TrackId track_id = 0;
        std::int64_t timeline_frame = 0;
        std::optional<timeline::TrackKind> create_track_kind;
    };
    struct PendingColorStillCapture {
        std::uint64_t request_id = 0;
        std::uint64_t project_generation = 0;
        std::int64_t timeline_frame = 0;
        std::uint64_t composition_revision = 0;
        std::uint64_t playback_generation = 0;
        timeline::ClipId source_clip_id = 0;
    };
    void createMenus();
    void createWorkspace();
    void setWorkspacePage(ui::WorkspacePageId page);
    void handleWorkspacePageChanged(ui::WorkspacePageId page);
    void applyAudioTrackMix(
        timeline::TrackId track_id, double gain, bool muted, double pan,
        std::optional<timeline::AudioBusId> output_bus_id,
        std::vector<timeline::AudioSend> sends);
    void refreshAudioSelection();
    void scheduleVoiceIsolation();
    application::VoiceIsolationCoordinator* voice_isolation_coordinator_ = nullptr;
    void applyAudioClipEffects(timeline::ClipId id, std::vector<timeline::AudioEffectInstance> effects);
    void applyAudioTrackDucking(timeline::TrackId id, timeline::AudioDuckingSettings settings);
    void generateAudioDuckingCurve(timeline::TrackId id, timeline::AudioDuckingSettings settings);
    void applyAudioTrackEffects(
        timeline::TrackId track_id,
        std::vector<timeline::AudioEffectInstance> effects);
    void applyAudioBusMix(
        timeline::AudioBusId bus_id, double gain, bool muted, double pan);
    void applyAudioMasterMix(double gain, bool muted);
    void createAudioBus(const QString& name);
    void renameAudioBus(timeline::AudioBusId bus_id, const QString& name);
    void removeAudioBus(timeline::AudioBusId bus_id);
    void setAudioSoloState(
        std::vector<timeline::TrackId> track_ids,
        std::vector<timeline::AudioBusId> bus_ids);
    void refreshEffectsContext();
    void registerWorkspaceMenuAction(
        QAction* action, settings::ShortcutScope scope);
    void refreshWorkspaceMenuVisibility();
    void showSettingsDialog();
    void restoreDefaultLayout();
    void restoreWorkspaceLayout();
    void saveWorkspaceLayout();
    void showWorkspaceLayouts();
    void applyBuiltInWorkspaceLayout(int preset);
    QVariantMap captureWorkspaceLayout() const;
    bool applyWorkspaceLayout(const QVariantMap& snapshot);
    bool saveNamedWorkspaceLayout(const QString& name, const QString& id = {});
    bool renameNamedWorkspaceLayout(const QString& id, const QString& name);
    bool removeNamedWorkspaceLayout(const QString& id);
    bool applyNamedWorkspaceLayout(const QString& id);
    void restoreExpandedDockLayout();
    void persistMediaPoolWidth();
    void persistPreviewSidePanelWidths();
    void persistInspectorWidth();
    void schedulePreviewDockLayoutUpdate();
    void updatePreviewDockLayout();
    void setMediaPoolExpanded(
        bool expanded,
        std::optional<int> expanded_width_override = std::nullopt);
    void setInspectorExpanded(bool expanded);
    void applyExpandedDockLayout(
        bool media_pool_expanded,
        bool inspector_expanded,
        std::optional<int> media_pool_width_override = std::nullopt,
        std::optional<int> inspector_width_override = std::nullopt,
        bool force_rebuild = false);
    void updateMediaPoolExpandButton();
    void updateInspectorExpandButton();
    void applyInitialWindowLayout();
    void saveWindowGeometry();
    void activateMediaPoolGroup();
    void activateEffectsGroup();
    void updateMediaPoolActionState();
    void updateEffectsActionState();
    QWidget* createMediaBins();
    QWidget* createMediaPanel();
    QWidget* createEffectsToolbox();
    QWidget* createEffectsPanel();
    QWidget* createEffectsFavorites();
    void initializePlayback();
    void shutdownPlayback();
    void configurePreviewPerformanceMetrics(bool enabled);
    void flushPreviewPerformanceMetrics();
    void configureProjectAutosave(bool enabled, int interval_seconds);
    void autosaveProject();
    void cleanupRestoredAutosave();
    [[nodiscard]] std::vector<settings::AutosaveSnapshotItem>
    autosaveSnapshotsForSettings() const;
    [[nodiscard]] bool restoreAutosaveSnapshot(
        const QString& snapshot_path,
        const QString& project_path);
    void deleteAutosaveSnapshot(const QString& snapshot_path);
    void openAutosaveFolder(const QString& folder_path);
    void offerUnsavedProjectRecovery();
    [[nodiscard]] std::optional<std::filesystem::path> chooseRecoverySnapshot(
        const std::vector<project::AutosaveSnapshot>& snapshots,
        const QString& project_name);
    void openMedia();
    [[nodiscard]] bool startMediaImport(
        std::vector<std::filesystem::path> paths,
        std::optional<MediaImportIntent> intent = std::nullopt);
    void finishMediaImport(application::MediaImportBatchResult result);
    void updateMediaDetails(int row);
    void refreshFusionMediaChoices();
    void refreshFusionSelection();
    void refreshColorSelection();
    void populateMediaBrowser(
        const std::filesystem::path& selected_path = {},
        std::optional<std::string> selected_bin = std::nullopt);
    void selectMediaBrowserBin(const QString& path);
    void showMediaContextMenu(const QPoint& position);
    void editSelectedMediaInImageEditor();
    void editSelectedMediaInMotionStudio();
    void editTimelineImageClip(timeline::ClipId clip_id);
    void editTimelineVideoClipInMotionStudio(timeline::ClipId clip_id);
    void handleMediaBrowserMediaDrop(
        const QString& source_path,
        const QString& destination_bin);
    void handleExternalMediaFilesDrop(
        const QStringList& paths,
        const QString& destination_bin);
    void handleExternalTimelineFilesDrop(
        const QStringList& paths,
        timeline::TrackId track_id,
        qint64 timeline_frame);
    void handleExternalTimelineFilesGroupDrop(
        const QStringList& paths,
        timeline::TrackKind track_kind,
        qint64 timeline_frame);
    void handleMediaBrowserBinDrop(
        const QString& source_bin,
        const QString& destination_bin);
    void handleMediaBrowserListItemChanged(QListWidgetItem* item);
    void handleMediaBrowserBinItemChanged(QTreeWidgetItem* item, int column);
    void selectMediaBrowserListBin(const QString& path);
    void beginMediaBrowserBinEdit(const QString& path);
    void createBin();
    void moveSelectedMediaToBin();
    void removeSelectedMedia();
    void restoreSelectedMedia();
    [[nodiscard]] std::optional<std::size_t> selectedMediaIndex() const noexcept;
    [[nodiscard]] std::string selectedBinPath() const;
    void newProject();
    void showProjectSettingsDialog();
    void openProject();
    void openProjectFile(const std::filesystem::path& selected_project);
    void runStartupProjectAction();
    void saveProject();
    void saveProjectAs();
    [[nodiscard]] bool openProjectPath(
        const std::filesystem::path& source_path,
        std::optional<std::filesystem::path> active_project_path = std::nullopt,
        std::optional<project::ProjectDocument> saved_baseline = std::nullopt,
        std::function<void(bool)> completion = {});
    void finishProjectOpen(
        std::uint64_t work_id,
        std::uint64_t project_generation,
        application::ProjectOpenResult result);
    void setProjectLoadingState(bool loading);
    [[nodiscard]] bool confirmProjectChange();
    [[nodiscard]] bool saveProjectTo(
        const std::filesystem::path& project_path,
        const char* operation);
    [[nodiscard]] project::ProjectDocument currentProjectDocument() const;
    void updateProjectDirtyState();
    void initializeLinkedImageCompatibility();
    void refreshLinkedImageTargets();
    void pollLinkedImageOutputs();
    void refreshLinkedMotionTargets();
    void pollLinkedMotionOutputs();
    [[nodiscard]] bool openMotionStudio(
        media::MotionLinkReference link,
        const std::filesystem::path& source_path,
        const QString& origin_kind,
        const QString& source_kind,
        const timeline::TimelineClip* clip = nullptr);
    void refreshLinkedImageOutput(
        const media::LinkedImageReference& link,
        const std::filesystem::path& source_path,
        std::vector<timeline::ClipId> clip_ids,
        bool media_asset,
        std::uint64_t project_generation,
        std::uintmax_t size,
        std::filesystem::file_time_type modified);
    void applyLinkedImageRefresh(
        const media::LinkedImageReference& link,
        const std::filesystem::path& source_path,
        std::vector<timeline::ClipId> clip_ids,
        bool media_asset,
        std::uint64_t project_generation,
        std::uintmax_t size,
        std::filesystem::file_time_type modified,
        media::VideoMetadata metadata,
        media::VideoFrame frame,
        std::string failure);
    [[nodiscard]] bool launchLinkedImageEditor(
        const media::LinkedImageReference& link,
        const std::filesystem::path& source_path,
        std::optional<timeline::ClipId> clip_id = std::nullopt);
    void clearProjectState(
        int canvas_width = 1920,
        int canvas_height = 1080,
        timeline::FrameRate frame_rate = {30, 1});
    void applyLoadedProject(application::PreparedProject prepared);
    void handleMediaDropAt(
        const QString& source_path,
        timeline::TrackId track_id,
        qint64 timeline_frame);
    void handleMediaGroupDropAt(
        const QString& source_path,
        timeline::TrackKind track_kind,
        qint64 timeline_frame);
    void applyTimelineEditResult(
        const application::TimelineEditResult& result,
        bool stop_playback = true);
    void importCompositionInterchange();
    void exportCompositionInterchange();
    void updateHistoryActions();
    void updateTimelineState();
    void requestTimelineAudioWaveforms();
    void cancelTimelineAudioWaveforms() noexcept;
    void finishTimelineAudioWaveform(
        std::filesystem::path source_path,
        media::AudioWaveformSourceSignature signature,
        std::uint64_t project_generation,
        std::uint64_t work_id,
        std::optional<media::AudioWaveform> waveform,
        std::string failure);
    void updatePlaybackAudioParameters();
    void applyMonitorVolumePercent(int percent);
    void refreshPlaybackComposition();
    void captureColorStill();
    void handleColorStillCapture(const playback::PlaybackStillCaptureEvent& event);
    void encodeColorStill(PendingColorStillCapture capture, media::VideoFramePtr frame);
    void requestColorGalleryReference(quint64 request_id, const QString& still_id);
    void renameColorStill(const QString& id, const QString& name);
    void removeColorStill(const QString& id);
    [[nodiscard]] bool hasSelectedMedia() const noexcept;
    [[nodiscard]] std::optional<timeline::ClipLocation>
    selectedTimelineClipLocation() const noexcept;
    void synchronizeActiveTimelineSelection() noexcept;
    void setActiveTimelineSelection(timeline::ClipLocation location) noexcept;
    void clearActiveTimelineSelection() noexcept;
    [[nodiscard]] std::optional<std::size_t> selectedTimelineClipIndex() const noexcept;
    [[nodiscard]] bool selectedMediaMatchesTimeline() const noexcept;
    [[nodiscard]] bool canPreviewSelectedMedia() const noexcept;
    [[nodiscard]] bool canPlaybackSelectedMedia() const noexcept;
    [[nodiscard]] std::int64_t timelinePlayheadFrame() const noexcept;
    [[nodiscard]] const ui::EditWorkspaceUi& editUi() const noexcept;
    void sendPlaybackCommand(playback::PlaybackCommand command);
    void updatePlaybackControls();
    void updatePlaybackStatus();
    void handlePlaybackEvent(const playback::PlaybackControllerEvent& event);
    void handlePlaybackFrame(const playback::PlaybackFrameEvent& event);
    void handlePlaybackPosition(const playback::PlaybackPositionEvent& event);
    void handlePlaybackActivation(const playback::PlaybackActivationEvent& event);
    void handlePlaybackStateChanged(bool playing);
    void handlePlaybackFinished(bool during_playback, bool gap);
    void handlePlaybackError(const playback::PlaybackErrorEvent& event);
    void activateTimelineClip(
        std::size_t clip_index,
        std::int64_t target_frame,
        bool resume_playback);
    void activateTimelineClipAt(
        std::size_t track_index,
        std::size_t clip_index,
        std::int64_t target_frame,
        bool resume_playback,
        bool preserve_timeline_playhead = false);
    void commitTimelineClipActivation(
        timeline::ClipId clip_id,
        std::int64_t frame_index,
        bool show_cached_frame,
        bool preserve_timeline_playhead = false);

    QDockWidget* bins_dock_ = nullptr;
    QDockWidget* media_dock_ = nullptr;
    QDockWidget* toolbox_dock_ = nullptr;
    QDockWidget* favorites_dock_ = nullptr;
    QDockWidget* effects_dock_ = nullptr;
    QAction* effects_dock_view_action_ = nullptr;
    QDockWidget* preview_dock_ = nullptr;
    QDockWidget* inspector_dock_ = nullptr;
    QDockWidget* timeline_dock_ = nullptr;
    QDockWidget* render_settings_dock_ = nullptr;
    QDockWidget* audio_effects_dock_ = nullptr;
    QToolButton* media_pool_expand_button_ = nullptr;
    QToolButton* inspector_expand_button_ = nullptr;
    QByteArray workspace_expansion_restore_layout_state_;
    bool media_pool_expanded_ = false;
    bool inspector_expanded_ = false;
    bool preview_side_dock_full_height_ = false;
    bool preview_side_panel_widths_active_ = false;
    bool preview_side_layout_restore_pending_ = false;
    bool preview_side_width_restore_pending_ = false;
    bool preview_side_panel_layout_change_in_progress_ = false;
    bool preview_dock_layout_update_pending_ = false;
    bool restoring_default_dock_layout_ = false;
    bool expanded_dock_layout_restore_pending_ = false;
    bool expanded_dock_layout_change_in_progress_ = false;
    QTimer* media_pool_width_save_timer_ = nullptr;
    QTimer* preview_side_panel_width_save_timer_ = nullptr;
    QTimer* inspector_width_save_timer_ = nullptr;
    PreviewWidget* preview_widget_ = nullptr;
    ui::FunctionPalette* function_palette_ = nullptr;
    ui::EditWorkspace* edit_workspace_ = nullptr;
    ui::AudioWorkspace* audio_workspace_ = nullptr;
    ui::ColorWorkspace* color_workspace_ = nullptr;
    ui::FusionWorkspace* fusion_workspace_ = nullptr;
    ui::RenderWorkspace* render_workspace_ = nullptr;
    ui::WorkspaceHost* workspace_host_ = nullptr;
    ui::WorkspaceTransitionController* workspace_transition_controller_ =
        nullptr;
    QWidget* workspace_buttons_container_ = nullptr;
    QPushButton* edit_workspace_button_ = nullptr;
    QPushButton* fusion_workspace_button_ = nullptr;
    QPushButton* color_workspace_button_ = nullptr;
    QPushButton* audio_workspace_button_ = nullptr;
    QPushButton* render_workspace_button_ = nullptr;
    MediaBrowserListWidget* media_list_ = nullptr;
    MediaBrowserBinTreeWidget* bin_tree_ = nullptr;
    EffectsToolboxWidget* effects_toolbox_ = nullptr;
    EffectsFavoritesWidget* effects_favorites_ = nullptr;
    EffectsListWidget* effects_list_ = nullptr;
    QWidget* effects_catalog_host_ = nullptr;
    QVBoxLayout* effects_catalog_layout_ = nullptr;
    QTimer* preview_metrics_timer_ = nullptr;
    QTimer* autosave_timer_ = nullptr;
    QTimer* linked_image_poll_timer_ = nullptr;
    QTimer* linked_motion_poll_timer_ = nullptr;
    system_monitor::PerformanceSampler performance_sampler_;
    bool media_browser_inline_rename_pending_ = false;
    QAction* new_project_action_ = nullptr;
    QAction* project_settings_action_ = nullptr;
    QAction* open_project_action_ = nullptr;
    QAction* save_project_action_ = nullptr;
    QAction* save_project_as_action_ = nullptr;
    QAction* undo_action_ = nullptr;
    QAction* redo_action_ = nullptr;
    QAction* media_pool_action_ = nullptr;
    QAction* effects_action_ = nullptr;
    std::array<std::vector<QAction*>, 5> workspace_menu_actions_;
    std::optional<application::TimelineCommandService::EditBatchId> audio_gain_batch_id_;
    std::optional<application::TimelineCommandService::EditBatchId> color_grade_edit_batch_id_;
    std::optional<color::Graph> copied_color_grade_;
    std::unique_ptr<settings::ShortcutManager> shortcut_manager_;
    application::EditorSession editor_session_;
    std::unique_ptr<playback::PlaybackController> playback_controller_;
    playback::PreviewQuality playback_preview_quality_ =
        playback::PreviewQuality::Full;
    application::TimelineCommandService timeline_command_service_{editor_session_};
    application::MediaController media_controller_{editor_session_};
    application::ProjectController project_controller_{editor_session_};
    const std::vector<ImportedMedia>& media_items_ = editor_session_.mediaItems();
    const std::vector<std::string>& bin_paths_ = editor_session_.binPaths();
    const timeline::TimelineModel& timeline_model_ = editor_session_.timeline();
    // Stable identities are the source of truth for selection. The index
    // fields below remain as short-lived presentation/worker coordinates.
    std::optional<timeline::TrackId>& active_timeline_track_id_ =
        editor_session_.selectionForUi().active_track_id;
    std::optional<timeline::ClipId>& active_timeline_clip_id_ =
        editor_session_.selectionForUi().active_clip_id;
    std::optional<std::size_t> active_timeline_track_index_cache_;
    std::optional<std::size_t> active_timeline_clip_index_cache_;
    std::optional<std::int64_t>& preserved_timeline_playhead_frame_ =
        editor_session_.preservedPlayheadFrameForUi();
    std::optional<ActiveTransition>& active_transition_ =
        editor_session_.selectionForUi().active_transition;
    const std::optional<std::filesystem::path>& project_path_ =
        editor_session_.projectPath();
    const std::optional<project::ProjectDocument>& saved_project_document_ =
        editor_session_.savedProjectDocument();
    const bool& project_dirty_ = editor_session_.projectDirtyState();
    std::optional<project::AutosaveSnapshot> restored_autosave_;
    bool autosave_restore_confirmation_ = false;
    bool initial_window_layout_pending_ = false;
    bool playback_activation_loading_ = false;
    std::optional<MediaImportIntent> active_media_import_intent_;
    QThreadPool media_task_pool_;
    media::AudioWaveformCache audio_waveform_cache_;
    struct PendingAudioWaveform {
        media::AudioWaveformSourceSignature signature;
        std::uint64_t project_generation = 0;
        std::uint64_t work_id = 0;
        std::shared_ptr<std::atomic_bool> cancelled;
    };
    std::unordered_map<std::filesystem::path, PendingAudioWaveform>
        pending_audio_waveforms_;
    std::unordered_map<std::filesystem::path,
        media::AudioWaveformSourceSignature> failed_audio_waveforms_;
    std::uint64_t next_audio_waveform_work_id_ = 1;
    QProgressDialog* media_import_progress_ = nullptr;
    std::shared_ptr<std::atomic_bool> active_media_import_cancel_;
    std::uint64_t project_generation_ = 0;
    std::uint64_t next_color_still_request_id_ = 1;
    std::optional<PendingColorStillCapture> pending_color_still_capture_;
    std::uint64_t selection_generation_ = 0;
    std::uint64_t next_media_work_id_ = 1;
    std::uint64_t active_media_work_id_ = 0;
    std::uint64_t next_project_work_id_ = 1;
    std::uint64_t active_project_work_id_ = 0;
    struct LinkedImageWatchTarget {
        media::LinkedImageReference link;
        std::filesystem::path source_path;
        std::vector<timeline::ClipId> clip_ids;
        bool media_asset = false;
        bool has_signature = false;
        std::uintmax_t size = 0;
        std::filesystem::file_time_type modified{};
        bool refresh_pending = false;
    };
    std::vector<LinkedImageWatchTarget> linked_image_watch_targets_;
    struct LinkedMotionWatchTarget {
        media::MotionLinkReference link;
        std::filesystem::path source_path;
        std::vector<timeline::ClipId> clip_ids;
        bool media_asset = false;
        bool has_signature = false;
        std::uintmax_t size = 0;
        std::filesystem::file_time_type modified{};
        bool refresh_pending = false;
        bool missing_reported = false;
    };
    std::vector<LinkedMotionWatchTarget> linked_motion_watch_targets_;
    std::filesystem::path active_project_source_path_;
    bool project_load_pending_ = false;
    std::optional<std::filesystem::path> startup_project_path_;
    QProgressDialog* project_load_progress_ = nullptr;
    std::shared_ptr<std::atomic_bool> project_load_cancel_;
    std::function<void(bool)> project_open_completion_;
    std::vector<std::pair<QWidget*, bool>> project_loading_widget_states_;
    std::vector<std::pair<QAction*, bool>> project_loading_action_states_;
    std::int64_t& playback_frame_index_ = editor_session_.playheadFrameForUi();
    bool playback_is_playing_ = false;
};
