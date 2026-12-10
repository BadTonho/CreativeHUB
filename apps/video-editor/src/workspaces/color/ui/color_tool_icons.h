#pragma once

#include <QIcon>

namespace ui {

enum class ColorToolIcon {
    CameraRaw,
    ColorMatch,
    PrimariesBars,
    HdrWheels,
    RgbMixer,
    MotionEffects,
    Curves,
    ColorSlice,
    ChromaWarp,
    Qualifier,
    Window,
    Tracker,
    SmartMask,
    Blur,
    Key,
    InputSizing,
    Keyframes,
    Scopes,
    Info,
};

[[nodiscard]] QIcon colorToolIcon(ColorToolIcon kind);

}  // namespace ui
