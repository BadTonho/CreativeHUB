#pragma once

#include <creative_suite/effects/effects.h>

#include <QWidget>

#include <functional>

namespace ui {

// RGB Mixer page of the Color workspace's Motion Effects dock.
//
// Stage 2: wired to video.rgb_mixer when a handler is attached; standalone
// instances keep local Stage 1 defaults. Control object names are
// "colorRgbMixer*".
class RgbMixerPage final : public QWidget {
public:
    explicit RgbMixerPage(QWidget* parent = nullptr);

    void setEffectChangedHandler(
        std::function<void(const creative_suite::effects::EffectInstance&)> on_changed);
    void setEffect(const creative_suite::effects::EffectInstance& effect);

    // Restores every control to its documented default (identity mix,
    // Monochrome off, Preserve Luminance on).
    void restoreDefaults();

private:
    void emitEffect();
    void swapOutputs(const QString& first_output, const QString& second_output);

    bool updating_ = false;
    std::function<void(const creative_suite::effects::EffectInstance&)> on_changed_;
};

}  // namespace ui
