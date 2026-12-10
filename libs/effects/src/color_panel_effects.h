#pragma once

#include <creative_suite/effects/effects.h>

namespace creative_suite::effects::detail {

void applyRgbMixerEffect(media::RgbaFrame& frame, const EffectInstance& effect) noexcept;
void applyHdrWheelsEffect(media::RgbaFrame& frame, const EffectInstance& effect) noexcept;
void applyCameraRawEffect(media::RgbaFrame& frame, const EffectInstance& effect) noexcept;
void applyMotionEffectsEffect(media::RgbaFrame& frame, const EffectInstance& effect) noexcept;

}  // namespace creative_suite::effects::detail
