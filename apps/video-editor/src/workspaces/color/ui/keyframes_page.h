#pragma once

#include <QWidget>
#include <QtGlobal>

#include <functional>
#include <vector>

namespace ui {

// Keyframes page of the Color workspace's Keyframes dock: a track list
// (Master, Corrector 1, Sizing) beside a timeline with a playhead and keyframe
// markers.
//
// Stage 2: syncs playhead, clip duration/FPS, real Power Window keyframes,
// track enable state, filter, zoom and lock with ColorWorkspace when handlers
// are attached; standalone instances keep Stage 1 defaults. Control object
// names are "colorKeyframes*".
class KeyframesPage final : public QWidget {
public:
    explicit KeyframesPage(QWidget* parent = nullptr);

    void setTimelineContext(qint64 clip_start_frame, qint64 clip_duration_frames,
        int fps_numerator, int fps_denominator);
    void setPlayheadFrame(qint64 timeline_frame);
    void setTrackKeyframes(std::vector<double> corrector_fractions,
        std::vector<double> sizing_fractions);
    void setTrackEnabledState(bool corrector_enabled, bool sizing_enabled);

    void setSeekRequestedHandler(std::function<void(qint64)> on_seek);
    void setAddKeyframeHandler(std::function<void(int, qint64)> on_add_keyframe);
    void setTrackEnabledChangedHandler(std::function<void(int, bool)> on_track_enabled);

    // Restores the playhead, the sample keyframes and every control.
    void restoreDefaults();

private:
    void applyRowVisibility();

    bool updating_ = false;
    bool collapsed_ = false;
    qint64 clip_start_frame_ = 0;
    qint64 clip_duration_frames_ = 0;
    int fps_numerator_ = 60;
    int fps_denominator_ = 1;
    std::function<void(qint64)> on_seek_;
    std::function<void(int, qint64)> on_add_keyframe_;
    std::function<void(int, bool)> on_track_enabled_;
};

}  // namespace ui
