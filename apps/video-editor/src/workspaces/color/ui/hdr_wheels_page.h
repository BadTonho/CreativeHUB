#pragma once

#include <creative_suite/effects/effects.h>

#include <QWidget>

#include <functional>

namespace ui {

// High Dynamic Range - Color Wheels page of the Color workspace's Motion
// Effects dock.
//
// Stage 2: wired to video.hdr_wheels when a handler is attached; standalone
// instances keep local Stage 1 defaults. Control object names are
// "colorHdrWheels*".
class HdrWheelsPage final : public QWidget {
public:
    explicit HdrWheelsPage(QWidget* parent = nullptr);

    void setEffectChangedHandler(
        std::function<void(const creative_suite::effects::EffectInstance&)> on_changed);
    void setEffect(const creative_suite::effects::EffectInstance& effect);

    // Restores every control to its documented default.
    void restoreDefaults();

private:
    void emitEffect();

    bool updating_ = false;
    std::function<void(const creative_suite::effects::EffectInstance&)> on_changed_;
};

}  // namespace ui
