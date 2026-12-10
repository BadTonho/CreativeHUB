#pragma once

#include <QWidget>

#include <functional>

namespace ui {

// Color Match page of the Color workspace's Motion Effects dock.
//
// Stage 2: clicking Match invokes the attached handler with the chart preset,
// gamma/color-space choices, target color temperature and white level so the
// Color workspace can compute and apply a Primary Grade node. Control object
// names are "colorColorMatch*".
class ColorMatchPage final : public QWidget {
public:
    struct MatchRequest {
        int preset_index = 0;
        int source_gamma_index = 0;
        int target_gamma_index = 0;
        int target_color_space_index = 0;
        int color_temp_kelvin = 6500;
        bool use_white_level = false;
        double white_level = 0.9;
    };

    explicit ColorMatchPage(QWidget* parent = nullptr);

    void setMatchRequestedHandler(std::function<void(const MatchRequest&)> on_match);

    // Restores the preset, gamma/color-space choices, color temperature and
    // white level to their documented defaults.
    void restoreDefaults();

private:
    std::function<void(const MatchRequest&)> on_match_;
};

}  // namespace ui
