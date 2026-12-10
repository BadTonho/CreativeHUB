#pragma once

#include <creative_suite/effects/effects.h>

#include <QWidget>

#include <functional>

namespace ui {

// Primaries - Color Bars page of the Color workspace's Motion Effects dock.
//
// Stage 2: wired to video.primary_grade when a handler is attached; standalone
// instances keep local Stage 1 defaults. Control object names are
// "colorPrimariesBars*".
class PrimariesBarsPage final : public QWidget {
public:
    explicit PrimariesBarsPage(QWidget* parent = nullptr);

    void setEffectChangedHandler(
        std::function<void(const creative_suite::effects::EffectInstance&)> on_changed);
    void setAutoBalanceHandler(std::function<void()> on_auto_balance);
    void setEffect(const creative_suite::effects::EffectInstance& effect);

    // Restores every control to its documented default.
    void restoreDefaults();

private:
    void emitEffect();

    bool updating_ = false;
    bool emitting_ = false;
    std::function<void(const creative_suite::effects::EffectInstance&)> on_changed_;
    std::function<void()> on_auto_balance_;
};

}  // namespace ui
