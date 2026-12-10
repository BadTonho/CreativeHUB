#pragma once

#include <creative_suite/effects/effects.h>

#include <QWidget>

#include <functional>

class QLabel;

namespace ui {

// Camera Raw page of the Color workspace's Motion Effects dock.
//
// Stage 2: wired to video.camera_raw when a handler is attached; standalone
// instances keep local Stage 1 defaults. Control object names are
// "colorCameraRaw*".
class CameraRawPage final : public QWidget {
public:
    explicit CameraRawPage(QWidget* parent = nullptr);

    void setEffectChangedHandler(
        std::function<void(const creative_suite::effects::EffectInstance&)> on_changed);
    void setEffect(const creative_suite::effects::EffectInstance& effect);

    // Text for the detected camera format shown in the page header. Empty
    // when no raw source is selected.
    void setCameraFormat(const QString& text);

    // Restores every control to its documented default.
    void restoreDefaults();

private:
    void updateDecodeControlsEnabled();
    void emitEffect();

    bool updating_ = false;
    QLabel* camera_format_ = nullptr;
    std::function<void(const creative_suite::effects::EffectInstance&)> on_changed_;
};

}  // namespace ui
