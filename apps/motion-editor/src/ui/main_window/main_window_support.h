#pragma once

#include <QString>

#include <filesystem>
#include <string>

namespace motion::ui::detail {

[[nodiscard]] std::filesystem::path pathFromQString(const QString& value);
[[nodiscard]] std::string pathForLog(const std::filesystem::path& path);
[[nodiscard]] QString pathForDisplay(const std::filesystem::path& path);
// Marker that records a linked publication which has not completed yet:
// "<published render>.pending". Its presence is the persisted pending state.
[[nodiscard]] std::filesystem::path linkedPublicationMarkerPath(
    const std::filesystem::path& published_output_path);

} // namespace motion::ui::detail
