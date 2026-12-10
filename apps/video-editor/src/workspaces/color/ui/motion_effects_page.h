#pragma once

#include <creative_suite/effects/effects.h>

#include <QWidget>

#include <functional>

namespace ui {

// Motion Effects page of the Color workspace's Motion Effects dock: temporal
// noise reduction, spatial noise reduction and motion blur.
//
// Stage 2: wired to video.motion_effects when a handler is attached; standalone
// instances keep local Stage 1 defaults. Control object names are
// "colorMotionEffects*".
class MotionEffectsPage final : public QWidget {
public:
    explicit MotionEffectsPage(QWidget* parent = nullptr);

    void setEffectChangedHandler(
        std::function<void(const creative_suite::effects::EffectInstance&)> on_changed);
    void setEffect(const creative_suite::effects::EffectInstance& effect);

    // Restores every control to its documented default.
    void restoreDefaults();

private:
    void updateTemporalControlsEnabled();
    void emitEffect();

    bool updating_ = false;
    std::function<void(const creative_suite::effects::EffectInstance&)> on_changed_;
};

}  // namespace ui
