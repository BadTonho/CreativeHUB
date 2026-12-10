#pragma once

#include <QImage>
#include <QPointer>
#include <QString>
#include <QWidget>

#include <functional>

class QDialog;
class QLabel;

namespace ui {

// Scopes page of the Color workspace's Keyframes dock: mode dropdown, graticule
// overlay toggle, expandable window and live scope plot fed from ColorWorkspace.
// Control object names are "colorScopes*".
class ScopesPage final : public QWidget {
public:
    explicit ScopesPage(QWidget* parent = nullptr);

    void setScopeImage(const QImage& image);
    void clearScopeImage();
    void setModeChangedHandler(std::function<void(const QString&)> on_mode_changed);
    [[nodiscard]] QString currentModeKey() const;

    // Restores the Parade mode.
    void restoreDefaults();

private:
    void openExpandedWindow();
    void updateExpandedWindow();

    QImage latest_image_;
    QPointer<QDialog> expanded_dialog_;
    QPointer<QLabel> expanded_label_;
    std::function<void(const QString&)> on_mode_changed_;
};

}  // namespace ui
