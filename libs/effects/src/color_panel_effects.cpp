#include "color_panel_effects.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <numbers>
#include <vector>

namespace creative_suite::effects::detail {
namespace {

std::uint8_t toByteUnit(double v) noexcept {
    return static_cast<std::uint8_t>(std::lround(std::clamp(v, 0.0, 1.0) * 255.0));
}

double rec709Luma(double r, double g, double b) noexcept {
    return 0.2126 * r + 0.7152 * g + 0.0722 * b;
}

double smoothstep(double edge0, double edge1, double x) noexcept {
    if (std::abs(edge1 - edge0) < 1e-6) return x < edge0 ? 0.0 : 1.0;
    const double t = std::clamp((x - edge0) / (edge1 - edge0), 0.0, 1.0);
    return t * t * (3.0 - 2.0 * t);
}

void rotateHue(double& r, double& g, double& b, double radians) noexcept {
    if (std::abs(radians) < 1e-6) return;
    const double cos_a = std::cos(radians);
    const double sin_a = std::sin(radians);
    constexpr double kOneThird = 1.0 / 3.0;
    const double sqrt_one_third = std::sqrt(kOneThird);
    const double m00 = cos_a + (1.0 - cos_a) * kOneThird;
    const double m01 = kOneThird * (1.0 - cos_a) - sqrt_one_third * sin_a;
    const double m02 = kOneThird * (1.0 - cos_a) + sqrt_one_third * sin_a;
    const double m10 = kOneThird * (1.0 - cos_a) + sqrt_one_third * sin_a;
    const double m11 = cos_a + kOneThird * (1.0 - cos_a);
    const double m12 = kOneThird * (1.0 - cos_a) - sqrt_one_third * sin_a;
    const double m20 = kOneThird * (1.0 - cos_a) - sqrt_one_third * sin_a;
    const double m21 = kOneThird * (1.0 - cos_a) + sqrt_one_third * sin_a;
    const double m22 = cos_a + kOneThird * (1.0 - cos_a);
    const double nr = m00 * r + m01 * g + m02 * b;
    const double ng = m10 * r + m11 * g + m12 * b;
    const double nb = m20 * r + m21 * g + m22 * b;
    r = nr;
    g = ng;
    b = nb;
}

// Fast 3x3 box blur on a single float luma buffer for unsharp masking / midtone detail.
void boxBlur3x3(const std::vector<float>& src, int w, int h, std::vector<float>& dst) {
    dst.resize(src.size());
    for (int y = 0; y < h; ++y) {
        const int y0 = std::max(0, y - 1);
        const int y2 = std::min(h - 1, y + 1);
        for (int x = 0; x < w; ++x) {
            const int x0 = std::max(0, x - 1);
            const int x2 = std::min(w - 1, x + 1);
            const float sum =
                src[static_cast<std::size_t>(y0) * w + x0] +
                src[static_cast<std::size_t>(y0) * w + x] +
                src[static_cast<std::size_t>(y0) * w + x2] +
                src[static_cast<std::size_t>(y) * w + x0] +
                src[static_cast<std::size_t>(y) * w + x] +
                src[static_cast<std::size_t>(y) * w + x2] +
                src[static_cast<std::size_t>(y2) * w + x0] +
                src[static_cast<std::size_t>(y2) * w + x] +
                src[static_cast<std::size_t>(y2) * w + x2];
            dst[static_cast<std::size_t>(y) * w + x] = sum / 9.0F;
        }
    }
}

}  // namespace

void applyRgbMixerEffect(media::RgbaFrame& frame, const EffectInstance& effect) noexcept {
    const double rr = parameterValue(effect, "rr");
    const double rg = parameterValue(effect, "rg");
    const double rb = parameterValue(effect, "rb");
    const double gr = parameterValue(effect, "gr");
    const double gg = parameterValue(effect, "gg");
    const double gb = parameterValue(effect, "gb");
    const double br = parameterValue(effect, "br");
    const double bg = parameterValue(effect, "bg");
    const double bb = parameterValue(effect, "bb");
    const bool monochrome = parameterValue(effect, "monochrome") >= 0.5;
    const bool preserve_luma = parameterValue(effect, "preserve_luminance") >= 0.5;

    const bool is_identity = !monochrome &&
        std::abs(rr - 1.0) < 1e-6 && std::abs(rg) < 1e-6 && std::abs(rb) < 1e-6 &&
        std::abs(gr) < 1e-6 && std::abs(gg - 1.0) < 1e-6 && std::abs(gb) < 1e-6 &&
        std::abs(br) < 1e-6 && std::abs(bg) < 1e-6 && std::abs(bb - 1.0) < 1e-6;
    if (is_identity) return;

    for (int y = 0; y < frame.height; ++y) {
        auto* pixel = frame.rgba_pixels.data() +
            static_cast<std::size_t>(y) * static_cast<std::size_t>(frame.stride);
        for (int x = 0; x < frame.width; ++x, pixel += 4) {
            const double r = pixel[0] / 255.0;
            const double g = pixel[1] / 255.0;
            const double b = pixel[2] / 255.0;
            const double orig_luma = rec709Luma(r, g, b);

            double nr = rr * r + rg * g + rb * b;
            double ng = gr * r + gg * g + gb * b;
            double nb = br * r + bg * g + bb * b;

            if (monochrome) {
                const double mono = rec709Luma(nr, ng, nb);
                nr = mono;
                ng = mono;
                nb = mono;
            }

            if (preserve_luma) {
                const double new_luma = rec709Luma(nr, ng, nb);
                if (new_luma > 1e-5 && orig_luma > 1e-5) {
                    const double scale = std::clamp(orig_luma / new_luma, 0.0, 4.0);
                    nr *= scale;
                    ng *= scale;
                    nb *= scale;
                } else {
                    const double delta = orig_luma - new_luma;
                    nr += delta;
                    ng += delta;
                    nb += delta;
                }
            }

            pixel[0] = toByteUnit(nr);
            pixel[1] = toByteUnit(ng);
            pixel[2] = toByteUnit(nb);
        }
    }
}

void applyHdrWheelsEffect(media::RgbaFrame& frame, const EffectInstance& effect) noexcept {
    struct Zone {
        double x = 0.0;
        double y = 0.0;
        double exp = 0.0;
        double sat = 1.0;
        double range = 0.0;
    };
    const Zone dark{
        parameterValue(effect, "dark_x"),
        parameterValue(effect, "dark_y"),
        parameterValue(effect, "dark_exp"),
        parameterValue(effect, "dark_sat"),
        parameterValue(effect, "dark_range"),
    };
    const Zone shadow{
        parameterValue(effect, "shadow_x"),
        parameterValue(effect, "shadow_y"),
        parameterValue(effect, "shadow_exp"),
        parameterValue(effect, "shadow_sat"),
        parameterValue(effect, "shadow_range"),
    };
    const Zone light{
        parameterValue(effect, "light_x"),
        parameterValue(effect, "light_y"),
        parameterValue(effect, "light_exp"),
        parameterValue(effect, "light_sat"),
        parameterValue(effect, "light_range"),
    };
    const Zone global{
        parameterValue(effect, "global_x"),
        parameterValue(effect, "global_y"),
        parameterValue(effect, "global_exp"),
        parameterValue(effect, "global_sat"),
        0.0,
    };
    const double temp = parameterValue(effect, "temp");
    const double tint = parameterValue(effect, "tint");
    const double hue = parameterValue(effect, "hue");
    const double contrast = parameterValue(effect, "contrast");
    const double pivot = parameterValue(effect, "pivot");
    const double midtone_detail = parameterValue(effect, "midtone_detail");
    const double black_offset = parameterValue(effect, "black_offset");

    auto zone_identity = [](const Zone& z) {
        return std::abs(z.x) < 1e-6 && std::abs(z.y) < 1e-6 &&
            std::abs(z.exp) < 1e-6 && std::abs(z.sat - 1.0) < 1e-6;
    };
    if (zone_identity(dark) && zone_identity(shadow) && zone_identity(light) &&
        zone_identity(global) && std::abs(temp) < 1e-6 && std::abs(tint) < 1e-6 &&
        std::abs(hue) < 1e-6 && std::abs(contrast - 1.0) < 1e-6 &&
        std::abs(midtone_detail) < 1e-6 && std::abs(black_offset) < 1e-6) {
        return;
    }

    // Zone falloff pivot points in [0, 1] luminance space, modulated by range.
    const double dark_hi = std::clamp(0.32 + (dark.range + 1.5) * 0.08, 0.08, 0.75);
    const double shadow_hi = std::clamp(0.58 + (shadow.range - 1.0) * 0.08, 0.18, 0.90);
    const double light_lo = std::clamp(0.42 + (light.range + 1.0) * 0.08, 0.10, 0.85);

    const double pivot_luma = std::clamp(0.435 + pivot * 0.25, 0.05, 0.95);
    const double hue_rad = hue * std::numbers::pi / 180.0;

    auto apply_zone = [](double& r, double& g, double& b, const Zone& z, double w) noexcept {
        if (w <= 1e-6) return;
        const double gain = std::pow(2.0, z.exp * w * 0.5);
        r *= gain;
        g *= gain;
        b *= gain;

        // Chromaticity shift from wheel (x, y)
        if (std::abs(z.x) > 1e-6 || std::abs(z.y) > 1e-6) {
            const double scale = 0.25 * w;
            const double dr = (z.x * 0.85 - z.y * 0.35) * scale;
            const double dg = (-z.x * 0.25 + z.y * 0.75) * scale;
            const double db = (-z.x * 0.60 - z.y * 0.40) * scale;
            r += dr;
            g += dg;
            b += db;
        }

        if (std::abs(z.sat - 1.0) > 1e-6) {
            const double eff_sat = 1.0 + (z.sat - 1.0) * w;
            const double luma = rec709Luma(r, g, b);
            r = luma + (r - luma) * eff_sat;
            g = luma + (g - luma) * eff_sat;
            b = luma + (b - luma) * eff_sat;
        }
    };

    for (int y = 0; y < frame.height; ++y) {
        auto* pixel = frame.rgba_pixels.data() +
            static_cast<std::size_t>(y) * static_cast<std::size_t>(frame.stride);
        for (int x = 0; x < frame.width; ++x, pixel += 4) {
            double r = pixel[0] / 255.0;
            double g = pixel[1] / 255.0;
            double b = pixel[2] / 255.0;
            const double luma = rec709Luma(r, g, b);

            const double w_dark = 1.0 - smoothstep(0.0, dark_hi, luma);
            const double w_shadow = 1.0 - smoothstep(0.05, shadow_hi, luma);
            const double w_light = smoothstep(light_lo, 1.0, luma);

            apply_zone(r, g, b, dark, w_dark);
            apply_zone(r, g, b, shadow, w_shadow);
            apply_zone(r, g, b, light, w_light);
            apply_zone(r, g, b, global, 1.0);

            // Global footer controls
            if (std::abs(temp) > 1e-6 || std::abs(tint) > 1e-6) {
                const double t_norm = temp / 100.0;
                const double g_norm = tint / 100.0;
                r *= (1.0 + t_norm * 0.25);
                b *= (1.0 - t_norm * 0.25);
                g *= (1.0 + g_norm * 0.20);
            }
            if (std::abs(hue_rad) > 1e-6) {
                rotateHue(r, g, b, hue_rad);
            }
            if (std::abs(contrast - 1.0) > 1e-6) {
                r = (r - pivot_luma) * contrast + pivot_luma;
                g = (g - pivot_luma) * contrast + pivot_luma;
                b = (b - pivot_luma) * contrast + pivot_luma;
            }
            if (std::abs(black_offset) > 1e-6) {
                r += black_offset * 0.25;
                g += black_offset * 0.25;
                b += black_offset * 0.25;
            }
            if (std::abs(midtone_detail) > 1e-6) {
                const double m = rec709Luma(r, g, b);
                const double mid_weight = 4.0 * m * (1.0 - m);
                const double boost = 1.0 + (midtone_detail / 100.0) * 0.35 * mid_weight;
                r = pivot_luma + (r - pivot_luma) * boost;
                g = pivot_luma + (g - pivot_luma) * boost;
                b = pivot_luma + (b - pivot_luma) * boost;
            }

            pixel[0] = toByteUnit(r);
            pixel[1] = toByteUnit(g);
            pixel[2] = toByteUnit(b);
        }
    }
}

void applyCameraRawEffect(media::RgbaFrame& frame, const EffectInstance& effect) noexcept {
    const bool clip_decode = parameterValue(effect, "decode_using") >= 0.5;
    const double lift = clip_decode ? parameterValue(effect, "lift") : 0.0;
    const double gain = clip_decode ? parameterValue(effect, "gain") : 0.0;
    const double contrast = clip_decode ? parameterValue(effect, "contrast") : 0.0;
    const bool monochrome = clip_decode && (parameterValue(effect, "monochrome") >= 0.5);
    const bool log_profile = clip_decode && (parameterValue(effect, "log_profile") >= 0.5);

    const double color_temp = parameterValue(effect, "color_temp");
    const double tint = parameterValue(effect, "tint");
    const double exposure = parameterValue(effect, "exposure");
    const double sharpness = parameterValue(effect, "sharpness");
    const double highlights = parameterValue(effect, "highlights");
    const double finetune_r = parameterValue(effect, "finetune_r");
    const double finetune_g = parameterValue(effect, "finetune_g");
    const double finetune_b = parameterValue(effect, "finetune_b");
    const double shadows = parameterValue(effect, "shadows");
    const double color_boost = parameterValue(effect, "color_boost");
    const double saturation = parameterValue(effect, "saturation");
    const double midtone_detail = parameterValue(effect, "midtone_detail");

    // Defaults (2000 K, 160 exposure, 10 sharpness, 100/100/50 finetune) act as neutral identity.
    const double temp_delta = (color_temp - 2000.0) / 6000.0;
    const double exp_gain = exposure > 1.0 ? std::clamp(exposure / 160.0, 0.05, 8.0) : 0.05;
    const double sharp_delta = (sharpness - 10.0) / 100.0;
    const double ft_r = finetune_r / 100.0;
    const double ft_g = finetune_g / 100.0;
    const double ft_b = finetune_b / 50.0;

    const bool is_identity =
        std::abs(lift) < 1e-6 && std::abs(gain) < 1e-6 && std::abs(contrast) < 1e-6 &&
        !monochrome && !log_profile &&
        std::abs(temp_delta) < 1e-6 && std::abs(tint) < 1e-6 &&
        std::abs(exp_gain - 1.0) < 1e-6 && std::abs(sharp_delta) < 1e-6 &&
        std::abs(highlights) < 1e-6 && std::abs(shadows) < 1e-6 &&
        std::abs(ft_r - 1.0) < 1e-6 && std::abs(ft_g - 1.0) < 1e-6 && std::abs(ft_b - 1.0) < 1e-6 &&
        std::abs(color_boost) < 1e-6 && std::abs(saturation) < 1e-6 &&
        std::abs(midtone_detail) < 1e-6;
    if (is_identity) return;

    const double gain_mul = 1.0 + gain / 100.0;
    const double contrast_mul = 1.0 + contrast / 100.0;
    const double sat_mul = 1.0 + saturation / 100.0;
    const double boost_amt = color_boost / 100.0;

    for (int y = 0; y < frame.height; ++y) {
        auto* pixel = frame.rgba_pixels.data() +
            static_cast<std::size_t>(y) * static_cast<std::size_t>(frame.stride);
        for (int x = 0; x < frame.width; ++x, pixel += 4) {
            double r = pixel[0] / 255.0;
            double g = pixel[1] / 255.0;
            double b = pixel[2] / 255.0;

            // Exposure & finetune RGB
            r *= exp_gain * ft_r * (1.0 + temp_delta * 0.35);
            g *= exp_gain * ft_g * (1.0 + (tint / 100.0) * 0.25);
            b *= exp_gain * ft_b * (1.0 - temp_delta * 0.35);

            // Lift / Gain / Contrast
            const double lift_offset = lift / 200.0;
            r = (r + lift_offset) * gain_mul;
            g = (g + lift_offset) * gain_mul;
            b = (b + lift_offset) * gain_mul;
            r = (r - 0.5) * contrast_mul + 0.5;
            g = (g - 0.5) * contrast_mul + 0.5;
            b = (b - 0.5) * contrast_mul + 0.5;

            // Highlights & Shadows recovery
            const double luma = rec709Luma(r, g, b);
            if (std::abs(highlights) > 1e-6) {
                const double hw = smoothstep(0.5, 1.0, luma);
                const double hd = (highlights / 100.0) * 0.35 * hw;
                r += hd;
                g += hd;
                b += hd;
            }
            if (std::abs(shadows) > 1e-6) {
                const double sw = 1.0 - smoothstep(0.0, 0.5, luma);
                const double sd = (shadows / 100.0) * 0.35 * sw;
                r += sd;
                g += sd;
                b += sd;
            }

            // Log profile soft roll-off
            if (log_profile) {
                auto to_log = [](double v) {
                    const double c = std::max(0.0, v);
                    return std::log2(1.0 + c * 15.0) / 4.0;
                };
                r = to_log(r);
                g = to_log(g);
                b = to_log(b);
            }

            // Color Boost (vibrance) & Saturation
            if (std::abs(boost_amt) > 1e-6 || std::abs(sat_mul - 1.0) > 1e-6) {
                const double l = rec709Luma(r, g, b);
                const double max_c = std::max({r, g, b});
                const double min_c = std::min({r, g, b});
                const double chroma = std::clamp(max_c - min_c, 0.0, 1.0);
                const double vib_mul = 1.0 + boost_amt * (1.0 - chroma);
                const double total_sat = std::max(0.0, sat_mul * vib_mul);
                r = l + (r - l) * total_sat;
                g = l + (g - l) * total_sat;
                b = l + (b - l) * total_sat;
            }

            if (monochrome) {
                const double m = rec709Luma(r, g, b);
                r = m;
                g = m;
                b = m;
            }

            pixel[0] = toByteUnit(r);
            pixel[1] = toByteUnit(g);
            pixel[2] = toByteUnit(b);
        }
    }

    // Spatial sharpness & midtone detail via 3x3 unsharp mask on luma
    const double detail_amount = sharp_delta * 1.4 + (midtone_detail / 100.0) * 0.7;
    if (std::abs(detail_amount) > 1e-4 && frame.width >= 3 && frame.height >= 3) {
        try {
            const int w = frame.width;
            const int h = frame.height;
            std::vector<float> luma_buf(static_cast<std::size_t>(w) * h);
            for (int y = 0; y < h; ++y) {
                const auto* pixel = frame.rgba_pixels.data() +
                    static_cast<std::size_t>(y) * static_cast<std::size_t>(frame.stride);
                for (int x = 0; x < w; ++x, pixel += 4) {
                    luma_buf[static_cast<std::size_t>(y) * w + x] =
                        static_cast<float>(rec709Luma(pixel[0], pixel[1], pixel[2]));
                }
            }
            std::vector<float> blurred;
            boxBlur3x3(luma_buf, w, h, blurred);
            for (int y = 0; y < h; ++y) {
                auto* pixel = frame.rgba_pixels.data() +
                    static_cast<std::size_t>(y) * static_cast<std::size_t>(frame.stride);
                for (int x = 0; x < w; ++x, pixel += 4) {
                    const std::size_t idx = static_cast<std::size_t>(y) * w + x;
                    const double diff = static_cast<double>(luma_buf[idx] - blurred[idx]);
                    const double add = diff * detail_amount;
                    pixel[0] = static_cast<std::uint8_t>(std::clamp(std::lround(pixel[0] + add), 0L, 255L));
                    pixel[1] = static_cast<std::uint8_t>(std::clamp(std::lround(pixel[1] + add), 0L, 255L));
                    pixel[2] = static_cast<std::uint8_t>(std::clamp(std::lround(pixel[2] + add), 0L, 255L));
                }
            }
        } catch (...) {
            // Keep tone-adjusted frame if allocation fails under memory pressure.
        }
    }
}

void applyMotionEffectsEffect(media::RgbaFrame& frame, const EffectInstance& effect) noexcept {
    const int temporal_frames = static_cast<int>(std::lround(parameterValue(effect, "temporal_frames")));
    const double temporal_luma = temporal_frames > 0 ? parameterValue(effect, "temporal_luma") : 0.0;
    const double temporal_chroma = temporal_frames > 0 ? parameterValue(effect, "temporal_chroma") : 0.0;
    const double temporal_blend = temporal_frames > 0 ? parameterValue(effect, "temporal_blend") : 0.0;

    const int spatial_mode = static_cast<int>(std::lround(parameterValue(effect, "spatial_mode")));
    const int spatial_radius_idx = static_cast<int>(std::lround(parameterValue(effect, "spatial_radius")));
    const double spatial_luma = parameterValue(effect, "spatial_luma");
    const double spatial_chroma = parameterValue(effect, "spatial_chroma");
    const double spatial_blend = parameterValue(effect, "spatial_blend");

    const int mb_range_idx = static_cast<int>(std::lround(parameterValue(effect, "motion_blur_range")));
    const double motion_blur = parameterValue(effect, "motion_blur");

    // Combine spatial NR with single-frame adaptive fallback for temporal NR when enabled.
    const double eff_luma = std::max(spatial_luma, temporal_luma * (1.0 - temporal_blend) * 0.65);
    const double eff_chroma = std::max(spatial_chroma, temporal_chroma * (1.0 - temporal_blend) * 0.65);
    const double nr_strength = 1.0 - std::clamp(spatial_blend, 0.0, 1.0);

    const bool do_nr = (eff_luma > 0.05 || eff_chroma > 0.05) && nr_strength > 1e-4;
    const bool do_mb = motion_blur > 0.05;
    if (!do_nr && !do_mb) return;

    const int w = frame.width;
    const int h = frame.height;
    if (w < 2 || h < 2) return;

    try {
        if (do_nr) {
            const int base_radius = spatial_radius_idx == 2 ? 3 : (spatial_radius_idx == 1 ? 2 : 1);
            const int radius = spatial_mode >= 1 ? std::min(base_radius + 1, 3) : base_radius;
            const double sigma_l = std::max(1.0, eff_luma * 1.1);
            const double sigma_c = std::max(1.0, eff_chroma * 1.3);
            const double inv_2sl2 = 1.0 / (2.0 * sigma_l * sigma_l);
            const double inv_2sc2 = 1.0 / (2.0 * sigma_c * sigma_c);

            std::vector<float> y_buf(static_cast<std::size_t>(w) * h);
            std::vector<float> cb_buf(static_cast<std::size_t>(w) * h);
            std::vector<float> cr_buf(static_cast<std::size_t>(w) * h);
            for (int y = 0; y < h; ++y) {
                const auto* p = frame.rgba_pixels.data() +
                    static_cast<std::size_t>(y) * static_cast<std::size_t>(frame.stride);
                for (int x = 0; x < w; ++x, p += 4) {
                    const std::size_t idx = static_cast<std::size_t>(y) * w + x;
                    const float r = static_cast<float>(p[0]);
                    const float g = static_cast<float>(p[1]);
                    const float b = static_cast<float>(p[2]);
                    const float luma = 0.2126F * r + 0.7152F * g + 0.0722F * b;
                    y_buf[idx] = luma;
                    cb_buf[idx] = b - luma;
                    cr_buf[idx] = r - luma;
                }
            }

            const bool filter_luma = eff_luma > 0.05;
            const bool filter_chroma = eff_chroma > 0.05;
            for (int y = 0; y < h; ++y) {
                auto* p = frame.rgba_pixels.data() +
                    static_cast<std::size_t>(y) * static_cast<std::size_t>(frame.stride);
                for (int x = 0; x < w; ++x, p += 4) {
                    const std::size_t center_idx = static_cast<std::size_t>(y) * w + x;
                    const double cy = y_buf[center_idx];
                    const double ccb = cb_buf[center_idx];
                    const double ccr = cr_buf[center_idx];

                    double sum_y = 0.0, w_y = 0.0;
                    double sum_cb = 0.0, sum_cr = 0.0, w_c = 0.0;
                    const int y0 = std::max(0, y - radius);
                    const int y1 = std::min(h - 1, y + radius);
                    const int x0 = std::max(0, x - radius);
                    const int x1 = std::min(w - 1, x + radius);

                    for (int ny = y0; ny <= y1; ++ny) {
                        for (int nx = x0; nx <= x1; ++nx) {
                            const std::size_t nidx = static_cast<std::size_t>(ny) * w + nx;
                            const double dy = y_buf[nidx] - cy;
                            if (filter_luma) {
                                const double wl = std::exp(-(dy * dy) * inv_2sl2);
                                sum_y += y_buf[nidx] * wl;
                                w_y += wl;
                            }
                            if (filter_chroma) {
                                const double dcb = cb_buf[nidx] - ccb;
                                const double dcr = cr_buf[nidx] - ccr;
                                const double wc = std::exp(-((dcb * dcb + dcr * dcr) * inv_2sc2));
                                sum_cb += cb_buf[nidx] * wc;
                                sum_cr += cr_buf[nidx] * wc;
                                w_c += wc;
                            }
                        }
                    }

                    const double out_y = filter_luma && w_y > 0.0
                        ? cy + (sum_y / w_y - cy) * nr_strength : cy;
                    const double out_cb = filter_chroma && w_c > 0.0
                        ? ccb + (sum_cb / w_c - ccb) * nr_strength : ccb;
                    const double out_cr = filter_chroma && w_c > 0.0
                        ? ccr + (sum_cr / w_c - ccr) * nr_strength : ccr;

                    const double out_r = out_y + out_cr;
                    const double out_b = out_y + out_cb;
                    const double out_g = (out_y - 0.2126 * out_r - 0.0722 * out_b) / 0.7152;
                    p[0] = static_cast<std::uint8_t>(std::clamp(std::lround(out_r), 0L, 255L));
                    p[1] = static_cast<std::uint8_t>(std::clamp(std::lround(out_g), 0L, 255L));
                    p[2] = static_cast<std::uint8_t>(std::clamp(std::lround(out_b), 0L, 255L));
                }
            }
        }

        if (do_mb) {
            const double range_scale = mb_range_idx == 2 ? 1.5 : (mb_range_idx == 0 ? 0.65 : 1.0);
            const int taps = std::clamp(static_cast<int>(std::lround((motion_blur / 10.0) * range_scale)), 1, 20);
            std::vector<std::uint8_t> copy = frame.rgba_pixels;
            const double inv_count = 1.0 / static_cast<double>(taps * 2 + 1);
            for (int y = 0; y < h; ++y) {
                const auto* src_row = copy.data() +
                    static_cast<std::size_t>(y) * static_cast<std::size_t>(frame.stride);
                auto* dst_row = frame.rgba_pixels.data() +
                    static_cast<std::size_t>(y) * static_cast<std::size_t>(frame.stride);
                for (int x = 0; x < w; ++x) {
                    double sr = 0.0, sg = 0.0, sb = 0.0;
                    for (int k = -taps; k <= taps; ++k) {
                        const int sx = std::clamp(x + k, 0, w - 1);
                        const auto* sp = src_row + static_cast<std::size_t>(sx) * 4;
                        sr += sp[0];
                        sg += sp[1];
                        sb += sp[2];
                    }
                    auto* dp = dst_row + static_cast<std::size_t>(x) * 4;
                    dp[0] = static_cast<std::uint8_t>(std::clamp(std::lround(sr * inv_count), 0L, 255L));
                    dp[1] = static_cast<std::uint8_t>(std::clamp(std::lround(sg * inv_count), 0L, 255L));
                    dp[2] = static_cast<std::uint8_t>(std::clamp(std::lround(sb * inv_count), 0L, 255L));
                }
            }
        }
    } catch (...) {
        // Preserve frame safely if buffer allocation fails.
    }
}

}  // namespace creative_suite::effects::detail
