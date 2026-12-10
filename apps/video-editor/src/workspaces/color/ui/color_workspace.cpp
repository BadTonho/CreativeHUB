#include "workspaces/color/ui/color_workspace.h"

#include "ui/effects/effects_catalog.h"
#include "workspaces/color/ui/blur_page.h"
#include "workspaces/color/ui/camera_raw_page.h"
#include "workspaces/color/ui/color_timeline_view.h"
#include "workspaces/color/ui/color_tool_icons.h"
#include "workspaces/color/ui/chroma_warp_page.h"
#include "workspaces/color/ui/color_match_page.h"
#include "workspaces/color/ui/color_slice_page.h"
#include "workspaces/color/ui/curves_page.h"
#include "workspaces/color/ui/hdr_wheels_page.h"
#include "workspaces/color/ui/info_page.h"
#include "workspaces/color/ui/input_sizing_page.h"
#include "workspaces/color/ui/keyframes_page.h"
#include "workspaces/color/ui/key_page.h"
#include "workspaces/color/ui/motion_effects_page.h"
#include "workspaces/color/ui/primaries_bars_page.h"
#include "workspaces/color/ui/qualifier_page.h"
#include "workspaces/color/ui/rgb_mixer_page.h"
#include "workspaces/color/ui/scopes_page.h"
#include "workspaces/color/ui/smart_mask_page.h"
#include "workspaces/color/ui/tracker_page.h"
#include "workspaces/color/ui/window_page.h"
#include "ui/preview/preview_widget.h"
#include "workspaces/color/evaluation/color_graph_evaluator.h"

#include <QCoreApplication>
#include <QCheckBox>
#include <QComboBox>
#include <QContextMenuEvent>
#include <QAbstractItemModel>
#include <QAbstractItemView>
#include <QDoubleSpinBox>
#include <QEvent>
#include <QFrame>
#include <QFont>
#include <QFormLayout>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QIcon>
#include <QButtonGroup>
#include <QDockWidget>
#include <QLabel>
#include <QMainWindow>
#include <QListWidget>
#include <QMetaObject>
#include <QMenu>
#include <QMouseEvent>
#include <QKeyEvent>
#include <QPainter>
#include <QPainterPath>
#include <QPixmap>
#include <QPointer>
#include <QPushButton>
#include <QProgressDialog>
#include <QInputDialog>
#include <QLineF>
#include <QLineEdit>
#include <QMessageBox>
#include <QScrollArea>
#include <QSignalBlocker>
#include <QSplitter>
#include <QSlider>
#include <QStyledItemDelegate>
#include <QStackedWidget>
#include <QThreadPool>
#include <QTimer>
#include <QTransform>
#include <QVBoxLayout>
#include <QUuid>

#include <algorithm>
#include <array>
#include <map>
#include <memory>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <functional>
#include <numbers>
#include <vector>

namespace ui {
namespace {

QString labelFor(std::string_view id) {
    if (id == "video.primary_grade") return QCoreApplication::translate("ColorWorkspace", "Primary Grade");
    if (id == "video.brightness") return QCoreApplication::translate("ColorWorkspace", "Brightness");
    if (id == "video.contrast") return QCoreApplication::translate("ColorWorkspace", "Contrast");
    if (id == "video.saturation") return QCoreApplication::translate("ColorWorkspace", "Saturation");
    if (id == "video.grayscale") return QCoreApplication::translate("ColorWorkspace", "Grayscale");
    if (id == "video.color_blur") return QCoreApplication::translate("ColorWorkspace", "Color Blur");
    if (id == "video.color_key") return QCoreApplication::translate("ColorWorkspace", "Color Key");
    if (id == "video.input_sizing") return QCoreApplication::translate("ColorWorkspace", "Input Sizing");
    if (id == "video.color_slice") return QCoreApplication::translate("ColorWorkspace", "Color Slice");
    if (id == "video.rgb_mixer") return QCoreApplication::translate("ColorWorkspace", "RGB Mixer");
    if (id == "video.hdr_wheels") return QCoreApplication::translate("ColorWorkspace", "HDR Color Wheels");
    if (id == "video.camera_raw") return QCoreApplication::translate("ColorWorkspace", "Camera Raw");
    if (id == "video.motion_effects") return QCoreApplication::translate("ColorWorkspace", "Motion Effects");
    return QString::fromStdString(std::string(id));
}

QString parameterLabel(std::string_view id) {
    if (id == "contrast") return QCoreApplication::translate("ColorWorkspace", "Contrast");
    if (id == "saturation") return QCoreApplication::translate("ColorWorkspace", "Saturation");
    if (id == "pivot") return QCoreApplication::translate("ColorWorkspace", "Pivot");
    if (id == "temperature") return QCoreApplication::translate("ColorWorkspace", "Temperature");
    if (id == "tint") return QCoreApplication::translate("ColorWorkspace", "Tint");
    return QCoreApplication::translate("ColorWorkspace", "Amount");
}

QImage calculateScope(const QImage& source, const QString& mode) {
    constexpr int width = 480;
    constexpr int height = 256;
    constexpr int left = 38;
    constexpr int right = 8;
    constexpr int top = 20;
    constexpr int bottom = 26;
    constexpr int plot_width = width - left - right;
    constexpr int plot_height = height - top - bottom;
    const bool parade = mode == QLatin1String("parade");
    const bool histogram = mode == QLatin1String("histogram");
    const bool vectorscope = mode == QLatin1String("vectorscope");
    if (histogram) {
        std::array<std::array<std::uint32_t, 256>, 3> bins{};
        const auto sampled = source.scaled(plot_width, plot_height, Qt::IgnoreAspectRatio,
            Qt::FastTransformation).convertToFormat(QImage::Format_RGB32);
        std::uint32_t peak = 0;
        for (int y = 0; y < sampled.height(); ++y) {
            const auto* row = reinterpret_cast<const QRgb*>(sampled.constScanLine(y));
            for (int x = 0; x < sampled.width(); ++x) {
                const std::array<int, 3> values{qRed(row[x]), qGreen(row[x]), qBlue(row[x])};
                for (int channel = 0; channel < 3; ++channel) {
                    peak = std::max(peak, ++bins[channel][values[channel]]);
                }
            }
        }
        QImage plot(width, height, QImage::Format_RGB32);
        plot.fill(QColor(18, 21, 27));
        QPainter painter(&plot);
        painter.setRenderHint(QPainter::Antialiasing);
        painter.setPen(QColor(46, 54, 65));
        for (int tick = 0; tick <= 4; ++tick) {
            const int y = top + plot_height - 1 - tick * (plot_height - 1) / 4;
            painter.drawLine(left, y, width - right - 1, y);
            painter.setPen(QColor(151, 164, 180));
            painter.drawText(2, y + 4, QStringLiteral("%1%").arg(tick * 25));
            painter.setPen(QColor(46, 54, 65));
        }
        for (int tick = 0; tick <= 4; ++tick) {
            const int x = left + tick * (plot_width - 1) / 4;
            painter.drawLine(x, top, x, top + plot_height - 1);
            painter.setPen(QColor(151, 164, 180));
            painter.drawText(x - 14, height - 8, 28, 14, Qt::AlignCenter,
                QStringLiteral("%1").arg(tick * 25));
            painter.setPen(QColor(46, 54, 65));
        }
        const std::array<QColor, 3> colors{
            QColor(255, 88, 88, 220), QColor(92, 236, 125, 220),
            QColor(102, 164, 255, 220)};
        for (int channel = 0; channel < 3; ++channel) {
            if (peak == 0) continue;
            QPainterPath path;
            for (int value = 0; value < 256; ++value) {
                const double x = left + value * (plot_width - 1) / 255.0;
                const double fraction = double(bins[channel][value]) / peak;
                const double y = top + (1.0 - fraction) * (plot_height - 1);
                if (value == 0) path.moveTo(x, y);
                else path.lineTo(x, y);
            }
            painter.setPen(QPen(colors[channel], 1.6));
            painter.drawPath(path);
            painter.setPen(colors[channel]);
            painter.drawText(width - 74 + channel * 22, top - 3, 18, 16,
                Qt::AlignCenter, QString::fromLatin1("RGB").mid(channel, 1));
        }
        painter.setPen(QColor(210, 218, 228));
        painter.drawText(left, height - 5, plot_width, 18, Qt::AlignCenter,
            QCoreApplication::translate("ColorWorkspace", "RGB Histogram"));
        return plot;
    }

    if (vectorscope) {
        constexpr int side = plot_height;
        constexpr int vector_left = left + (plot_width - side) / 2;
        constexpr int vector_top = top;
        constexpr int sample_width = plot_width;
        constexpr int sample_height = plot_height;
        std::vector<std::uint32_t> bins(static_cast<std::size_t>(side * side));
        const auto sampled = source.scaled(sample_width, sample_height,
            Qt::IgnoreAspectRatio, Qt::FastTransformation)
            .convertToFormat(QImage::Format_RGB32);
        std::uint32_t peak = 0;
        for (int y = 0; y < sampled.height(); ++y) {
            const auto* row = reinterpret_cast<const QRgb*>(sampled.constScanLine(y));
            for (int x = 0; x < sampled.width(); ++x) {
                const double red = qRed(row[x]) / 255.0;
                const double green = qGreen(row[x]) / 255.0;
                const double blue = qBlue(row[x]) / 255.0;
                const double luma = .2126 * red + .7152 * green + .0722 * blue;
                const double cb = (blue - luma) / 1.8556;
                const double cr = (red - luma) / 1.5748;
                const int px = std::clamp(static_cast<int>(std::lround(
                    (side - 1) * (.5 + cb))), 0, side - 1);
                const int py = std::clamp(static_cast<int>(std::lround(
                    (side - 1) * (.5 - cr))), 0, side - 1);
                const auto count = ++bins[static_cast<std::size_t>(py * side + px)];
                peak = std::max(peak, count);
            }
        }
        QImage plot(width, height, QImage::Format_RGB32);
        plot.fill(QColor(18, 21, 27));
        if (peak > 0) {
            for (int y = 0; y < side; ++y) {
                auto* row = reinterpret_cast<QRgb*>(plot.scanLine(vector_top + y));
                for (int x = 0; x < side; ++x) {
                    const auto count = bins[static_cast<std::size_t>(y * side + x)];
                    if (count == 0) continue;
                    const int intensity = static_cast<int>(std::lround(
                        220.0 * std::sqrt(double(count) / peak)));
                    row[vector_left + x] = qRgb(24 + intensity / 4,
                        54 + intensity * 3 / 5, 90 + intensity * 3 / 4);
                }
            }
        }
        QPainter painter(&plot);
        painter.setRenderHint(QPainter::Antialiasing);
        const double center = vector_left + (side - 1) / 2.0;
        const double center_y = vector_top + (side - 1) / 2.0;
        painter.setPen(QColor(46, 54, 65));
        painter.drawRect(vector_left, vector_top, side - 1, side - 1);
        painter.drawEllipse(QPointF(center, center_y), side * .25, side * .25);
        painter.drawLine(QPointF(center, vector_top), QPointF(center, vector_top + side - 1));
        painter.drawLine(QPointF(vector_left, center_y), QPointF(vector_left + side - 1, center_y));
        painter.setPen(QColor(151, 164, 180));
        painter.drawText(vector_left, height - 8, side, 14, Qt::AlignCenter,
            QStringLiteral("Cb  −50%        0        +50%"));
        painter.save();
        painter.translate(16, vector_top + side / 2.0);
        painter.rotate(-90);
        painter.drawText(-side / 2, 0, side, 16, Qt::AlignCenter,
            QStringLiteral("Cr  −50%        0        +50%"));
        painter.restore();
        struct Target {
            const char* label;
            QColor color;
            double red;
            double green;
            double blue;
        };
        const std::array<Target, 6> targets{{
            {"R", QColor(255, 70, 70), 1, 0, 0},
            {"Y", QColor(255, 230, 70), 1, 1, 0},
            {"G", QColor(70, 240, 90), 0, 1, 0},
            {"C", QColor(70, 230, 240), 0, 1, 1},
            {"B", QColor(80, 130, 255), 0, 0, 1},
            {"M", QColor(240, 90, 240), 1, 0, 1}}};
        painter.setFont(QFont(painter.font().family(), 8, QFont::DemiBold));
        for (const auto& target : targets) {
            const double luma = .2126 * target.red + .7152 * target.green +
                .0722 * target.blue;
            const double cb = (target.blue - luma) / 1.8556;
            const double cr = (target.red - luma) / 1.5748;
            const QPointF point(vector_left + (side - 1) * (.5 + cb),
                vector_top + (side - 1) * (.5 - cr));
            painter.setPen(target.color);
            painter.setBrush(QColor(18, 21, 27));
            painter.drawEllipse(point, 5, 5);
            painter.drawText(QRectF(point.x() - 5, point.y() - 5, 10, 10),
                Qt::AlignCenter, QString::fromLatin1(target.label));
        }
        painter.setPen(QColor(210, 218, 228));
        painter.drawText(left, height - 5, plot_width, 18, Qt::AlignCenter,
            QCoreApplication::translate("ColorWorkspace", "Vectorscope"));
        return plot;
    }

    std::array<std::vector<std::uint32_t>, 3> bins;
    for (auto& channel : bins)
        channel.resize(static_cast<std::size_t>(plot_width * plot_height));
    const int sample_width = parade ? plot_width / 3 : plot_width;
    const auto sampled = source.scaled(sample_width, plot_height, Qt::IgnoreAspectRatio,
                                       Qt::FastTransformation).convertToFormat(QImage::Format_RGB32);
    for (int y = 0; y < sampled.height(); ++y) {
        const auto* row = reinterpret_cast<const QRgb*>(sampled.constScanLine(y));
        for (int x = 0; x < sampled.width(); ++x) {
            const std::array<int, 3> values{qRed(row[x]), qGreen(row[x]), qBlue(row[x])};
            for (int channel = 0; channel < 3; ++channel) {
                const int channel_x = parade ? channel * sample_width + x : x;
                const int scope_y = plot_height - 1 - values[channel] * (plot_height - 1) / 255;
                ++bins[channel][scope_y * plot_width + channel_x];
            }
        }
    }
    QImage plot(width, height, QImage::Format_RGB32);
    plot.fill(QColor(18, 21, 27));
    QPainter painter(&plot);
    painter.setRenderHint(QPainter::Antialiasing, false);
    painter.setPen(QColor(46, 54, 65));
    for (int tick = 0; tick <= 4; ++tick) {
        const int y = top + plot_height - 1 - tick * (plot_height - 1) / 4;
        painter.drawLine(left, y, width - right - 1, y);
        painter.setPen(QColor(151, 164, 180));
        painter.drawText(2, y + 4, QStringLiteral("%1%").arg(tick * 25));
        painter.setPen(QColor(46, 54, 65));
    }
    if (parade) {
        for (int divider = 1; divider < 3; ++divider) {
            const int x = left + divider * (plot_width / 3);
            painter.drawLine(x, top, x, top + plot_height - 1);
        }
    }
    for (int y = 0; y < plot_height; ++y) {
        auto* row = reinterpret_cast<QRgb*>(plot.scanLine(top + y));
        for (int x = 0; x < plot_width; ++x) {
            const auto index = y * plot_width + x;
            row[left + x] = qRgb(std::min(255, 18 + int(bins[0][index]) * 38),
                std::min(255, 21 + int(bins[1][index]) * 38),
                std::min(255, 27 + int(bins[2][index]) * 38));
        }
    }
    painter.setPen(QColor(210, 218, 228));
    if (parade) {
        const std::array<QString, 3> labels{QStringLiteral("R"), QStringLiteral("G"), QStringLiteral("B")};
        for (int channel = 0; channel < 3; ++channel)
            painter.drawText(left + channel * (plot_width / 3), height - 5,
                plot_width / 3, 18, Qt::AlignCenter, labels[channel]);
    } else {
        painter.drawText(left, height - 5, plot_width, 18, Qt::AlignCenter,
            QCoreApplication::translate("ColorWorkspace", "RGB waveform"));
    }
    return plot;
}

class RgbWheelDisk final : public QWidget {
public:
    explicit RgbWheelDisk(QWidget* parent = nullptr) : QWidget(parent) {
        setMinimumSize(96, 96);
        setFixedSize(108, 108);
        setFocusPolicy(Qt::StrongFocus);
    }
    void configure(double minimum, double maximum) { minimum_ = minimum; maximum_ = maximum; update(); }
    void setValues(std::array<double, 3> values) { values_ = values; update(); }
    void setHandlers(std::function<void()> started, std::function<void()> finished,
        std::function<void(std::array<double, 3>)> changed) {
        started_ = std::move(started); finished_ = std::move(finished); changed_ = std::move(changed);
    }

protected:
    void paintEvent(QPaintEvent*) override {
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);
        const double diameter = std::min(width(), height()) - 8.0;
        const QRectF bounds((width() - diameter) / 2, (height() - diameter) / 2,
            diameter, diameter);
        static const QImage wheel = [] {
            QImage image(160, 160, QImage::Format_ARGB32_Premultiplied);
            for (int y = 0; y < image.height(); ++y) {
                auto* row = reinterpret_cast<QRgb*>(image.scanLine(y));
                for (int x = 0; x < image.width(); ++x) {
                    const double dx = (x + .5 - image.width() / 2.0) / (image.width() / 2.0);
                    const double dy = (y + .5 - image.height() / 2.0) / (image.height() / 2.0);
                    const double radius = std::sqrt(dx * dx + dy * dy);
                    if (radius > 1.0) { row[x] = qRgba(0, 0, 0, 0); continue; }
                    const double hue = std::atan2(dy, dx) / (2.0 * std::numbers::pi) + 1.0;
                    const QColor color = QColor::fromHsvF(std::fmod(hue, 1.0), radius, 1.0);
                    row[x] = color.rgba();
                }
            }
            return image;
        }();
        painter.drawImage(bounds, wheel);
        painter.setPen(QPen(QColor(191, 204, 219), 1.4));
        painter.setBrush(Qt::NoBrush);
        painter.drawEllipse(bounds);
        const double mean = (values_[0] + values_[1] + values_[2]) / 3.0;
        const double amplitude = std::max(.001, (maximum_ - minimum_) / 2.0);
        const double dx = values_[0] - mean;
        const double dy = (values_[1] - values_[2]) / std::sqrt(3.0);
        const double nx = std::clamp(dx / amplitude, -1.0, 1.0);
        const double ny = std::clamp(dy / amplitude, -1.0, 1.0);
        const double length = std::hypot(nx, ny);
        const double scale = length > 1.0 ? 1.0 / length : 1.0;
        const QPointF marker(bounds.center().x() + nx * scale * diameter * .46,
            bounds.center().y() - ny * scale * diameter * .46);
        painter.setPen(QPen(QColor(12, 16, 22), 3));
        painter.setBrush(QColor(242, 246, 250));
        painter.drawEllipse(marker, 5, 5);
    }
    void mousePressEvent(QMouseEvent* event) override {
        if (event->button() != Qt::LeftButton) return;
        dragging_ = true;
        if (started_) started_();
        updateFromPoint(event->position());
    }
    void mouseMoveEvent(QMouseEvent* event) override {
        if (dragging_) updateFromPoint(event->position());
    }
    void mouseReleaseEvent(QMouseEvent* event) override {
        if (!dragging_ || event->button() != Qt::LeftButton) return;
        updateFromPoint(event->position());
        dragging_ = false;
        if (finished_) finished_();
    }

private:
    void updateFromPoint(QPointF point) {
        const double diameter = std::min(width(), height()) - 8.0;
        const double radius = diameter * .46;
        double x = (point.x() - width() / 2.0) / radius;
        double y = (height() / 2.0 - point.y()) / radius;
        const double magnitude = std::hypot(x, y);
        if (magnitude > 1.0) { x /= magnitude; y /= magnitude; }
        const double angle = std::atan2(y, x);
        const double mean = (values_[0] + values_[1] + values_[2]) / 3.0;
        const double amplitude = (maximum_ - minimum_) / 2.0 * std::hypot(x, y);
        constexpr double two_pi_over_three = 2.0 * std::numbers::pi / 3.0;
        std::array<double, 3> values{
            mean + amplitude * std::cos(angle),
            mean + amplitude * std::cos(angle - two_pi_over_three),
            mean + amplitude * std::cos(angle + two_pi_over_three)};
        for (auto& value : values) value = std::clamp(value, minimum_, maximum_);
        if (values != values_ && changed_) changed_(values);
    }
    std::array<double, 3> values_{};
    double minimum_ = -100.0;
    double maximum_ = 100.0;
    bool dragging_ = false;
    std::function<void()> started_;
    std::function<void()> finished_;
    std::function<void(std::array<double, 3>)> changed_;
};

class PrimaryGradeWheel final : public QWidget {
public:
    PrimaryGradeWheel(QString key, double minimum, double maximum, double neutral,
        QWidget* parent = nullptr) : QWidget(parent), minimum_(minimum), maximum_(maximum) {
        setObjectName(QStringLiteral("colorWheel_%1").arg(key));
        auto* layout = new QHBoxLayout(this);
        layout->setContentsMargins(0, 0, 0, 0);
        layout->setSpacing(5);
        disk_ = new RgbWheelDisk(this);
        disk_->setObjectName(QStringLiteral("colorWheel_%1_disk").arg(key));
        disk_->configure(minimum, maximum);
        layout->addWidget(disk_);
        master_ = new QSlider(Qt::Vertical, this);
        master_->setObjectName(QStringLiteral("colorWheel_%1_master").arg(key));
        master_->setRange(0, 1000);
        master_->setFixedHeight(100);
        master_->setAccessibleName(QCoreApplication::translate("ColorWorkspace", "Master value"));
        layout->addWidget(master_);
        auto* channels = new QGridLayout;
        channels->setContentsMargins(0, 0, 0, 0);
        channels->setHorizontalSpacing(4);
        channels->setVerticalSpacing(3);
        const std::array<QString, 3> channel_names{QStringLiteral("R"), QStringLiteral("G"), QStringLiteral("B")};
        for (int channel = 0; channel < 3; ++channel) {
            channels->addWidget(new QLabel(channel_names[channel], this), channel, 0);
            fields_[channel] = new QDoubleSpinBox(this);
            fields_[channel]->setObjectName(QStringLiteral("colorWheel_%1_%2_value").arg(key, channel_names[channel].toLower()));
            fields_[channel]->setRange(minimum_, maximum_);
            fields_[channel]->setDecimals(0);
            fields_[channel]->setFixedWidth(76);
            fields_[channel]->setValue(neutral);
            channels->addWidget(fields_[channel], channel, 1);
            connect(fields_[channel], &QDoubleSpinBox::editingFinished, this,
                [this] { editValuesFromFields(); });
        }
        layout->addLayout(channels, 1);
        setMinimumHeight(112);
        setMaximumHeight(120);
        disk_->setHandlers([this] { if (started_) started_(); },
            [this] { if (finished_) finished_(); },
            [this](std::array<double, 3> values) { setValues(values); if (changed_) changed_(rgb_values_); });
        connect(master_, &QSlider::sliderPressed, this, [this] { if (started_) started_(); });
        connect(master_, &QSlider::sliderReleased, this, [this] { if (finished_) finished_(); });
        connect(master_, &QSlider::valueChanged, this, [this](int value) {
            const double target = minimum_ + (maximum_ - minimum_) * value / 1000.0;
            const double mean = (rgb_values_[0] + rgb_values_[1] + rgb_values_[2]) / 3.0;
            const double delta = target - mean;
            auto updated = rgb_values_;
            for (auto& channel : updated) channel = std::clamp(channel + delta, minimum_, maximum_);
            setValues(updated);
            if (changed_) changed_(rgb_values_);
        });
        setValues({neutral, neutral, neutral});
    }
    void setHandlers(std::function<void()> started, std::function<void()> finished,
        std::function<void(std::array<double, 3>)> changed) {
        started_ = std::move(started); finished_ = std::move(finished); changed_ = std::move(changed);
    }
    void setValues(std::array<double, 3> values) {
        rgb_values_ = values;
        for (int channel = 0; channel < 3; ++channel) {
            const QSignalBlocker blocker(fields_[channel]);
            fields_[channel]->setValue(values[channel]);
        }
        const double mean = (values[0] + values[1] + values[2]) / 3.0;
        const QSignalBlocker blocker(master_);
        master_->setValue(static_cast<int>(std::lround((mean - minimum_) * 1000.0 /
            (maximum_ - minimum_))));
        disk_->setValues(rgb_values_);
    }

private:
    void editValuesFromFields() {
        std::array<double, 3> updated{};
        for (int channel = 0; channel < 3; ++channel) updated[channel] = fields_[channel]->value();
        if (updated == rgb_values_) return;
        if (started_) started_();
        setValues(updated);
        if (changed_) changed_(rgb_values_);
        if (finished_) finished_();
    }
    double minimum_ = 0.0;
    double maximum_ = 100.0;
    std::array<QDoubleSpinBox*, 3> fields_{};
    std::array<double, 3> rgb_values_{};
    RgbWheelDisk* disk_ = nullptr;
    QSlider* master_ = nullptr;
    std::function<void()> started_;
    std::function<void()> finished_;
    std::function<void(std::array<double, 3>)> changed_;
};

class PrimaryGradeBars final : public QWidget {
public:
    PrimaryGradeBars(QString key, double minimum, double maximum, double neutral,
        QWidget* parent = nullptr)
        : QWidget(parent), minimum_(minimum), maximum_(maximum) {
        setObjectName(QStringLiteral("colorBars_%1").arg(key));
        auto* layout = new QGridLayout(this);
        layout->setContentsMargins(0, 0, 0, 0);
        layout->setHorizontalSpacing(5);
        layout->setVerticalSpacing(2);
        const std::array<QString, 3> channel_names{
            QStringLiteral("R"), QStringLiteral("G"), QStringLiteral("B")};
        for (int channel = 0; channel < 3; ++channel) {
            auto* label = new QLabel(channel_names[channel], this);
            label->setAlignment(Qt::AlignCenter);
            layout->addWidget(label, channel, 0);
            sliders_[channel] = new QSlider(Qt::Horizontal, this);
            sliders_[channel]->setObjectName(QStringLiteral("colorBars_%1_%2_slider")
                .arg(key, channel_names[channel].toLower()));
            sliders_[channel]->setRange(0, 1000);
            sliders_[channel]->setToolTip(channel_names[channel]);
            layout->addWidget(sliders_[channel], channel, 1);
            auto* field = new QDoubleSpinBox(this);
            fields_[channel] = field;
            field->setObjectName(QStringLiteral("colorBars_%1_%2_value")
                .arg(key, channel_names[channel].toLower()));
            field->setRange(minimum_, maximum_);
            field->setDecimals(0);
            field->setFixedWidth(68);
            field->setValue(neutral);
            field->setToolTip(channel_names[channel]);
            layout->addWidget(field, channel, 2);
            connect(field, &QDoubleSpinBox::editingFinished, this,
                [this, channel] { editValueFromField(channel); });
            connect(sliders_[channel], &QSlider::sliderPressed, this,
                [this] { if (started_) started_(); });
            connect(sliders_[channel], &QSlider::sliderReleased, this,
                [this] { if (finished_) finished_(); });
            connect(sliders_[channel], &QSlider::valueChanged, this,
                [this, channel](int value) { editChannel(channel, value); });
        }
        setMinimumHeight(72);
        setValues({neutral, neutral, neutral});
    }

    void setHandlers(std::function<void()> started, std::function<void()> finished,
        std::function<void(std::array<double, 3>)> changed) {
        started_ = std::move(started);
        finished_ = std::move(finished);
        changed_ = std::move(changed);
    }

    void setValues(std::array<double, 3> values) {
        rgb_values_ = values;
        for (int channel = 0; channel < 3; ++channel) {
            const QSignalBlocker blocker(fields_[channel]);
            fields_[channel]->setValue(values[channel]);
            const QSignalBlocker slider_blocker(sliders_[channel]);
            sliders_[channel]->setValue(static_cast<int>(std::lround(
                (values[channel] - minimum_) * 1000.0 / (maximum_ - minimum_))));
        }
    }

private:
    void editChannel(int channel, int slider_value) {
        auto updated = rgb_values_;
        updated[channel] = minimum_ + (maximum_ - minimum_) * slider_value / 1000.0;
        if (updated == rgb_values_) return;
        setValues(updated);
        if (changed_) changed_(rgb_values_);
    }

    void editValueFromField(int channel) {
        auto updated = rgb_values_;
        updated[channel] = fields_[channel]->value();
        if (updated == rgb_values_) return;
        if (started_) started_();
        setValues(updated);
        if (changed_) changed_(rgb_values_);
        if (finished_) finished_();
    }

    double minimum_ = 0.0;
    double maximum_ = 100.0;
    std::array<QSlider*, 3> sliders_{};
    std::array<QDoubleSpinBox*, 3> fields_{};
    std::array<double, 3> rgb_values_{};
    std::function<void()> started_;
    std::function<void()> finished_;
    std::function<void(std::array<double, 3>)> changed_;
};

const creative_suite::effects::CurvesPointList& curvePointsFor(
    const creative_suite::effects::VideoCurvesParameters& parameters,
    color::CurveKind kind) {
    using creative_suite::effects::CurvesPointList;
    switch (kind) {
    case color::CurveKind::Master: return parameters.rgb.points;
    case color::CurveKind::Red: return parameters.rgb.channels[0];
    case color::CurveKind::Green: return parameters.rgb.channels[1];
    case color::CurveKind::Blue: return parameters.rgb.channels[2];
    case color::CurveKind::HueVsHue: return parameters.targeted[0];
    case color::CurveKind::HueVsSaturation: return parameters.targeted[1];
    case color::CurveKind::HueVsLuminance: return parameters.targeted[2];
    case color::CurveKind::LuminanceVsSaturation: return parameters.targeted[3];
    case color::CurveKind::SaturationVsSaturation: return parameters.targeted[4];
    }
    return parameters.rgb.points;
}

class CurveEditor final : public QWidget {
public:
    explicit CurveEditor(QWidget* parent = nullptr) : QWidget(parent) {
        setObjectName(QStringLiteral("colorCurveEditor"));
        setMinimumSize(250, 190);
        setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
        setFixedHeight(210);
        setMouseTracking(true);
        setToolTip(QCoreApplication::translate("ColorWorkspace",
            "Click the curve to add a point; drag points to edit; right-click a point to remove it."));
    }

    void setPoints(color::CurveKind kind,
        creative_suite::effects::CurvesPointList points) {
        kind_ = kind;
        points_ = std::move(points);
        update();
    }

    void setHandlers(std::function<void()> started, std::function<void()> finished,
        std::function<void(creative_suite::effects::CurvesPointList)> changed) {
        started_ = std::move(started);
        finished_ = std::move(finished);
        changed_ = std::move(changed);
    }

protected:
    void paintEvent(QPaintEvent*) override {
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);
        painter.fillRect(rect(), QColor(20, 25, 32));
        const auto plot = plotRect();
        painter.setPen(QPen(QColor(54, 64, 76), 1.0));
        for (int tick = 0; tick <= 4; ++tick) {
            const double ratio = tick / 4.0;
            painter.drawLine(QPointF(plot.left() + ratio * plot.width(), plot.top()),
                QPointF(plot.left() + ratio * plot.width(), plot.bottom()));
            painter.drawLine(QPointF(plot.left(), plot.bottom() - ratio * plot.height()),
                QPointF(plot.right(), plot.bottom() - ratio * plot.height()));
        }
        if (isTargeted()) {
            painter.setPen(QPen(QColor(80, 91, 105), 1.0, Qt::DashLine));
            painter.drawLine(QPointF(plot.left(), plot.center().y()),
                QPointF(plot.right(), plot.center().y()));
        } else {
            painter.setPen(QPen(QColor(80, 91, 105), 1.0, Qt::DashLine));
            painter.drawLine(plot.bottomLeft(), plot.topRight());
        }
        QPainterPath curve;
        const auto lut = creative_suite::effects::curvesLut(points_);
        for (int x = 0; x < 256; ++x) {
            const auto point = QPointF(plot.left() + x * plot.width() / 255.0,
                plot.bottom() - lut[x] * plot.height() / 255.0);
            if (x == 0) curve.moveTo(point);
            else curve.lineTo(point);
        }
        QColor color(236, 241, 247);
        if (kind_ == color::CurveKind::Red) color = QColor(255, 94, 94);
        else if (kind_ == color::CurveKind::Green) color = QColor(100, 230, 130);
        else if (kind_ == color::CurveKind::Blue) color = QColor(107, 164, 255);
        painter.setPen(QPen(color, 2.0));
        painter.drawPath(curve);
        for (std::size_t i = 0; i < points_.size(); ++i) {
            painter.setPen(QPen(QColor(15, 19, 25), 1.5));
            painter.setBrush(i == active_point_ ? QColor(255, 184, 79) : color);
            painter.drawEllipse(toWidget(points_[i]), 4.5, 4.5);
        }
        painter.setPen(QColor(146, 159, 175));
        painter.drawText(QRectF(0, height() - 18, width(), 16), Qt::AlignCenter,
            QStringLiteral("Input 0–255     Output 0–255"));
    }

    void mousePressEvent(QMouseEvent* event) override {
        if (event->button() == Qt::RightButton) {
            const auto point = closestPoint(event->position());
            if (point > 0 && point + 1 < static_cast<int>(points_.size())) {
                if (started_) started_();
                points_.erase(points_.begin() + point);
                if (changed_) changed_(points_);
                update();
                if (finished_) finished_();
                event->accept();
                return;
            }
        }
        if (event->button() != Qt::LeftButton) return;
        active_point_ = closestPoint(event->position());
        if (active_point_ < 0) {
            if (points_.size() >= 16) return;
            const auto curve_point = fromWidget(event->position());
            const auto insertion = std::lower_bound(points_.begin(), points_.end(), curve_point.input,
                [](const auto& point, int input) { return point.input < input; });
            if (insertion != points_.end() && insertion->input == curve_point.input) return;
            active_point_ = static_cast<int>(insertion - points_.begin());
            points_.insert(insertion, curve_point);
            if (started_) started_();
            drag_started_ = true;
            if (changed_) changed_(points_);
            update();
            event->accept();
            return;
        }
        if (started_) started_();
        drag_started_ = true;
        movePoint(event->position());
        event->accept();
    }

    void mouseMoveEvent(QMouseEvent* event) override {
        if (drag_started_ && active_point_ >= 0) movePoint(event->position());
    }

    void mouseReleaseEvent(QMouseEvent* event) override {
        if (!drag_started_ || event->button() != Qt::LeftButton) return;
        movePoint(event->position());
        drag_started_ = false;
        active_point_ = -1;
        update();
        if (finished_) finished_();
        event->accept();
    }

private:
    [[nodiscard]] bool isTargeted() const noexcept {
        return kind_ >= color::CurveKind::HueVsHue;
    }
    [[nodiscard]] QRectF plotRect() const noexcept {
        return QRectF(14.0, 10.0, std::max(1, width() - 28), std::max(1, height() - 36));
    }
    [[nodiscard]] QPointF toWidget(const creative_suite::effects::CurvesPoint& point) const {
        const auto plot = plotRect();
        return {plot.left() + point.input * plot.width() / 255.0,
            plot.bottom() - point.output * plot.height() / 255.0};
    }
    [[nodiscard]] creative_suite::effects::CurvesPoint fromWidget(QPointF point) const {
        const auto plot = plotRect();
        const int x = std::clamp(static_cast<int>(std::lround(
            (point.x() - plot.left()) * 255.0 / plot.width())), 0, 255);
        const int y = std::clamp(static_cast<int>(std::lround(
            (plot.bottom() - point.y()) * 255.0 / plot.height())), 0, 255);
        return {x, y};
    }
    [[nodiscard]] int closestPoint(QPointF position) const {
        int closest = -1;
        double distance = 11.0;
        for (std::size_t i = 0; i < points_.size(); ++i) {
            const auto d = QLineF(position, toWidget(points_[i])).length();
            if (d <= distance) { closest = static_cast<int>(i); distance = d; }
        }
        return closest;
    }
    void movePoint(QPointF position) {
        if (active_point_ < 0 || active_point_ >= static_cast<int>(points_.size())) return;
        auto next = fromWidget(position);
        if (active_point_ == 0) next.input = 0;
        else if (active_point_ + 1 == static_cast<int>(points_.size())) next.input = 255;
        else next.input = std::clamp(next.input, points_[active_point_ - 1].input + 1,
                                     points_[active_point_ + 1].input - 1);
        if (points_[active_point_] == next) return;
        points_[active_point_] = next;
        std::sort(points_.begin(), points_.end(), [](const auto& left, const auto& right) {
            return left.input < right.input;
        });
        active_point_ = static_cast<int>(std::find(points_.begin(), points_.end(), next) - points_.begin());
        if (changed_) changed_(points_);
        update();
    }
    color::CurveKind kind_ = color::CurveKind::Master;
    creative_suite::effects::CurvesPointList points_{{0, 0}, {255, 255}};
    int active_point_ = -1;
    bool drag_started_ = false;
    std::function<void()> started_;
    std::function<void()> finished_;
    std::function<void(creative_suite::effects::CurvesPointList)> changed_;
};

class PowerWindowOverlay final : public QWidget {
public:
    using Changed = std::function<void(color::Graph, color::NodeId)>;
    explicit PowerWindowOverlay(QWidget* parent) : QWidget(parent) {
        setObjectName("colorPowerWindowOverlay");
        setAttribute(Qt::WA_TranslucentBackground);
        setMouseTracking(true);
        if (parent) parent->installEventFilter(this);
        setGeometry(parent ? parent->rect() : QRect{});
        hide();
    }
    void setHandlers(std::function<void()> started, std::function<void()> finished,
        Changed changed, std::function<void(std::optional<color::PowerWindowId>)> selected,
        std::function<void(color::PowerWindowId, int)> track) {
        started_ = std::move(started); finished_ = std::move(finished);
        changed_ = std::move(changed); selected_ = std::move(selected);
        track_ = std::move(track);
    }
    void setState(rendering::PreviewFramePayload payload, color::Graph graph,
        std::optional<color::NodeId> node, qint64 frame, bool enabled) {
        payload_ = std::move(payload); graph_ = std::move(graph);
        node_id_ = node; frame_ = std::max<qint64>(0, frame);
        const auto* selected = node_id_ ? color::findNode(graph_, *node_id_) : nullptr;
        enabled_ = enabled && payload_.valid() && selected &&
            (selected->type == color::NodeType::Effect || selected->type == color::NodeType::Curves);
        setAttribute(Qt::WA_TransparentForMouseEvents, !enabled_);
        if (enabled_) { show(); raise(); } else hide();
        update();
    }
    void setSelected(std::optional<color::PowerWindowId> id) {
        selected_window_ = id; update();
    }
protected:
    bool eventFilter(QObject* watched, QEvent* event) override {
        if (watched == parentWidget() && event->type() == QEvent::Resize) {
            setGeometry(parentWidget()->rect()); update();
        }
        return QWidget::eventFilter(watched, event);
    }
    void paintEvent(QPaintEvent*) override {
        if (!enabled_) return;
        QPainter p(this); p.setRenderHint(QPainter::Antialiasing);
        const auto* node = node_id_ ? color::findNode(graph_, *node_id_) : nullptr;
        if (!node) return;
        for (const auto& window : node->power_windows) {
            const auto geometry = creative_suite::composition::evaluateShapeMask(
                window.parameters, window.keyframes, frame_);
            const bool selected = selected_window_ == window.id;
            p.setPen(QPen(selected ? QColor(255, 174, 72, 245) : QColor(82, 196, 230, 210),
                selected ? 2.0 : 1.5, Qt::DashLine));
            p.setBrush(QColor(255, 174, 72, selected ? 20 : 8));
            p.drawPath(windowPath(window.kind, geometry));
            if (selected) {
                p.setPen(QPen(QColor(28, 32, 40), 1)); p.setBrush(QColor(255, 192, 92));
                for (const auto& handle : handles(geometry)) p.drawEllipse(handle, 4.5, 4.5);
                const auto rotation = rotationHandle(geometry);
                p.drawEllipse(rotation, 4.5, 4.5);
                const auto top = mapLocal(geometry, {0, -geometry.height * imageRect().height() / 2.0});
                p.setPen(QPen(QColor(255, 192, 92), 1)); p.drawLine(top, rotation);
            }
        }
        if (drawing_) {
            p.setPen(QPen(QColor(255, 215, 130), 2, Qt::DashLine));
            p.setBrush(QColor(255, 192, 92, 20));
            p.drawPath(windowPath(draw_kind_, geometryFromDrag(draw_start_, draw_current_)));
        }
    }
    void contextMenuEvent(QContextMenuEvent* event) override {
        if (!enabled_ || !node_id_) return;
        auto* node = color::findNode(graph_, *node_id_); if (!node) return;
        const auto hit = hitWindow(event->pos());
        if (hit) {
            selected_window_ = hit; if (selected_) selected_(hit); update();
            auto* menu = new QMenu(this);
            connect(menu, &QMenu::aboutToHide, menu, &QObject::deleteLater);
            auto* forward = menu->addAction(QCoreApplication::translate(
                "ColorWorkspace", "Track Forward"));
            auto* backward = menu->addAction(QCoreApplication::translate(
                "ColorWorkspace", "Track Backward"));
            auto* clear = menu->addAction(QCoreApplication::translate(
                "ColorWorkspace", "Clear Track"));
            menu->addSeparator(); auto* remove = menu->addAction(QCoreApplication::translate(
                "ColorWorkspace", "Remove Window"));
            const auto* window = findWindow(*node, *hit);
            clear->setEnabled(window && std::any_of(window->keyframes.begin(),
                window->keyframes.end(), [](const auto& keys) { return !keys.empty(); }));
            connect(forward, &QAction::triggered, this, [this, id = *hit] {
                if (track_) track_(id, 1);
            });
            connect(backward, &QAction::triggered, this, [this, id = *hit] {
                if (track_) track_(id, -1);
            });
            connect(clear, &QAction::triggered, this, [this, id = *hit] {
                mutateWindow(id, true);
            });
            connect(remove, &QAction::triggered, this, [this, id = *hit] {
                mutateWindow(id, false);
            });
            menu->popup(event->globalPos());
            event->accept(); return;
        }
        auto* menu = new QMenu(this);
        connect(menu, &QMenu::aboutToHide, menu, &QObject::deleteLater);
        auto* rectangle = menu->addAction(QCoreApplication::translate(
            "ColorWorkspace", "Add Rectangle Power Window"));
        auto* ellipse = menu->addAction(QCoreApplication::translate(
            "ColorWorkspace", "Add Ellipse Power Window"));
        const auto draw_position = toImage(event->pos());
        const auto armDrawing = [this, menu, draw_position](
                                   creative_suite::composition::ShapeMaskKind kind) {
            draw_kind_ = kind;
            draw_start_ = draw_current_ = draw_position;
            draw_armed_ = true;
            setCursor(Qt::CrossCursor);
            setFocus();
            update();
            menu->close();
        };
        connect(rectangle, &QAction::triggered, this, [armDrawing] {
            armDrawing(creative_suite::composition::ShapeMaskKind::Rectangle);
        });
        connect(ellipse, &QAction::triggered, this, [armDrawing] {
            armDrawing(creative_suite::composition::ShapeMaskKind::Ellipse);
        });
        menu->popup(event->globalPos());
        event->accept();
    }
    void mousePressEvent(QMouseEvent* event) override {
        if (!enabled_ || !node_id_ || event->button() != Qt::LeftButton ||
            !imageRect().contains(event->position())) return;
        const auto point = toImage(event->position());
        if (draw_armed_) {
            draw_armed_ = false; drawing_ = true;
            draw_start_ = draw_current_ = point; update(); event->accept(); return;
        }
        const auto hit = hitWindow(event->position());
        if (!hit) {
            selected_window_.reset(); if (selected_) selected_(std::nullopt); update(); return;
        }
        selected_window_ = hit; if (selected_) selected_(hit);
        const auto* window = currentWindow(*hit); if (!window) return;
        drag_geometry_ = creative_suite::composition::evaluateShapeMask(
            window->parameters, window->keyframes, frame_);
        drag_start_ = point; active_handle_ = handleAt(drag_geometry_, event->position());
        drag_changed_ = false; event->accept();
    }
    void mouseMoveEvent(QMouseEvent* event) override {
        if (drawing_) { draw_current_ = toImage(event->position()); update(); event->accept(); return; }
        if (active_handle_ == Handle::None || !selected_window_ || !node_id_) return;
        auto geometry = drag_geometry_;
        const auto point = toImage(event->position());
        const double dx = point.x() - drag_start_.x(), dy = point.y() - drag_start_.y();
        if (active_handle_ == Handle::Move) {
            geometry.center_x = std::clamp(drag_geometry_.center_x + dx, -2.0, 3.0);
            geometry.center_y = std::clamp(drag_geometry_.center_y + dy, -2.0, 3.0);
        } else if (active_handle_ == Handle::Rotate) {
            const auto center = mapLocal(drag_geometry_, {});
            const auto before = std::atan2(drag_start_.y() - center.y(), drag_start_.x() - center.x());
            const auto after = std::atan2(point.y() - center.y(), point.x() - center.x());
            geometry.rotation = std::clamp(drag_geometry_.rotation +
                (after - before) * 180.0 / std::numbers::pi, -3600.0, 3600.0);
        } else {
            const int sx = (resize_handle_ == 0 || resize_handle_ == 3) ? -1 : 1;
            const int sy = resize_handle_ < 2 ? -1 : 1;
            geometry.width = std::clamp(drag_geometry_.width + sx * 2.0 * dx, 0.01, 4.0);
            geometry.height = std::clamp(drag_geometry_.height + sy * 2.0 * dy, 0.01, 4.0);
        }
        if (geometry == drag_geometry_) return;
        if (!drag_changed_) { drag_changed_ = true; if (started_) started_(); }
        auto next = graph_;
        if (color::setPowerWindowGeometry(next, *node_id_, *selected_window_, frame_, geometry)) {
            graph_ = next; if (changed_) changed_(std::move(next), *node_id_); update();
        }
        event->accept();
    }
    void mouseReleaseEvent(QMouseEvent* event) override {
        if (event->button() != Qt::LeftButton) return;
        if (drawing_) {
            draw_current_ = toImage(event->position()); drawing_ = false;
            createWindow(draw_start_, draw_current_); setCursor(Qt::ArrowCursor); update();
            event->accept(); return;
        }
        if (active_handle_ != Handle::None) {
            active_handle_ = Handle::None;
            if (drag_changed_ && finished_) finished_();
            drag_changed_ = false; event->accept();
        }
    }
    void keyPressEvent(QKeyEvent* event) override {
        if (event->key() == Qt::Key_Escape && draw_armed_) {
            draw_armed_ = false; setCursor(Qt::ArrowCursor); update(); event->accept(); return;
        }
        QWidget::keyPressEvent(event);
    }
private:
    enum class Handle { None, Move, Resize, Rotate };
    [[nodiscard]] QRectF imageRect() const {
        if (payload_.width() <= 0 || payload_.height() <= 0) return {};
        QSize fitted(payload_.width(), payload_.height()); fitted.scale(size(), Qt::KeepAspectRatio);
        return {(width() - fitted.width()) / 2.0, (height() - fitted.height()) / 2.0,
            double(fitted.width()), double(fitted.height())};
    }
    [[nodiscard]] QPointF toImage(QPointF point) const {
        const auto r = imageRect(); if (r.width() <= 0 || r.height() <= 0) return {};
        return {(point.x() - r.left()) / r.width(), (point.y() - r.top()) / r.height()};
    }
    [[nodiscard]] QPointF mapLocal(
        const creative_suite::composition::ShapeMaskParameters& g, QPointF local) const {
        const auto r = imageRect(); const QPointF center(r.left() + g.center_x * r.width(),
            r.top() + g.center_y * r.height());
        QTransform transform; transform.translate(center.x(), center.y()); transform.rotate(g.rotation);
        return transform.map(local);
    }
    [[nodiscard]] QPainterPath windowPath(creative_suite::composition::ShapeMaskKind kind,
        const creative_suite::composition::ShapeMaskParameters& g) const {
        const auto r = imageRect(); QPainterPath path;
        const QRectF shape(-g.width * r.width() / 2.0, -g.height * r.height() / 2.0,
            g.width * r.width(), g.height * r.height());
        if (kind == creative_suite::composition::ShapeMaskKind::Ellipse) path.addEllipse(shape);
        else path.addRect(shape);
        const auto center = mapLocal(g, {}); QTransform transform;
        transform.translate(center.x(), center.y()); transform.rotate(g.rotation);
        return transform.map(path);
    }
    [[nodiscard]] std::array<QPointF, 4> handles(
        const creative_suite::composition::ShapeMaskParameters& g) const {
        const auto r = imageRect(); const double x = g.width * r.width() / 2.0;
        const double y = g.height * r.height() / 2.0;
        return {mapLocal(g, {-x, -y}), mapLocal(g, {x, -y}),
            mapLocal(g, {x, y}), mapLocal(g, {-x, y})};
    }
    [[nodiscard]] QPointF rotationHandle(
        const creative_suite::composition::ShapeMaskParameters& g) const {
        const auto r = imageRect(); return mapLocal(g, {0, -g.height * r.height() / 2.0 - 22.0});
    }
    [[nodiscard]] static const color::PowerWindow* findWindow(
        const color::Node& node, color::PowerWindowId id) {
        const auto it = std::find_if(node.power_windows.begin(), node.power_windows.end(),
            [id](const auto& window) { return window.id == id; });
        return it == node.power_windows.end() ? nullptr : &*it;
    }
    [[nodiscard]] const color::PowerWindow* currentWindow(color::PowerWindowId id) const {
        const auto* node = node_id_ ? color::findNode(graph_, *node_id_) : nullptr;
        return node ? findWindow(*node, id) : nullptr;
    }
    [[nodiscard]] std::optional<color::PowerWindowId> hitWindow(QPointF point) const {
        const auto* node = node_id_ ? color::findNode(graph_, *node_id_) : nullptr;
        if (!node) return {};
        for (auto it = node->power_windows.rbegin(); it != node->power_windows.rend(); ++it) {
            const auto g = creative_suite::composition::evaluateShapeMask(
                it->parameters, it->keyframes, frame_);
            const auto path = windowPath(it->kind, g);
            if (path.contains(point) || path.boundingRect().adjusted(-8, -8, 8, 8).contains(point))
                return it->id;
        }
        return {};
    }
    [[nodiscard]] Handle handleAt(
        const creative_suite::composition::ShapeMaskParameters& g, QPointF point) {
        if (QLineF(point, rotationHandle(g)).length() <= 10) return Handle::Rotate;
        const auto corners = handles(g);
        for (int i = 0; i < 4; ++i) if (QLineF(point, corners[i]).length() <= 9) {
            resize_handle_ = i; return Handle::Resize;
        }
        return Handle::Move;
    }
    [[nodiscard]] creative_suite::composition::ShapeMaskParameters geometryFromDrag(
        QPointF start, QPointF end) const {
        creative_suite::composition::ShapeMaskParameters g;
        g.center_x = std::clamp((start.x() + end.x()) / 2.0, -2.0, 3.0);
        g.center_y = std::clamp((start.y() + end.y()) / 2.0, -2.0, 3.0);
        g.width = std::clamp(std::abs(end.x() - start.x()), 0.01, 4.0);
        g.height = std::clamp(std::abs(end.y() - start.y()), 0.01, 4.0);
        return g;
    }
    void createWindow(QPointF start, QPointF end) {
        if (!node_id_) return; auto graph = graph_;
        const auto id = color::addPowerWindow(graph, *node_id_, draw_kind_); if (!id) return;
        if (!color::setPowerWindowGeometry(graph, *node_id_, *id, frame_, geometryFromDrag(start, end))) return;
        if (started_) started_();
        selected_window_ = *id;
        if (selected_) selected_(selected_window_);
        graph_ = graph;
        if (changed_) changed_(std::move(graph), *node_id_);
        if (finished_) finished_();
    }
    void mutateWindow(color::PowerWindowId id, bool clear) {
        if (!node_id_) return; auto graph = graph_;
        const bool changed = clear ? color::clearPowerWindowTrack(graph, *node_id_, id)
            : color::removePowerWindow(graph, *node_id_, id);
        if (!changed) return; if (started_) started_(); graph_ = graph;
        if (!clear && selected_window_ == id) {
            selected_window_.reset(); if (selected_) selected_(std::nullopt);
        }
        if (changed_) changed_(std::move(graph), *node_id_); if (finished_) finished_(); update();
    }
    rendering::PreviewFramePayload payload_;
    color::Graph graph_;
    std::optional<color::NodeId> node_id_;
    std::optional<color::PowerWindowId> selected_window_;
    qint64 frame_ = 0;
    bool enabled_ = false, draw_armed_ = false, drawing_ = false, drag_changed_ = false;
    QPointF draw_start_, draw_current_, drag_start_;
    creative_suite::composition::ShapeMaskParameters drag_geometry_;
    int resize_handle_ = 0;
    Handle active_handle_ = Handle::None;
    creative_suite::composition::ShapeMaskKind draw_kind_ =
        creative_suite::composition::ShapeMaskKind::Rectangle;
    std::function<void()> started_, finished_;
    Changed changed_;
    std::function<void(std::optional<color::PowerWindowId>)> selected_;
    std::function<void(color::PowerWindowId, int)> track_;
};

}  // namespace

namespace {

constexpr int kClipTimecodeRole = Qt::UserRole + 1;
constexpr int kClipTrackRole = Qt::UserRole + 2;
constexpr int kClipTileWidth = 132;
constexpr int kClipTileHeight = 122;

// Paints each clip tile like a color-grading strip: a header with the clip
// number, start timecode and track, the thumbnail (red frame when selected) and
// the clip name underneath.
class ClipStripDelegate final : public QStyledItemDelegate {
public:
    using QStyledItemDelegate::QStyledItemDelegate;

    void paint(QPainter* painter, const QStyleOptionViewItem& option,
        const QModelIndex& index) const override {
        painter->save();
        painter->setRenderHint(QPainter::Antialiasing);
        const QRect tile = option.rect.adjusted(2, 2, -2, -2);
        const bool selected = option.state & QStyle::State_Selected;

        // Header: number box, start timecode and track label.
        const QRect number_box(tile.left(), tile.top(), 24, 16);
        painter->setPen(QPen(QColor("#6b7684"), 1.0));
        painter->setBrush(QColor("#14181e"));
        painter->drawRoundedRect(number_box, 3, 3);
        QFont bold = painter->font();
        bold.setBold(true);
        painter->setFont(bold);
        painter->setPen(QColor("#e6ebf0"));
        painter->drawText(number_box, Qt::AlignCenter,
            QStringLiteral("%1").arg(index.row() + 1, 2, 10, QLatin1Char('0')));
        painter->drawText(QRect(number_box.right() + 5, tile.top(), 86, 16),
            Qt::AlignLeft | Qt::AlignVCenter, index.data(kClipTimecodeRole).toString());
        QFont regular = painter->font();
        regular.setBold(false);
        painter->setFont(regular);
        painter->setPen(QColor("#8a93a0"));
        painter->drawText(QRect(tile.right() - 24, tile.top(), 24, 16),
            Qt::AlignRight | Qt::AlignVCenter, index.data(kClipTrackRole).toString());

        // Thumbnail with a red frame around the selected clip.
        const QRect thumb(tile.left(), tile.top() + 20, tile.width(), 66);
        painter->setPen(QPen(selected ? QColor("#e0403a") : QColor("#2b323c"), selected ? 2.0 : 1.0));
        painter->setBrush(QColor("#101318"));
        painter->drawRoundedRect(thumb, 3, 3);
        const QIcon icon = index.data(Qt::DecorationRole).value<QIcon>();
        if (!icon.isNull()) {
            const QPixmap pixmap = icon.pixmap(thumb.size() - QSize(6, 6));
            const QRect target = QStyle::alignedRect(Qt::LeftToRight, Qt::AlignCenter,
                pixmap.size() / pixmap.devicePixelRatio(), thumb);
            painter->drawPixmap(target, pixmap);
        }

        // Clip name.
        painter->setPen(QColor("#e6ebf0"));
        const QRect label(tile.left(), thumb.bottom() + 4, tile.width(), 16);
        painter->drawText(label, Qt::AlignLeft | Qt::AlignVCenter,
            painter->fontMetrics().elidedText(index.data(Qt::DisplayRole).toString(),
                Qt::ElideRight, label.width()));
        painter->restore();
    }

    QSize sizeHint(const QStyleOptionViewItem&, const QModelIndex&) const override {
        return QSize(kClipTileWidth, kClipTileHeight);
    }
};

}  // namespace

ColorWorkspace::ColorWorkspace(QWidget* parent) : QWidget(parent) {
    setObjectName("colorWorkspacePage");
    setStyleSheet(QStringLiteral(R"(
        QWidget#colorWorkspacePage { background: #1c2028; color: #d7e0ea; }
        QWidget#colorNodesPanel, QWidget#colorPrimaryControls {
            background: #252b35; border: 1px solid #39424e; border-radius: 5px;
        }
        QWidget#colorEffectsPanel {
            background: #20242a; border: 1px solid #39424e; border-radius: 5px;
        }
        QWidget#colorWorkspacePage QLabel { color: #d7e0ea; }
        QLabel#colorWaveform {
            background: #141a22; border: 1px solid #39424e; border-radius: 5px;
        }
        QWidget#colorWorkspacePage QListWidget {
            background: #202630; color: #d7e0ea; border: 1px solid #39424e;
            padding: 3px; outline: 0;
        }
        QWidget#colorWorkspacePage QListWidget#colorClipStrip {
            background: transparent; border: none; padding: 0;
        }
        QWidget#colorWorkspacePage QPushButton,
        QWidget#colorWorkspacePage QComboBox,
        QWidget#colorWorkspacePage QDoubleSpinBox {
            background: #303946; color: #e2e8f0; border: 1px solid #526070;
            border-radius: 4px; padding: 5px 7px;
        }
        QWidget#colorWorkspacePage QPushButton:hover { background: #39516a; }
        QWidget#colorWorkspacePage QPushButton:checked {
            background: #2f5f8f; border-color: #6aa3d8;
        }
    )"));
    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(8, 8, 8, 8);
    root->setSpacing(8);
    upper_splitter_ = new QSplitter(Qt::Horizontal, this);
    upper_splitter_->setObjectName("colorWorkspaceUpperSplitter");
    upper_splitter_->setChildrenCollapsible(false);
    upper_splitter_->setHandleWidth(5);
    preview_container_ = new QWidget(this);
    preview_container_->setObjectName("colorViewerContainer");
    auto* preview_layout = new QVBoxLayout(preview_container_);
    preview_layout->setContentsMargins(0, 0, 0, 0);
    auto* comparison_bar = new QWidget(preview_container_);
    comparison_bar->setObjectName("colorGalleryComparisonBar");
    auto* comparison_layout = new QHBoxLayout(comparison_bar);
    comparison_layout->setContentsMargins(2, 2, 2, 2);
    comparison_layout->setSpacing(6);
    comparison_layout->addWidget(new QLabel(
        QCoreApplication::translate("ColorWorkspace", "Compare"), comparison_bar));
    comparison_mode_ = new QComboBox(comparison_bar);
    comparison_mode_->setObjectName("colorGalleryComparisonMode");
    comparison_mode_->addItem(QCoreApplication::translate("ColorWorkspace", "Off"),
        int(creative_suite::composition::FrameComparisonMode::Off));
    comparison_mode_->addItem(QCoreApplication::translate("ColorWorkspace", "Split-screen"),
        int(creative_suite::composition::FrameComparisonMode::SplitScreen));
    comparison_mode_->addItem(QCoreApplication::translate("ColorWorkspace", "Wipe"),
        int(creative_suite::composition::FrameComparisonMode::Wipe));
    comparison_layout->addWidget(comparison_mode_);
    comparison_wipe_slider_ = new QSlider(Qt::Horizontal, comparison_bar);
    comparison_wipe_slider_->setObjectName("colorGalleryWipePosition");
    comparison_wipe_slider_->setRange(0, 100);
    comparison_wipe_slider_->setValue(50);
    comparison_wipe_slider_->setAccessibleName(
        QCoreApplication::translate("ColorWorkspace", "Wipe position"));
    comparison_wipe_slider_->setToolTip(
        QCoreApplication::translate("ColorWorkspace", "Wipe position"));
    comparison_wipe_slider_->setFixedWidth(150);
    comparison_wipe_slider_->setEnabled(false);
    comparison_layout->addWidget(comparison_wipe_slider_);
    comparison_reference_label_ = new QLabel(
        QCoreApplication::translate("ColorWorkspace", "No comparison reference selected"),
        comparison_bar);
    comparison_reference_label_->setObjectName("colorGalleryReferenceName");
    comparison_reference_label_->setMinimumWidth(80);
    comparison_layout->addWidget(comparison_reference_label_, 1);
    preview_layout->addWidget(comparison_bar);
    // The comparison bar works with the Gallery stills and Grade Versions, which
    // are hidden for now, so it is hidden with them.
    comparison_bar->hide();

    // Viewer dock content, laid out like a color-grading viewer: a top bar, the
    // shared Viewer, a position bar and a bottom bar with tools and transport.
    auto* viewer_panel = new QWidget(this);
    viewer_panel->setObjectName("colorViewerPanel");
    auto* viewer_layout = new QVBoxLayout(viewer_panel);
    viewer_layout->setContentsMargins(0, 0, 0, 0);
    viewer_layout->setSpacing(4);
    const auto flatButton = [viewer_panel](const QString& text, const char* object_name,
                                const QString& accessible_name, int width) {
        auto* button = new QPushButton(text, viewer_panel);
        button->setObjectName(QLatin1String(object_name));
        button->setAccessibleName(accessible_name);
        button->setToolTip(accessible_name);
        button->setFixedSize(width, 26);
        button->setFocusPolicy(Qt::NoFocus);
        return button;
    };

    // Top bar: zoom, view mode, clip title, timecode and more.
    auto* viewer_top = new QHBoxLayout;
    viewer_top->setContentsMargins(4, 4, 4, 0);
    auto* viewer_zoom = new QComboBox(viewer_panel);
    viewer_zoom->setObjectName("colorViewerZoom");
    for (const char* zoom : {"Fit", "25%", "50%", "100%", "200%"})
        viewer_zoom->addItem(QCoreApplication::translate("ColorWorkspace", zoom));
    viewer_top->addWidget(viewer_zoom);
    viewer_top->addWidget(flatButton(QStringLiteral("\u25A3\u2304"), "colorViewerModeButton",
        QCoreApplication::translate("ColorWorkspace", "View mode"), 44));
    viewer_top->addStretch();
    viewer_title_ = new QLabel(QCoreApplication::translate("ColorWorkspace", "No clip"), viewer_panel);
    viewer_title_->setObjectName("colorViewerTitle");
    QFont title_font = viewer_title_->font();
    title_font.setBold(true);
    viewer_title_->setFont(title_font);
    viewer_top->addWidget(viewer_title_);
    viewer_top->addStretch();
    viewer_top_timecode_ = flatButton(QString(), "colorViewerTimecodeButton",
        QCoreApplication::translate("ColorWorkspace", "Timecode display"), 112);
    viewer_top->addWidget(viewer_top_timecode_);
    viewer_top->addWidget(flatButton(QStringLiteral("\u2026"), "colorViewerMoreButton",
        QCoreApplication::translate("ColorWorkspace", "More viewer actions"), 30));
    viewer_layout->addLayout(viewer_top);
    viewer_layout->addWidget(preview_container_, 1);

    // Position bar: follows the timeline playhead; it is read-only because the
    // Color page has no seek command yet.
    viewer_scrub_ = new QSlider(Qt::Horizontal, viewer_panel);
    viewer_scrub_->setObjectName("colorViewerScrub");
    viewer_scrub_->setAccessibleName(QCoreApplication::translate("ColorWorkspace", "Playhead position"));
    viewer_scrub_->setRange(0, 1000);
    viewer_scrub_->setEnabled(false);
    viewer_layout->addWidget(viewer_scrub_);

    // Bottom bar: picker, layers and volume on the left; transport in the
    // middle; large timecode on the right.
    auto* viewer_bottom = new QHBoxLayout;
    viewer_bottom->setContentsMargins(4, 0, 4, 4);
    viewer_bottom->addWidget(flatButton(QStringLiteral("\u2316"), "colorViewerPickerButton",
        QCoreApplication::translate("ColorWorkspace", "Pick color"), 32));
    viewer_bottom->addWidget(flatButton(QStringLiteral("\u2304"), "colorViewerPickerMenuButton",
        QCoreApplication::translate("ColorWorkspace", "Picker options"), 20));
    viewer_bottom->addWidget(flatButton(QStringLiteral("\u2263"), "colorViewerLayersButton",
        QCoreApplication::translate("ColorWorkspace", "Layers"), 32));
    auto* volume = flatButton(QStringLiteral("\u266A"), "colorViewerVolumeButton",
        QCoreApplication::translate("ColorWorkspace", "Volume"), 32);
    volume->setCheckable(true);
    viewer_bottom->addWidget(volume);
    viewer_bottom->addStretch();
    // Transport. Previous frame, Play / Pause and Next frame keep the object
    // names and commands of the buttons that used to sit under the Viewer; the
    // other buttons only change appearance until the Color page can seek.
    const struct { const char* glyph; const char* object; const char* label; bool toggle; } transport[] = {
        {"\u23EE", "colorViewerToStartButton", "Go to start", false},
        {"\u25C0", "colorPreviousFrameButton", "Previous frame", false},
        {"\u25A0", "colorViewerStopButton", "Stop", false},
        {"\u25B6", "colorPlayPauseButton", "Play / Pause", false},
        {"\u23ED", "colorNextFrameButton", "Next frame", false},
        {"\u21BB", "colorViewerLoopButton", "Loop", true},
    };
    for (const auto& spec : transport) {
        auto* button = flatButton(QString::fromUtf8(spec.glyph), spec.object,
            QCoreApplication::translate("ColorWorkspace", spec.label), 34);
        button->setCheckable(spec.toggle);
        viewer_bottom->addWidget(button);
        const QLatin1String name(spec.object);
        if (name == QLatin1String("colorPreviousFrameButton")) {
            connect(button, &QPushButton::clicked, this, [this] {
                if (playback_handler_) playback_handler_(playback::PlaybackCommand::StepBackward);
            });
        } else if (name == QLatin1String("colorViewerStopButton")) {
            connect(button, &QPushButton::clicked, this, [this] {
                if (playback_handler_) playback_handler_(playback::PlaybackCommand::Pause);
            });
        } else if (name == QLatin1String("colorPlayPauseButton")) {
            connect(button, &QPushButton::clicked, this, [this] {
                if (playback_handler_) playback_handler_(playback::PlaybackCommand::Play);
            });
        } else if (name == QLatin1String("colorNextFrameButton")) {
            connect(button, &QPushButton::clicked, this, [this] {
                if (playback_handler_) playback_handler_(playback::PlaybackCommand::StepForward);
            });
        }
    }
    viewer_bottom->addStretch();
    viewer_big_timecode_ = new QLabel(viewer_panel);
    viewer_big_timecode_->setObjectName("colorViewerTimecode");
    QFont big_font = viewer_big_timecode_->font();
    big_font.setPointSizeF(big_font.pointSizeF() + 6.0);
    big_font.setBold(true);
    viewer_big_timecode_->setFont(big_font);
    viewer_bottom->addWidget(viewer_big_timecode_);
    viewer_layout->addLayout(viewer_bottom);
    updateViewerTimecodes();
    auto* node_panel = new QWidget(this);
    node_panel->setObjectName("colorNodesPanel");
    auto* node_layout = new QVBoxLayout(node_panel);
    node_layout->addWidget(new QLabel(QCoreApplication::translate("ColorWorkspace", "Color nodes"), node_panel));
    nodes_ = new ColorNodeCanvas(node_panel);
    node_layout->addWidget(nodes_, 1);
    auto* node_action_controls = new QWidget(node_panel);
    node_action_controls->setObjectName("colorNodeActionControls");
    auto* node_action_layout = new QVBoxLayout(node_action_controls);
    node_action_layout->setContentsMargins(0, 0, 0, 0);
    node_kind_ = new QComboBox(node_action_controls);
    node_kind_->setObjectName("colorNewNodeType");
    for (const auto& effect : creative_suite::effects::builtInEffects()) {
        node_kind_->addItem(labelFor(effect.id), QString::fromUtf8(
            effect.id.data(), static_cast<qsizetype>(effect.id.size())));
    }
    const auto primary_grade = node_kind_->findData(QStringLiteral("video.primary_grade"));
    if (primary_grade >= 0) node_kind_->setCurrentIndex(primary_grade);
    node_action_layout->addWidget(node_kind_);
    auto* node_buttons = new QHBoxLayout;
    auto make_button = [node_action_controls, node_buttons](const QString& label, const char* object_name) {
        auto* button = new QPushButton(label, node_action_controls);
        button->setObjectName(QString::fromLatin1(object_name));
        node_buttons->addWidget(button);
        return button;
    };
    auto* add = make_button(QCoreApplication::translate("ColorWorkspace", "Add Effect"), "colorAddNodeButton");
    add_branch_button_ = make_button(QCoreApplication::translate("ColorWorkspace", "Add Branch"), "colorAddParallelBranchButton");
    auto* toggle = make_button(QCoreApplication::translate("ColorWorkspace", "On/Off"), "colorToggleNodeButton");
    auto* remove = make_button(QCoreApplication::translate("ColorWorkspace", "Remove"), "colorRemoveNodeButton");
    node_action_layout->addLayout(node_buttons);
    node_action_controls->hide();
    node_layout->addWidget(node_action_controls);
    upper_splitter_->addWidget(node_panel);
    effects_panel_ = new QWidget(this);
    effects_panel_->setObjectName("colorEffectsPanel");
    effects_panel_->setMinimumWidth(240);
    effects_catalog_layout_ = new QVBoxLayout(effects_panel_);
    effects_catalog_layout_->setContentsMargins(6, 6, 6, 6);
    effects_catalog_layout_->setSpacing(4);
    auto* effects_title = new QLabel(
        QCoreApplication::translate("MainWindow", "Effects"), effects_panel_);
    effects_title->setObjectName("colorEffectsPanelTitle");
    effects_catalog_layout_->addWidget(effects_title);
    upper_splitter_->addWidget(effects_panel_);
    upper_splitter_->setStretchFactor(0, 3);
    upper_splitter_->setStretchFactor(1, 2);
    effects_panel_->hide();
    // The node canvas and the effects panel become the central area of the dock
    // host below; the Viewer is a dock beside them.

    clips_ = new QListWidget(this);
    clips_->setObjectName("colorClipStrip");
    clips_->setViewMode(QListView::IconMode);
    clips_->setFlow(QListView::LeftToRight);
    clips_->setWrapping(false);
    clips_->setMovement(QListView::Static);
    clips_->setIconSize(QSize(112, 63));
    clips_->setFrameShape(QFrame::NoFrame);
    clips_->setItemDelegate(new ClipStripDelegate(clips_));
    clips_->setFixedHeight(kClipTileHeight + 8);
    // The clip strip and the timeline share one content widget that becomes the
    // "Timeline" dock below, so they move together.
    auto* middle_content = new QWidget(this);
    middle_content->setObjectName("colorTimelineDockContent");
    auto* middle_layout = new QVBoxLayout(middle_content);
    middle_layout->setContentsMargins(0, 0, 0, 0);
    middle_layout->setSpacing(0);  // the timeline sits directly under the strip
    middle_layout->addWidget(clips_);
    // Real timeline, fed from the project's clips; it sits under the Gallery.
    timeline_view_ = new ColorTimelineView(this);
    timeline_view_->setClipClickedHandler([this](timeline::ClipId id) {
        if (clip_selected_handler_) clip_selected_handler_(id);
    });

    auto* gallery_panel = new QWidget(this);
    gallery_panel->setObjectName("colorGalleryPanel");
    auto* gallery_layout = new QVBoxLayout(gallery_panel);
    gallery_layout->setContentsMargins(0, 0, 0, 0);
    auto* gallery_header = new QHBoxLayout;
    gallery_header->addWidget(new QLabel(QCoreApplication::translate("ColorWorkspace", "Gallery"), gallery_panel));
    gallery_header->addStretch();
    capture_still_button_ = new QPushButton(QCoreApplication::translate("ColorWorkspace", "Capture still"), gallery_panel);
    capture_still_button_->setObjectName("colorCaptureStillButton");
    auto* rename_still = new QPushButton(QCoreApplication::translate("ColorWorkspace", "Rename"), gallery_panel);
    rename_still->setObjectName("colorRenameStillButton");
    auto* remove_still = new QPushButton(QCoreApplication::translate("ColorWorkspace", "Remove still"), gallery_panel);
    remove_still->setObjectName("colorRemoveStillButton");
    gallery_header->addWidget(capture_still_button_);
    gallery_header->addWidget(rename_still);
    gallery_header->addWidget(remove_still);
    gallery_layout->addLayout(gallery_header);
    stills_ = new QListWidget(gallery_panel);
    stills_->setObjectName("colorGalleryStills");
    stills_->setViewMode(QListView::IconMode);
    stills_->setFlow(QListView::LeftToRight);
    stills_->setWrapping(false);
    stills_->setMovement(QListView::Static);
    stills_->setIconSize(QSize(112, 63));
    stills_->setFixedHeight(94);
    gallery_layout->addWidget(stills_);
    auto* gallery_versions_row = new QHBoxLayout;
    gallery_versions_row->addWidget(gallery_panel, 3);
    grade_versions_panel_ = new QWidget(this);
    grade_versions_panel_->setObjectName("colorGradeVersionsPanel");
    auto* grade_versions_layout = new QVBoxLayout(grade_versions_panel_);
    grade_versions_layout->setContentsMargins(0, 0, 0, 0);
    auto* grade_versions_header = new QHBoxLayout;
    grade_versions_header->addWidget(new QLabel(
        QCoreApplication::translate("ColorWorkspace", "Grade Versions"),
        grade_versions_panel_));
    grade_versions_header->addStretch();
    save_grade_version_button_ = new QPushButton(
        QCoreApplication::translate("ColorWorkspace", "Save Version"),
        grade_versions_panel_);
    save_grade_version_button_->setObjectName("colorSaveGradeVersionButton");
    grade_versions_header->addWidget(save_grade_version_button_);
    grade_versions_layout->addLayout(grade_versions_header);
    grade_versions_ = new QListWidget(grade_versions_panel_);
    grade_versions_->setObjectName("colorGradeVersions");
    grade_versions_->setFixedHeight(74);
    grade_versions_layout->addWidget(grade_versions_);
    auto* grade_version_actions = new QHBoxLayout;
    apply_grade_version_button_ = new QPushButton(
        QCoreApplication::translate("ColorWorkspace", "Apply Version"),
        grade_versions_panel_);
    apply_grade_version_button_->setObjectName("colorApplyGradeVersionButton");
    compare_grade_version_button_ = new QPushButton(
        QCoreApplication::translate("ColorWorkspace", "Compare Version"),
        grade_versions_panel_);
    compare_grade_version_button_->setObjectName("colorCompareGradeVersionButton");
    compare_grade_version_button_->setEnabled(false);
    rename_grade_version_button_ = new QPushButton(
        QCoreApplication::translate("ColorWorkspace", "Rename Version"),
        grade_versions_panel_);
    rename_grade_version_button_->setObjectName("colorRenameGradeVersionButton");
    remove_grade_version_button_ = new QPushButton(
        QCoreApplication::translate("ColorWorkspace", "Remove Version"),
        grade_versions_panel_);
    remove_grade_version_button_->setObjectName("colorRemoveGradeVersionButton");
    grade_version_actions->addWidget(apply_grade_version_button_);
    grade_version_actions->addWidget(compare_grade_version_button_);
    grade_version_actions->addWidget(rename_grade_version_button_);
    grade_version_actions->addWidget(remove_grade_version_button_);
    grade_versions_layout->addLayout(grade_version_actions);
    gallery_versions_row->addWidget(grade_versions_panel_, 2);
    // Hidden for now at the maintainer's request; the panel, its buttons and
    // their wiring stay alive so it can be shown again later.
    grade_versions_panel_->hide();
    // The Gallery (stills) and Grade Versions are out of the dock for now: they
    // live in a hidden host with all their controls and wiring intact. To show
    // them again, put `hidden_gallery_host` in a layout and show it.
    auto* hidden_gallery_host = new QWidget(this);
    hidden_gallery_host->setObjectName("colorHiddenGalleryHost");
    hidden_gallery_host->setLayout(gallery_versions_row);
    hidden_gallery_host->hide();
    middle_layout->addWidget(timeline_view_);
    connect(save_grade_version_button_, &QPushButton::clicked,
        this, [this] { saveGradeVersion(); });
    connect(apply_grade_version_button_, &QPushButton::clicked,
        this, [this] { applySelectedGradeVersion(); });
    connect(compare_grade_version_button_, &QPushButton::clicked,
        this, [this] { compareSelectedGradeVersion(); });
    connect(rename_grade_version_button_, &QPushButton::clicked,
        this, [this] { renameSelectedGradeVersion(); });
    connect(remove_grade_version_button_, &QPushButton::clicked,
        this, [this] { removeSelectedGradeVersion(); });
    connect(grade_versions_, &QListWidget::currentRowChanged, this, [this](int row) {
        const bool selected = row >= 0;
        apply_grade_version_button_->setEnabled(selected);
        compare_grade_version_button_->setEnabled(selected);
        rename_grade_version_button_->setEnabled(selected);
        remove_grade_version_button_->setEnabled(selected);
    });
    connect(capture_still_button_, &QPushButton::clicked, this, [this] {
        if (capture_still_handler_) capture_still_handler_();
    });
    connect(rename_still, &QPushButton::clicked, this, [this] { renameSelectedStill(); });
    connect(remove_still, &QPushButton::clicked, this, [this] {
        const auto* item = stills_->currentItem();
        if (item && remove_still_handler_)
            remove_still_handler_(item->data(Qt::UserRole).toString());
    });
    connect(stills_, &QListWidget::currentRowChanged, this,
        [this](int) { handleGallerySelectionChanged(); });
    connect(stills_, &QListWidget::itemClicked, this,
        [this](QListWidgetItem*) { handleGallerySelectionChanged(); });
    connect(comparison_mode_, qOverload<int>(&QComboBox::currentIndexChanged),
        this, [this](int) { applyPreviewComparison(); });
    connect(comparison_wipe_slider_, &QSlider::valueChanged, this,
        [this](int) { applyPreviewComparison(); });

    // Bottom dock area: an embedded QMainWindow hosting the Timeline dock (clip
    // strip, Gallery and timeline) above three child docks.
    // Each dock carries its own row of unlabeled placeholder buttons (6, 11
    // and 3; no behavior yet) so the buttons travel with their dock.
    auto* dock_host = new QMainWindow(this);
    // QMainWindow always adds Qt::Window; embed it as a plain child widget.
    dock_host->setWindowFlags(Qt::Widget);
    dock_host->setObjectName("colorBottomDockHost");
    dock_host->setDockNestingEnabled(true);
    // No explicit minimum height: the dock layout derives it from its docks, so
    // they can never be squeezed into overlapping each other.
    // The node canvas (with the effects panel) is the central area; docks sit
    // around it. The bottom area spans the full width under the Viewer dock.
    dock_host->setCentralWidget(upper_splitter_);
    dock_host->setCorner(Qt::BottomLeftCorner, Qt::BottomDockWidgetArea);
    dock_host->setCorner(Qt::BottomRightCorner, Qt::BottomDockWidgetArea);
    auto* viewer_dock = new QDockWidget(
        QCoreApplication::translate("ColorWorkspace", "Viewer"), dock_host);
    viewer_dock->setObjectName("colorViewerDock");
    viewer_dock->setFeatures(QDockWidget::DockWidgetClosable |
                             QDockWidget::DockWidgetMovable |
                             QDockWidget::DockWidgetFloatable);
    viewer_dock->setWidget(viewer_panel);
    dock_host->addDockWidget(Qt::LeftDockWidgetArea, viewer_dock);
    auto* timeline_dock = new QDockWidget(
        QCoreApplication::translate("ColorWorkspace", "Timeline"), dock_host);
    timeline_dock->setObjectName("colorTimelineDock");
    timeline_dock->setFeatures(QDockWidget::DockWidgetClosable |
                               QDockWidget::DockWidgetMovable |
                               QDockWidget::DockWidgetFloatable);
    // The content scrolls when the dock is smaller than the strip, Gallery and
    // timeline need, so the dock never forces the page taller.
    auto* middle_scroll = new QScrollArea(timeline_dock);
    middle_scroll->setObjectName("colorTimelineDockScroll");
    middle_scroll->setFrameShape(QFrame::NoFrame);
    middle_scroll->setWidgetResizable(true);
    middle_scroll->setMinimumSize(200, 80);
    // Never scroll sideways: the strip and timeline always fit the dock width.
    middle_scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    middle_scroll->setWidget(middle_content);
    timeline_dock->setWidget(middle_scroll);
    dock_host->addDockWidget(Qt::BottomDockWidgetArea, timeline_dock);
    QDockWidget* first_child_dock = nullptr;
    std::vector<QDockWidget*> child_dock_list;
    QDockWidget* previous_dock = nullptr;
    int tool_index = 0;
    enum class ButtonAlign { Left, Center, Right };
    const struct {
        const char* object_name;
        const char* title;
        int button_count;
        ButtonAlign align;
    } child_docks[] = {
        {"colorMotionEffectsDock", "Motion Effects", 6, ButtonAlign::Left},
        {"colorSizingDock", "Sizing - Input Sizing", 10, ButtonAlign::Center},
        {"colorKeyframesDock", "Keyframes", 3, ButtonAlign::Right},
    };
    for (const auto& entry : child_docks) {
        auto* dock = new QDockWidget(
            QCoreApplication::translate("ColorWorkspace", entry.title), dock_host);
        dock->setObjectName(QString::fromLatin1(entry.object_name));
        dock->setFeatures(QDockWidget::DockWidgetClosable |
                          QDockWidget::DockWidgetMovable |
                          QDockWidget::DockWidgetFloatable);
        auto* content = new QWidget(dock);
        auto* content_layout = new QVBoxLayout(content);
        content_layout->setContentsMargins(4, 4, 4, 4);
        content_layout->setSpacing(4);
        auto* button_row = new QHBoxLayout;
        button_row->setSpacing(4);
        if (entry.align != ButtonAlign::Left) button_row->addStretch();
        // The Motion Effects dock's buttons select its six pages, in order:
        // Camera Raw, Color Match, Primaries - Color Bars, HDR Color Wheels,
        // RGB Mixer and Motion Effects (all visual only for now).
        const bool motion_dock = QLatin1String(entry.object_name) == QLatin1String("colorMotionEffectsDock");
        const bool keyframes_dock =
            QLatin1String(entry.object_name) == QLatin1String("colorKeyframesDock");
        const bool has_pages = motion_dock || keyframes_dock ||
            QLatin1String(entry.object_name) == QLatin1String("colorSizingDock");
        QStackedWidget* pages = has_pages ? new QStackedWidget(content) : nullptr;
        auto* page_buttons = has_pages ? new QButtonGroup(content) : nullptr;
        // Pages other than the first are built when their button is first
        // clicked, so opening Color does not construct every page of every dock.
        auto lazy_pages = std::make_shared<std::map<int, std::function<QWidget*()>>>();
        const struct ToolButtonSpec {
            ColorToolIcon icon;
            const char* label;
        } tool_specs[19] = {
            {ColorToolIcon::CameraRaw, "Camera Raw"},
            {ColorToolIcon::ColorMatch, "Color Match"},
            {ColorToolIcon::PrimariesBars, "Primaries - Color Bars"},
            {ColorToolIcon::HdrWheels, "HDR Color Wheels"},
            {ColorToolIcon::RgbMixer, "RGB Mixer"},
            {ColorToolIcon::MotionEffects, "Motion Effects"},
            {ColorToolIcon::Curves, "Curves - Custom"},
            {ColorToolIcon::ColorSlice, "Color Slice"},
            {ColorToolIcon::ChromaWarp, "Chroma Warp"},
            {ColorToolIcon::Qualifier, "Qualifier"},
            {ColorToolIcon::Window, "Window"},
            {ColorToolIcon::Tracker, "Tracker"},
            {ColorToolIcon::SmartMask, "Smart Mask"},
            {ColorToolIcon::Blur, "Blur"},
            {ColorToolIcon::Key, "Key"},
            {ColorToolIcon::InputSizing, "Input Sizing"},
            {ColorToolIcon::Keyframes, "Keyframes"},
            {ColorToolIcon::Scopes, "Scopes"},
            {ColorToolIcon::Info, "Info"},
        };
        for (int i = 0; i < entry.button_count; ++i) {
            auto* button = new QPushButton(content);
            const int current_tool_index = ++tool_index;
            button->setObjectName(QStringLiteral("colorToolButton%1").arg(current_tool_index));
            button->setFixedSize(40, 32);
            button->setFocusPolicy(Qt::NoFocus);
            if (current_tool_index >= 1 && current_tool_index <= 19) {
                const auto& spec = tool_specs[current_tool_index - 1];
                const QString label = QCoreApplication::translate("ColorWorkspace", spec.label);
                button->setIcon(colorToolIcon(spec.icon));
                button->setIconSize(QSize(20, 20));
                button->setToolTip(label);
                button->setAccessibleName(label);
            }
            button_row->addWidget(button);
            if (has_pages) {
                button->setCheckable(true);
                page_buttons->addButton(button, i);
                auto build_page = [this, pages, i, motion_dock, keyframes_dock]() -> QWidget* {
                QWidget* page = nullptr;
                if (!motion_dock) {
                    // Sizing dock: pages 1 to 10 are Curves - Custom, Color
                    // Slice, Chroma Warp, Qualifier, Window, Tracker, Smart
                    // Mask, Blur, Key and Input Sizing.
                    if (keyframes_dock) {
                        // Keyframes dock: pages 1 to 3 are Keyframes, Scopes
                        // and Info.
                        if (i == 2) {
                            auto* scroll = new QScrollArea(pages);
                            scroll->setObjectName("colorInfoScroll");
                            scroll->setFrameShape(QFrame::NoFrame);
                            scroll->setWidgetResizable(true);
                            auto* w = new InfoPage(scroll);
                            info_page_ = w;
                            scroll->setWidget(w);
                            page = scroll;
                            syncKeyframesDockPages();
                        } else if (i == 1) {
                            auto* scroll = new QScrollArea(pages);
                            scroll->setObjectName("colorScopesScroll");
                            scroll->setFrameShape(QFrame::NoFrame);
                            scroll->setWidgetResizable(true);
                            auto* w = new ScopesPage(scroll);
                            scopes_page_ = w;
                            w->setModeChangedHandler([this](const QString& mode_key) {
                                if (scope_mode_) {
                                    const int idx = scope_mode_->findData(mode_key);
                                    if (idx >= 0) {
                                        const QSignalBlocker blocker(scope_mode_);
                                        scope_mode_->setCurrentIndex(idx);
                                    }
                                }
                                if (!latest_scope_source_.isNull()) {
                                    const QImage src = latest_scope_source_;
                                    QPointer<ScopesPage> target_page = scopes_page_;
                                    QPointer<ColorWorkspace> target_ws = this;
                                    QThreadPool::globalInstance()->start([target_ws, target_page, src, mode_key] {
                                        auto plot = calculateScope(src, mode_key);
                                        QMetaObject::invokeMethod(target_ws, [target_ws, target_page, plot = std::move(plot)] {
                                            if (target_ws) target_ws->latest_scope_plot_ = plot;
                                            if (target_page) target_page->setScopeImage(plot);
                                        }, Qt::QueuedConnection);
                                    });
                                }
                            });
                            scroll->setWidget(w);
                            page = scroll;
                            syncKeyframesDockPages();
                        } else if (i == 0) {
                            auto* scroll = new QScrollArea(pages);
                            scroll->setObjectName("colorKeyframesScroll");
                            scroll->setFrameShape(QFrame::NoFrame);
                            scroll->setWidgetResizable(true);
                            auto* w = new KeyframesPage(scroll);
                            keyframes_page_ = w;
                            w->setSeekRequestedHandler([this](qint64 target_frame) {
                                setPlayheadFrame(target_frame);
                                if (seek_frame_handler_) seek_frame_handler_(target_frame);
                            });
                            w->setAddKeyframeHandler([this](int track_index, qint64 local_frame) {
                                if (track_index != 1) return;
                                const auto nid = targetWindowNode();
                                if (!nid || !selected_power_window_) return;
                                auto graph = graph_;
                                const auto* node = color::findNode(graph, *nid);
                                if (!node) return;
                                const auto found = std::find_if(node->power_windows.begin(), node->power_windows.end(),
                                    [this](const auto& win) { return win.id == *selected_power_window_; });
                                if (found == node->power_windows.end()) return;
                                if (color::setPowerWindowGeometry(graph, *nid, *selected_power_window_,
                                        local_frame, found->parameters)) {
                                    if (grade_edit_started_handler_) grade_edit_started_handler_();
                                    submit(std::move(graph), *nid, false);
                                    if (grade_edit_finished_handler_) grade_edit_finished_handler_();
                                    syncKeyframesDockPages();
                                }
                            });
                            w->setTrackEnabledChangedHandler([this](int track_index, bool enabled) {
                                auto graph = graph_;
                                bool changed = false;
                                for (auto& node : graph.nodes) {
                                    if (node.type != color::NodeType::Effect || !node.effect) continue;
                                    const bool is_sizing = node.effect->id == "video.input_sizing";
                                    if ((track_index == 2 && is_sizing) || (track_index == 1 && !is_sizing)) {
                                        if (node.effect->enabled != enabled) {
                                            node.effect->enabled = enabled;
                                            changed = true;
                                        }
                                    }
                                }
                                if (changed) {
                                    if (grade_edit_started_handler_) grade_edit_started_handler_();
                                    submit(std::move(graph), selected_node_, false);
                                    if (grade_edit_finished_handler_) grade_edit_finished_handler_();
                                }
                            });
                            scroll->setWidget(w);
                            page = scroll;
                            syncKeyframesDockPages();
                        } else {
                            page = new QWidget(pages);
                        }
                    } else if (i == 9) {
                        auto* scroll = new QScrollArea(pages);
                        scroll->setObjectName("colorInputSizingScroll");
                        scroll->setFrameShape(QFrame::NoFrame);
                        scroll->setWidgetResizable(true);
                        auto* w = new InputSizingPage(scroll);
                        input_sizing_page_ = w;
                        w->setEffectChangedHandler([this](const creative_suite::effects::EffectInstance& eff) {
                            upsertEffectNode(eff);
                        });
                        scroll->setWidget(w);
                        page = scroll;
                        syncSizingDockPages();
                    } else if (i == 8) {
                        auto* scroll = new QScrollArea(pages);
                        scroll->setObjectName("colorKeyScroll");
                        scroll->setFrameShape(QFrame::NoFrame);
                        scroll->setWidgetResizable(true);
                        auto* w = new KeyPage(scroll);
                        key_page_ = w;
                        w->setEffectChangedHandler([this](const creative_suite::effects::EffectInstance& eff) {
                            upsertEffectNode(eff);
                        });
                        scroll->setWidget(w);
                        page = scroll;
                        syncSizingDockPages();
                    } else if (i == 7) {
                        auto* scroll = new QScrollArea(pages);
                        scroll->setObjectName("colorBlurScroll");
                        scroll->setFrameShape(QFrame::NoFrame);
                        scroll->setWidgetResizable(true);
                        auto* w = new BlurPage(scroll);
                        blur_page_ = w;
                        w->setEffectChangedHandler([this](const creative_suite::effects::EffectInstance& eff) {
                            upsertEffectNode(eff);
                        });
                        scroll->setWidget(w);
                        page = scroll;
                        syncSizingDockPages();
                    } else if (i == 6) {
                        auto* scroll = new QScrollArea(pages);
                        scroll->setObjectName("colorSmartMaskScroll");
                        scroll->setFrameShape(QFrame::NoFrame);
                        scroll->setWidgetResizable(true);
                        scroll->setWidget(new SmartMaskPage(scroll));
                        page = scroll;
                    } else if (i == 5) {
                        auto* scroll = new QScrollArea(pages);
                        scroll->setObjectName("colorTrackerScroll");
                        scroll->setFrameShape(QFrame::NoFrame);
                        scroll->setWidgetResizable(true);
                        auto* w = new TrackerPage(scroll);
                        tracker_page_ = w;
                        w->setHandlers(
                            [this](int dir) {
                                if (selected_power_window_) requestPowerWindowTrack(*selected_power_window_, dir);
                            },
                            [this] { cancelPowerWindowTracking(); },
                            [this] {
                                const auto nid = targetWindowNode();
                                if (!nid || !selected_power_window_) return;
                                auto graph = graph_;
                                if (color::clearPowerWindowTrack(graph, *nid, *selected_power_window_)) {
                                    if (grade_edit_started_handler_) grade_edit_started_handler_();
                                    submit(std::move(graph), *nid, true);
                                    if (grade_edit_finished_handler_) grade_edit_finished_handler_();
                                }
                            });
                        scroll->setWidget(w);
                        page = scroll;
                        syncSizingDockPages();
                    } else if (i == 4) {
                        auto* scroll = new QScrollArea(pages);
                        scroll->setObjectName("colorWindowScroll");
                        scroll->setFrameShape(QFrame::NoFrame);
                        scroll->setWidgetResizable(true);
                        auto* w = new WindowPage(scroll);
                        window_page_ = w;
                        w->setHandlers(
                            [this](creative_suite::composition::ShapeMaskKind kind) {
                                auto nid = targetWindowNode();
                                auto graph = graph_;
                                if (!nid) {
                                    const auto anchor = color::findNode(graph, 1) ? color::NodeId{1} : color::NodeId{};
                                    if (anchor != 0) {
                                        (void)color::insertEffectAfter(graph, anchor,
                                            creative_suite::effects::makeDefaultInstance("video.primary_grade"));
                                        const auto order = color::effectNodesInOrder(graph);
                                        if (!order.empty()) nid = order.back();
                                    }
                                }
                                if (!nid) return;
                                if (const auto wid = color::addPowerWindow(graph, *nid, kind)) {
                                    if (grade_edit_started_handler_) grade_edit_started_handler_();
                                    selected_power_window_ = *wid;
                                    submit(std::move(graph), *nid, true);
                                    if (grade_edit_finished_handler_) grade_edit_finished_handler_();
                                }
                            },
                            [this](color::PowerWindowId wid) {
                                const auto nid = targetWindowNode();
                                if (!nid) return;
                                auto graph = graph_;
                                if (color::removePowerWindow(graph, *nid, wid)) {
                                    if (grade_edit_started_handler_) grade_edit_started_handler_();
                                    if (selected_power_window_ == wid) selected_power_window_.reset();
                                    submit(std::move(graph), *nid, true);
                                    if (grade_edit_finished_handler_) grade_edit_finished_handler_();
                                }
                            },
                            [this](std::optional<color::PowerWindowId> wid) {
                                selected_power_window_ = wid;
                                refreshPowerWindowOverlay();
                                refreshControls();
                            },
                            [this](color::PowerWindowId wid, double soft, bool inv, color::WindowCombineMode mode) {
                                const auto nid = targetWindowNode();
                                if (!nid) return;
                                auto graph = graph_;
                                if (color::setPowerWindowSettings(graph, *nid, wid, soft, inv, mode)) {
                                    if (grade_edit_started_handler_) grade_edit_started_handler_();
                                    submit(std::move(graph), *nid, false);
                                    if (grade_edit_finished_handler_) grade_edit_finished_handler_();
                                }
                            },
                            [this](color::PowerWindowId wid, double cx, double cy, double width, double height, double rot) {
                                const auto nid = targetWindowNode();
                                if (!nid) return;
                                auto graph = graph_;
                                const auto* node = color::findNode(graph, *nid);
                                if (!node) return;
                                const auto found = std::find_if(node->power_windows.begin(), node->power_windows.end(),
                                    [wid](const auto& win) { return win.id == wid; });
                                if (found == node->power_windows.end()) return;
                                auto geom = found->parameters;
                                geom.center_x = cx;
                                geom.center_y = cy;
                                geom.width = width;
                                geom.height = height;
                                geom.rotation = rot;
                                const auto local_frame = std::max<qint64>(0, playhead_frame_ - selected_clip_start_frame_);
                                if (color::setPowerWindowGeometry(graph, *nid, wid, local_frame, geom)) {
                                    if (grade_edit_started_handler_) grade_edit_started_handler_();
                                    submit(std::move(graph), *nid, false);
                                    if (grade_edit_finished_handler_) grade_edit_finished_handler_();
                                }
                            });
                        scroll->setWidget(w);
                        page = scroll;
                        syncSizingDockPages();
                    } else if (i == 3) {
                        auto* scroll = new QScrollArea(pages);
                        scroll->setObjectName("colorQualifierScroll");
                        scroll->setFrameShape(QFrame::NoFrame);
                        scroll->setWidgetResizable(true);
                        auto* w = new QualifierPage(scroll);
                        qualifier_page_ = w;
                        w->setQualifierChangedHandler([this](const creative_suite::effects::TonalQualifier& q) {
                            auto graph = graph_;
                            const auto nid = ensureCurvesNode(graph);
                            if (!nid) return;
                            if (color::setCurvesQualifier(graph, *nid, q)) {
                                submit(std::move(graph), *nid, false);
                            }
                        });
                        scroll->setWidget(w);
                        page = scroll;
                        syncSizingDockPages();
                    } else if (i == 2) {
                        auto* scroll = new QScrollArea(pages);
                        scroll->setObjectName("colorChromaWarpScroll");
                        scroll->setFrameShape(QFrame::NoFrame);
                        scroll->setWidgetResizable(true);
                        scroll->setWidget(new ChromaWarpPage(scroll));
                        page = scroll;
                    } else if (i == 1) {
                        auto* scroll = new QScrollArea(pages);
                        scroll->setObjectName("colorSliceScroll");
                        scroll->setFrameShape(QFrame::NoFrame);
                        scroll->setWidgetResizable(true);
                        auto* w = new ColorSlicePage(scroll);
                        color_slice_page_ = w;
                        w->setEffectChangedHandler([this](const creative_suite::effects::EffectInstance& eff) {
                            upsertEffectNode(eff);
                        });
                        scroll->setWidget(w);
                        page = scroll;
                        syncSizingDockPages();
                    } else if (i == 0) {
                        auto* scroll = new QScrollArea(pages);
                        scroll->setObjectName("colorCurvesScroll");
                        scroll->setFrameShape(QFrame::NoFrame);
                        scroll->setWidgetResizable(true);
                        auto* w = new CurvesPage(scroll);
                        curves_page_ = w;
                        w->setHandlers(
                            [this] { if (grade_edit_started_handler_) grade_edit_started_handler_(); },
                            [this] { if (grade_edit_finished_handler_) grade_edit_finished_handler_(); },
                            [this](color::CurveKind kind, creative_suite::effects::CurvesPointList pts) {
                                auto graph = graph_;
                                const auto nid = ensureCurvesNode(graph);
                                if (!nid) return;
                                if (color::setCurvePoints(graph, *nid, kind, std::move(pts))) {
                                    submit(std::move(graph), *nid, false);
                                }
                            },
                            [this](color::CurveKind) { syncSizingDockPages(); });
                        scroll->setWidget(w);
                        page = scroll;
                        syncSizingDockPages();
                    } else {
                        page = new QWidget(pages);
                    }
                }
                else if (i == 0) {
                    auto* scroll = new QScrollArea(pages);
                    scroll->setObjectName("colorCameraRawScroll");
                    scroll->setFrameShape(QFrame::NoFrame);
                    scroll->setWidgetResizable(true);
                    auto* w = new CameraRawPage(scroll);
                    camera_raw_page_ = w;
                    w->setEffectChangedHandler([this](const creative_suite::effects::EffectInstance& eff) {
                        upsertEffectNode(eff);
                    });
                    scroll->setWidget(w);
                    page = scroll;
                    syncMotionDockPages();
                }
                else if (i == 1) {
                    auto* scroll = new QScrollArea(pages);
                    scroll->setObjectName("colorColorMatchScroll");
                    scroll->setFrameShape(QFrame::NoFrame);
                    scroll->setWidgetResizable(true);
                    auto* w = new ColorMatchPage(scroll);
                    color_match_page_ = w;
                    w->setMatchRequestedHandler([this](const ColorMatchPage::MatchRequest& req) {
                        auto eff = creative_suite::effects::makeDefaultInstance("video.primary_grade");
                        auto set = [&](std::string_view key, double v) {
                            (void)creative_suite::effects::setParameterValue(eff, key, v);
                        };
                        const double temp_val = std::clamp((req.color_temp_kelvin - 6500.0) / 80.0, -100.0, 100.0);
                        set("temperature", temp_val);
                        auto gamma_for = [](int idx) {
                            switch (idx) {
                            case 1: return 2.2;
                            case 2: return 2.4;
                            case 3: return 2.6;
                            case 4: return 2.2;
                            case 5: return 2.22;
                            case 6: return 1.0;
                            default: return 2.2;
                            }
                        };
                        if (req.source_gamma_index > 0 || req.target_gamma_index > 0) {
                            const double ratio = std::clamp(
                                gamma_for(req.target_gamma_index) / gamma_for(req.source_gamma_index), 0.25, 4.0);
                            const double g = std::clamp(ratio * 100.0, 25.0, 400.0);
                            set("gamma_red", g);
                            set("gamma_green", g);
                            set("gamma_blue", g);
                        }
                        if (!latest_scope_source_.isNull() &&
                            latest_scope_source_.width() > 0 && latest_scope_source_.height() > 0) {
                            const auto img = latest_scope_source_.convertToFormat(QImage::Format_RGB32);
                            double sr = 0.0, sg = 0.0, sb = 0.0;
                            double max_luma = 0.01;
                            int count = 0;
                            for (int row = 0; row < 4; ++row) {
                                const int py = std::clamp(
                                    static_cast<int>(img.height() * (0.2 + row * 0.2)), 0, img.height() - 1);
                                const auto* line = reinterpret_cast<const QRgb*>(img.constScanLine(py));
                                for (int col = 0; col < 6; ++col) {
                                    const int px = std::clamp(
                                        static_cast<int>(img.width() * (0.2 + col * 0.12)), 0, img.width() - 1);
                                    const double r = qRed(line[px]) / 255.0;
                                    const double g = qGreen(line[px]) / 255.0;
                                    const double b = qBlue(line[px]) / 255.0;
                                    sr += r; sg += g; sb += b;
                                    max_luma = std::max(max_luma, 0.2126 * r + 0.7152 * g + 0.0722 * b);
                                    ++count;
                                }
                            }
                            if (count > 0) {
                                const double mr = std::max(0.02, sr / count);
                                const double mg = std::max(0.02, sg / count);
                                const double mb = std::max(0.02, sb / count);
                                const double avg = (mr + mg + mb) / 3.0;
                                double white_scale = 1.0;
                                if (req.use_white_level && req.white_level > 0.05) {
                                    white_scale = std::clamp(req.white_level / max_luma, 0.5, 2.0);
                                }
                                set("red_gain", std::clamp((avg / mr) * white_scale * 100.0, 20.0, 200.0));
                                set("green_gain", std::clamp((avg / mg) * white_scale * 100.0, 20.0, 200.0));
                                set("blue_gain", std::clamp((avg / mb) * white_scale * 100.0, 20.0, 200.0));
                            }
                        } else if (req.use_white_level) {
                            const double gain = std::clamp(req.white_level / 0.9 * 100.0, 20.0, 200.0);
                            set("red_gain", gain);
                            set("green_gain", gain);
                            set("blue_gain", gain);
                        }
                        upsertEffectNode(eff);
                        syncMotionDockPages();
                    });
                    scroll->setWidget(w);
                    page = scroll;
                }
                else if (i == 2) {
                    // Tall page: scrolls when the dock is short or narrow.
                    auto* scroll = new QScrollArea(pages);
                    scroll->setObjectName("colorPrimariesBarsScroll");
                    scroll->setFrameShape(QFrame::NoFrame);
                    scroll->setWidgetResizable(true);
                    auto* w = new PrimariesBarsPage(scroll);
                    primaries_bars_page_ = w;
                    w->setEffectChangedHandler([this](const creative_suite::effects::EffectInstance& eff) {
                        upsertEffectNode(eff);
                    });
                    w->setAutoBalanceHandler([this] { applyAutoBalance(); });
                    scroll->setWidget(w);
                    page = scroll;
                    syncMotionDockPages();
                }
                else if (i == 3) {
                    auto* scroll = new QScrollArea(pages);
                    scroll->setObjectName("colorHdrWheelsScroll");
                    scroll->setFrameShape(QFrame::NoFrame);
                    scroll->setWidgetResizable(true);
                    auto* w = new HdrWheelsPage(scroll);
                    hdr_wheels_page_ = w;
                    w->setEffectChangedHandler([this](const creative_suite::effects::EffectInstance& eff) {
                        upsertEffectNode(eff);
                    });
                    scroll->setWidget(w);
                    page = scroll;
                    syncMotionDockPages();
                }
                else if (i == 4) {
                    auto* scroll = new QScrollArea(pages);
                    scroll->setObjectName("colorRgbMixerScroll");
                    scroll->setFrameShape(QFrame::NoFrame);
                    scroll->setWidgetResizable(true);
                    auto* w = new RgbMixerPage(scroll);
                    rgb_mixer_page_ = w;
                    w->setEffectChangedHandler([this](const creative_suite::effects::EffectInstance& eff) {
                        upsertEffectNode(eff);
                    });
                    scroll->setWidget(w);
                    page = scroll;
                    syncMotionDockPages();
                }
                else if (i == 5) {
                    auto* scroll = new QScrollArea(pages);
                    scroll->setObjectName("colorMotionEffectsScroll");
                    scroll->setFrameShape(QFrame::NoFrame);
                    scroll->setWidgetResizable(true);
                    auto* w = new MotionEffectsPage(scroll);
                    motion_effects_page_ = w;
                    w->setEffectChangedHandler([this](const creative_suite::effects::EffectInstance& eff) {
                        upsertEffectNode(eff);
                    });
                    scroll->setWidget(w);
                    page = scroll;
                    syncMotionDockPages();
                }
                else page = new QWidget(pages);
                return page;
                };
                if (i == 0) {
                    pages->addWidget(build_page());
                } else {
                    // Cheap placeholder until the page's button is first clicked.
                    pages->addWidget(new QWidget(pages));
                    (*lazy_pages)[i] = std::move(build_page);
                }
            }
        }
        if (entry.align != ButtonAlign::Right) button_row->addStretch();
        content_layout->addLayout(button_row);
        if (has_pages) {
            // The pages scroll, so the stack may be much smaller than its pages;
            // without this the docks would demand the tallest page's height.
            pages->setMinimumSize(120, 80);
            pages->setObjectName(motion_dock ? "colorMotionEffectsPages"
                                 : keyframes_dock ? "colorKeyframesPages" : "colorSizingPages");
            page_buttons->setExclusive(true);
            page_buttons->button(0)->setChecked(true);
            connect(page_buttons, &QButtonGroup::idClicked, pages, [pages, lazy_pages](int id) {
                const auto pending = lazy_pages->find(id);
                if (pending != lazy_pages->end()) {
                    QWidget* real = pending->second();
                    lazy_pages->erase(pending);
                    QWidget* placeholder = pages->widget(id);
                    pages->insertWidget(id, real);
                    pages->removeWidget(placeholder);
                    delete placeholder;
                }
                pages->setCurrentIndex(id);
            });
            content_layout->addWidget(pages, 1);
        } else {
            content_layout->addStretch(1);
        }
        dock->setWidget(content);
        if (previous_dock == nullptr) {
            // The first child dock goes under the Timeline dock.
            dock_host->splitDockWidget(timeline_dock, dock, Qt::Vertical);
            first_child_dock = dock;
        } else {
            dock_host->splitDockWidget(previous_dock, dock, Qt::Horizontal);
        }
        child_dock_list.push_back(dock);
        previous_dock = dock;
    }
    dock_host_ = dock_host;
    viewer_dock_ = viewer_dock;
    timeline_dock_ = timeline_dock;
    first_child_dock_ = first_child_dock;
    // The three child docks start with equal widths.
    dock_host->resizeDocks({child_dock_list[0], child_dock_list[1], child_dock_list[2]},
        {100, 100, 100}, Qt::Horizontal);
    root->addWidget(dock_host, 1);
    auto* lower = new QHBoxLayout;
    controls_ = new QWidget(this);
    controls_->setObjectName("colorPrimaryControls");
    controls_->setMaximumWidth(480);
    auto* controls_outer = new QVBoxLayout(controls_);
    controls_outer->setContentsMargins(6, 6, 6, 6);
    controls_outer->setSpacing(6);
    primary_grade_mode_ = new QComboBox(controls_);
    primary_grade_mode_->setObjectName("colorPrimaryGradeMode");
    primary_grade_mode_->addItem(
        QCoreApplication::translate("ColorWorkspace", "Wheels"), QStringLiteral("wheels"));
    primary_grade_mode_->addItem(
        QCoreApplication::translate("ColorWorkspace", "Bars"), QStringLiteral("bars"));
    primary_grade_mode_->addItem(
        QCoreApplication::translate("ColorWorkspace", "Log"), QStringLiteral("log"));
    primary_grade_mode_->hide();
    controls_outer->addWidget(primary_grade_mode_);
    auto* controls_body = new QWidget(controls_);
    controls_layout_ = new QFormLayout(controls_body);
    controls_layout_->setFieldGrowthPolicy(QFormLayout::FieldsStayAtSizeHint);
    controls_outer->addWidget(controls_body, 1);
    auto* controls_scroll = new QScrollArea(this);
    controls_scroll->setObjectName("colorPrimaryControlsScroll");
    controls_scroll->setFrameShape(QFrame::NoFrame);
    controls_scroll->setWidgetResizable(true);
    controls_scroll->setWidget(controls_);
    lower->addWidget(controls_scroll, 2);
    auto* scope_panel = new QWidget(this);
    auto* scope_layout = new QVBoxLayout(scope_panel);
    scope_layout->setContentsMargins(0, 0, 0, 0);
    scope_mode_ = new QComboBox(scope_panel);
    scope_mode_->setObjectName("colorScopeMode");
    scope_mode_->addItem(QCoreApplication::translate("ColorWorkspace", "RGB waveform"), QStringLiteral("waveform"));
    scope_mode_->addItem(QCoreApplication::translate("ColorWorkspace", "RGB Parade"), QStringLiteral("parade"));
    scope_mode_->addItem(QCoreApplication::translate("ColorWorkspace", "Vectorscope"), QStringLiteral("vectorscope"));
    scope_mode_->addItem(QCoreApplication::translate("ColorWorkspace", "RGB Histogram"), QStringLiteral("histogram"));
    scope_layout->addWidget(scope_mode_);
    waveform_ = new QLabel(QCoreApplication::translate("ColorWorkspace", "No frame"), scope_panel);
    waveform_->setObjectName("colorWaveform");
    waveform_->setMinimumSize(320, 180);
    waveform_->setAlignment(Qt::AlignCenter);
    waveform_->setScaledContents(true);
    scope_layout->addWidget(waveform_, 1);
    lower->addWidget(scope_panel, 1);
    // Hidden for now: these controls and the scope will move into the child
    // docks above. The widgets stay alive so their wiring keeps working.
    controls_scroll->hide();
    scope_panel->hide();
    root->addLayout(lower, 0);

    connect(clips_, &QListWidget::currentRowChanged, this, [this](int row) {
        if (row < 0 || !clip_selected_handler_) return;
        clip_selected_handler_(clips_->item(row)->data(Qt::UserRole).toULongLong());
    });
    clips_->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(clips_, &QListWidget::customContextMenuRequested, this,
        [this](const QPoint& position) {
            auto* item = clips_->itemAt(position);
            if (item == nullptr) return;
            const auto clip_id = item->data(Qt::UserRole).toULongLong();
            if (clips_->currentItem() != item && clip_selected_handler_)
                clip_selected_handler_(clip_id);
            QMenu menu(clips_);
            auto* copy_grade = menu.addAction(
                QCoreApplication::translate("ColorWorkspace", "Copy Grade"));
            auto* apply_grade = menu.addAction(
                QCoreApplication::translate("ColorWorkspace", "Apply Grade"));
            apply_grade->setEnabled(can_apply_copied_grade_);
            connect(copy_grade, &QAction::triggered, this, [this, clip_id] {
                if (copy_grade_handler_) copy_grade_handler_(clip_id);
            });
            connect(apply_grade, &QAction::triggered, this, [this, clip_id] {
                if (apply_grade_handler_) apply_grade_handler_(clip_id);
            });
            menu.exec(clips_->viewport()->mapToGlobal(position));
        });
    connect(primary_grade_mode_, qOverload<int>(&QComboBox::currentIndexChanged),
        this, [this] { refreshControls(); });
    nodes_->setGraphChangedHandler([this](color::Graph graph) {
        submit(std::move(graph), nodes_->selectedNode());
    });
    nodes_->setEffectDropRequestedHandler([this](const QString& id,
                                                  const QPointF& position) {
        if (!active_ || selected_clip_ == 0 || !effects_changed_handler_ ||
            effects::actionFor(id, effects::Workspace::Color) !=
                effects::Action::VisualEffect) {
            return false;
        }
        auto graph = graph_;
        const auto node_id = color::addDisconnectedEffectNode(
            graph,
            creative_suite::effects::makeDefaultInstance(id.toStdString()),
            position.x(), position.y());
        if (!node_id) return false;
        submit(std::move(graph), *node_id);
        return true;
    });
    nodes_->setSelectionChangedHandler([this](color::NodeId id) {
        selected_node_ = id;
        active_color_input_request_id_ = 0;
        latest_curves_input_ = {};
        refreshControls();
        if (active_ && preview_) {
            if (auto* viewer = qobject_cast<PreviewWidget*>(preview_))
                requestCurvesInputFrame(viewer->currentPayload());
        }
    });
    connect(add, &QPushButton::clicked, this, [this] {
        if (!selected_clip_ || !selected_node_) return;
        auto graph = graph_;
        const auto node_id = graph.next_id;
        const auto effect = creative_suite::effects::makeDefaultInstance(
            node_kind_->currentData().toString().toStdString());
        if (color::insertEffectAfter(graph, *selected_node_, effect))
            submit(std::move(graph), node_id);
    });
    connect(add_branch_button_, &QPushButton::clicked, this, [this] {
        if (!selected_clip_ || !selected_node_) return;
        auto graph = graph_;
        const auto node_id = graph.next_id;
        const auto effect = creative_suite::effects::makeDefaultInstance(
            node_kind_->currentData().toString().toStdString());
        if (color::addParallelBranch(graph, *selected_node_, effect))
            submit(std::move(graph), node_id);
    });
    connect(toggle, &QPushButton::clicked, this, [this] {
        if (!selected_node_) return;
        auto graph = graph_;
        const auto* node = color::findNode(graph, *selected_node_);
        if (!node || !node->effect) return;
        const auto node_id = node->id;
        if (color::setEffectEnabled(graph, node_id, !node->effect->enabled))
            submit(std::move(graph), node_id);
    });
    connect(remove, &QPushButton::clicked, this, [this] {
        if (!selected_node_) return;
        auto graph = graph_;
        const auto removed = *selected_node_;
        const auto* node = color::findNode(graph, removed);
        const bool removed_node = node && (node->type == color::NodeType::Effect
            ? color::removeEffect(graph, removed)
            : node->type == color::NodeType::ParallelMixer &&
                color::removeParallelMixer(graph, removed));
        if (!removed_node) return;
        const auto input = std::find_if(graph.nodes.begin(), graph.nodes.end(),
            [](const color::Node& node) { return node.type == color::NodeType::Input; });
        const auto next_selection = input == graph.nodes.end()
            ? std::optional<color::NodeId>{}
            : std::optional<color::NodeId>{input->id};
        submit(std::move(graph), next_selection);
    });
    waveform_timer_ = new QTimer(this);
    waveform_timer_->setInterval(100);
    connect(waveform_timer_, &QTimer::timeout, this, [this] { scheduleWaveform(); });
    connect(scope_mode_, &QComboBox::currentTextChanged, this, [this] {
        ++waveform_generation_;
        waveform_pending_ = false;
        active_scope_request_id_ = 0;
        waveform_->setPixmap({});
        waveform_->setText(QCoreApplication::translate("ColorWorkspace", "No frame"));
        latest_scope_source_ = {};
        refreshMattePreview();
        if (active_) scheduleWaveform();
    });
    refreshNodes();
}

void ColorWorkspace::setPreviewWidget(QWidget* preview) {
    if (preview_ == preview) return;
    preview_ = preview;
    preview_widget_ = qobject_cast<PreviewWidget*>(preview_);
    if (preview_) preview_container_->layout()->addWidget(preview_);
    if (preview_widget_ != nullptr) {
        auto* overlay = new PowerWindowOverlay(preview_widget_);
        power_window_overlay_ = overlay;
        overlay->setHandlers(
            [this] { if (grade_edit_started_handler_) grade_edit_started_handler_(); },
            [this] { if (grade_edit_finished_handler_) grade_edit_finished_handler_(); },
            [this](color::Graph graph, color::NodeId node_id) {
                const auto* before = color::findNode(graph_, node_id);
                const auto* after = color::findNode(graph, node_id);
                const bool structure_changed = !before || !after ||
                    before->power_windows.size() != after->power_windows.size() ||
                    !std::equal(before->power_windows.begin(), before->power_windows.end(),
                        after->power_windows.begin(), after->power_windows.end(),
                        [](const auto& left, const auto& right) {
                            return left.id == right.id && left.kind == right.kind;
                        });
                if (before && after && after->power_windows.size() >
                    before->power_windows.size())
                    selected_power_window_ = after->power_windows.back().id;
                submit(std::move(graph), node_id, structure_changed);
            },
            [this](std::optional<color::PowerWindowId> id) {
                selected_power_window_ = id;
                refreshControls();
                refreshPowerWindowOverlay();
            },
            [this](color::PowerWindowId id, int direction) {
                requestPowerWindowTrack(id, direction);
            });
        connect(preview_widget_, &PreviewWidget::wipePositionDragged, this,
            [this](float fraction) {
                const QSignalBlocker blocker(comparison_wipe_slider_);
                comparison_wipe_slider_->setValue(int(std::lround(fraction * 100.0F)));
                applyPreviewComparison();
            });
        connect(preview_widget_, &PreviewWidget::comparisonUnavailable, this,
            [this](const QString&, qint64) {
                const QSignalBlocker blocker(comparison_mode_);
                comparison_mode_->setCurrentIndex(0);
                comparison_mode_->setEnabled(false);
                comparison_wipe_slider_->setEnabled(false);
                comparison_reference_label_->setText(
                    QCoreApplication::translate("ColorWorkspace", "Comparison unavailable"));
                applyPreviewComparison();
            });
        if (reference_source_ == ReferenceSource::Gallery)
            preview_widget_->setComparisonReferenceImage(reference_image_);
        else if (reference_source_ == ReferenceSource::GradeVersion)
            preview_widget_->setComparisonReferenceFrame(latest_grade_comparison_frame_);
        else {
            preview_widget_->setComparisonReferenceImage({});
            preview_widget_->setComparisonReferenceFrame({});
        }
        applyPreviewComparison();
        refreshPowerWindowOverlay();
    }
}

void ColorWorkspace::setEffectsCatalogWidget(QWidget* catalog) {
    if (effects_catalog_widget_ == catalog) return;
    if (effects_catalog_widget_ != nullptr) {
        effects_catalog_layout_->removeWidget(effects_catalog_widget_);
        effects_catalog_widget_->hide();
        effects_catalog_widget_->setParent(nullptr);
    }
    effects_catalog_widget_ = catalog;
    if (effects_catalog_widget_ != nullptr) {
        effects_catalog_layout_->addWidget(effects_catalog_widget_);
        effects_catalog_widget_->show();
    }
}

void ColorWorkspace::setEffectsPanelVisible(bool visible) {
    if (effects_panel_ == nullptr) return;
    const bool was_hidden = effects_panel_->isHidden();
    effects_panel_->setVisible(visible);
    if (!visible || !was_hidden || effects_panel_size_initialized_ ||
        upper_splitter_ == nullptr) {
        return;
    }
    const int total_width = upper_splitter_->width();
    if (total_width <= 0) return;
    const int effects_width = std::clamp(
        qRound(static_cast<double>(total_width) * 0.22), 260, 420);
    const int nodes_width = std::max(1, total_width - effects_width);
    upper_splitter_->setSizes({nodes_width, effects_width});
    effects_panel_size_initialized_ = true;
}

bool ColorWorkspace::effectsPanelVisible() const noexcept {
    return effects_panel_ != nullptr && !effects_panel_->isHidden();
}

QWidget* ColorWorkspace::takePreviewWidget() {
    auto* result = preview_;
    if (preview_widget_ != nullptr) {
        if (grade_comparison_request_active_ && grade_comparison_request_handler_)
            grade_comparison_request_handler_(std::nullopt);
        grade_comparison_request_active_ = false;
        latest_grade_comparison_frame_ = {};
        preview_widget_->setComparisonReferenceFrame({});
        preview_widget_->setComparison(creative_suite::composition::FrameComparisonMode::Off,
            float(comparison_wipe_slider_->value()) / 100.0F);
        disconnect(preview_widget_, &PreviewWidget::wipePositionDragged, this, nullptr);
        disconnect(preview_widget_, &PreviewWidget::comparisonUnavailable, this, nullptr);
    }
    if (result) preview_container_->layout()->removeWidget(result);
    preview_ = nullptr;
    preview_widget_ = nullptr;
    if (power_window_overlay_ != nullptr) power_window_overlay_->hide();
    return result;
}

void ColorWorkspace::setActive(bool active) {
    active_ = active;
    if (!active) cancelPowerWindowTracking();
    applyPreviewComparison();
    ++waveform_generation_;
    if (active) waveform_timer_->start();
    else {
        waveform_timer_->stop();
        waveform_pending_ = false;
        active_scope_request_id_ = 0;
        active_color_input_request_id_ = 0;
        waveform_->setPixmap({});
        waveform_->setText(QCoreApplication::translate("ColorWorkspace", "No frame"));
        latest_scope_source_ = {};
        latest_curves_input_ = {};
        refreshMattePreview();
    }
    refreshPowerWindowOverlay();
}

void ColorWorkspace::showEvent(QShowEvent* event) {
    QWidget::showEvent(event);
    if (dock_sizes_applied_) return;
    dock_sizes_applied_ = true;
    QTimer::singleShot(0, this, [this] { applyInitialDockSizes(); });
}

void ColorWorkspace::applyInitialDockSizes() {
    if (dock_host_ == nullptr || timeline_dock_ == nullptr || first_child_dock_ == nullptr ||
        viewer_dock_ == nullptr)
        return;
    // The bottom docks take about 62% of the height: the Timeline dock a fixed
    // 240 px and the three child docks the rest; the Viewer takes 45% of the width.
    const int bottom = std::clamp(qRound(dock_host_->height() * 0.62), 400, 720);
    dock_host_->resizeDocks({timeline_dock_, first_child_dock_},
        {240, std::max(160, bottom - 240)}, Qt::Vertical);
    dock_host_->resizeDocks({viewer_dock_}, {std::max(320, dock_host_->width() * 45 / 100)},
        Qt::Horizontal);
}

void ColorWorkspace::setTimelineFrameRate(int numerator, int denominator) {
    frame_rate_numerator_ = numerator;
    frame_rate_denominator_ = denominator;
    if (timeline_view_ != nullptr) timeline_view_->setFrameRate(numerator, denominator);
    updateViewerTimecodes();
}

void ColorWorkspace::setPlayheadFrame(qint64 frame) {
    playhead_frame_ = std::max<qint64>(0, frame);
    if (timeline_view_ != nullptr) timeline_view_->setPlayheadFrame(frame);
    if (keyframes_page_ && selected_clip_ != 0 && selected_clip_duration_frames_ > 0) {
        keyframes_page_->setPlayheadFrame(playhead_frame_);
    }
    updateViewerTimecodes();
}

void ColorWorkspace::updateViewerTimecodes() {
    if (viewer_big_timecode_ == nullptr) return;
    const QString timecode = formatFrameTimecode(
        playhead_frame_, frame_rate_numerator_, frame_rate_denominator_);
    viewer_big_timecode_->setText(timecode);
    if (viewer_top_timecode_ != nullptr)
        viewer_top_timecode_->setText(timecode + QStringLiteral(" \u2304"));
    if (viewer_scrub_ != nullptr) {
        const qint64 total = std::max<qint64>(1, timeline_total_frames_);
        viewer_scrub_->setValue(static_cast<int>(
            std::clamp<qint64>(playhead_frame_ * 1000 / total, 0, 1000)));
    }
}

void ColorWorkspace::setClips(std::vector<ClipItem> clips, timeline::ClipId selected,
    color::Graph graph) {
    clips_data_ = clips;
    const auto previous_selected_clip = selected_clip_;
    if (grade_comparison_reference_ && selected != grade_comparison_reference_->clip_id)
        clearGradeComparisonReference(true);
    if (selected_clip_ != selected || graph_ != graph) {
        cancelPowerWindowTracking();
        latest_scope_source_ = {};
        latest_curves_input_ = {};
        active_color_input_request_id_ = 0;
        refreshMattePreview();
    }
    const auto old_selected = selected_node_;
    const auto old_version_id = selected_clip_ == selected && grade_versions_->currentItem()
        ? grade_versions_->currentItem()->data(Qt::UserRole).toString() : QString{};
    selected_clip_ = selected;
    selected_clip_start_frame_ = 0;
    selected_clip_duration_frames_ = 0;
    const auto selected_clip_item = std::find_if(clips.begin(), clips.end(),
        [selected](const ClipItem& item) { return item.id == selected; });
    if (selected_clip_item != clips.end()) {
        selected_clip_start_frame_ = selected_clip_item->timeline_start_frame;
        selected_clip_duration_frames_ = selected_clip_item->duration_frames;
    }
    if (previous_selected_clip != selected) {
        cancelPowerWindowTracking();
        selected_power_window_.reset();
    }
    graph_ = color::validate(graph) ? std::move(graph) : color::makePassthroughGraph();
    selected_grade_versions_.clear();
    {
        const QSignalBlocker blocker(clips_);
        clips_->clear();
        int selected_row = -1;
        for (const auto& clip : clips) {
            auto* item = new QListWidgetItem(clip.name, clips_);
            if (!clip.thumbnail.isNull()) item->setIcon(QIcon(QPixmap::fromImage(clip.thumbnail)));
            item->setSizeHint(QSize(kClipTileWidth, kClipTileHeight));
            item->setData(kClipTimecodeRole, formatFrameTimecode(clip.timeline_start_frame,
                frame_rate_numerator_, frame_rate_denominator_));
            item->setData(kClipTrackRole, QStringLiteral("V%1").arg(clip.track_number));
            item->setData(Qt::UserRole, QVariant::fromValue<qulonglong>(clip.id));
            if (clip.id == selected) {
                selected_row = clips_->count() - 1;
                selected_grade_versions_ = clip.grade_versions;
            }
        }
        clips_->setCurrentRow(selected_row);
    }
    {
        std::vector<ColorTimelineView::Clip> timeline_clips;
        timeline_clips.reserve(clips.size());
        for (const auto& clip : clips) {
            timeline_clips.push_back({clip.id, clip.name, clip.track_number,
                clip.timeline_start_frame, clip.duration_frames});
        }
        timeline_view_->setFrameRate(frame_rate_numerator_, frame_rate_denominator_);
        // Viewer title and position-bar range follow the clips.
        timeline_total_frames_ = 0;
        QString title = QCoreApplication::translate("ColorWorkspace", "No clip");
        for (const auto& clip : timeline_clips) {
            timeline_total_frames_ = std::max(timeline_total_frames_,
                clip.start_frame + clip.duration_frames);
            if (clip.id == selected) title = clip.name;
        }
        if (viewer_title_ != nullptr) viewer_title_->setText(title);
        timeline_view_->setClips(std::move(timeline_clips), selected);
        updateViewerTimecodes();
    }
    {
        const QSignalBlocker blocker(grade_versions_);
        grade_versions_->clear();
        int selected_row = -1;
        for (const auto& version : selected_grade_versions_) {
            auto* item = new QListWidgetItem(
                QString::fromUtf8(version.name.data(),
                    static_cast<qsizetype>(version.name.size())), grade_versions_);
            item->setData(Qt::UserRole, QString::fromUtf8(version.id.data(),
                static_cast<qsizetype>(version.id.size())));
            if (item->data(Qt::UserRole).toString() == old_version_id)
                selected_row = grade_versions_->count() - 1;
        }
        if (selected_row >= 0) grade_versions_->setCurrentRow(selected_row);
    }
    save_grade_version_button_->setEnabled(selected_clip_ != 0 && color::validate(graph_));
    const bool has_version = grade_versions_->currentRow() >= 0;
    apply_grade_version_button_->setEnabled(has_version);
    compare_grade_version_button_->setEnabled(has_version);
    rename_grade_version_button_->setEnabled(has_version);
    remove_grade_version_button_->setEnabled(has_version);
    if (grade_comparison_reference_ && previous_selected_clip == selected) {
        const auto active_version = std::find_if(selected_grade_versions_.begin(),
            selected_grade_versions_.end(), [this](const auto& version) {
                return version.id == grade_comparison_reference_->version_id;
            });
        if (active_version == selected_grade_versions_.end()) {
            clearGradeComparisonReference(true);
        } else {
            const bool graph_changed = grade_comparison_reference_->graph != active_version->graph;
            grade_comparison_reference_->graph = active_version->graph;
            grade_comparison_reference_->version_id = active_version->id;
            const auto name = QString::fromUtf8(active_version->name.data(),
                static_cast<qsizetype>(active_version->name.size()));
            comparison_reference_label_->setText(
                QCoreApplication::translate("ColorWorkspace", "Reference: %1").arg(name));
            if (graph_changed && grade_comparison_request_active_) {
                if (grade_comparison_request_handler_)
                    grade_comparison_request_handler_(std::nullopt);
                grade_comparison_request_active_ = false;
                latest_grade_comparison_frame_ = {};
            }
        }
    }
    refreshNodes(old_selected);
    applyPreviewComparison();
    refreshPowerWindowOverlay();
}

void ColorWorkspace::setClipSelectedHandler(std::function<void(timeline::ClipId)> handler) {
    clip_selected_handler_ = std::move(handler);
}

void ColorWorkspace::setEffectsChangedHandler(std::function<void(timeline::ClipId,
    color::Graph)> handler) {
    effects_changed_handler_ = std::move(handler);
}

void ColorWorkspace::setCopyGradeHandler(std::function<void(timeline::ClipId)> handler) {
    copy_grade_handler_ = std::move(handler);
}

void ColorWorkspace::setApplyGradeHandler(std::function<void(timeline::ClipId)> handler) {
    apply_grade_handler_ = std::move(handler);
}

void ColorWorkspace::setGradeVersionsChangedHandler(std::function<void(timeline::ClipId,
    std::vector<timeline::ColorGradeVersion>)> handler) {
    grade_versions_changed_handler_ = std::move(handler);
}

void ColorWorkspace::setCanApplyCopiedGrade(bool available) {
    can_apply_copied_grade_ = available;
}

void ColorWorkspace::setGradeEditBatchHandlers(std::function<void()> started,
    std::function<void()> finished) {
    grade_edit_started_handler_ = std::move(started);
    grade_edit_finished_handler_ = std::move(finished);
}

void ColorWorkspace::setPlaybackHandler(std::function<void(playback::PlaybackCommand)> handler) {
    playback_handler_ = std::move(handler);
}

void ColorWorkspace::setSeekFrameHandler(std::function<void(qint64)> handler) {
    seek_frame_handler_ = std::move(handler);
}

void ColorWorkspace::setScopeFrameRequestHandler(
    std::function<void(quint64, qint64, quint64, quint64)> handler) {
    scope_frame_request_handler_ = std::move(handler);
}

void ColorWorkspace::setColorInputFrameRequestHandler(
    std::function<void(quint64, timeline::ClipId, color::NodeId, qint64,
        quint64, quint64, quint64, color::Graph)> handler) {
    color_input_frame_request_handler_ = std::move(handler);
}

void ColorWorkspace::setPowerWindowTrackRequestHandler(std::function<void(quint64,
    timeline::ClipId, color::NodeId, color::PowerWindowId, qint64, int,
    quint64, quint64, quint64, color::Graph,
    std::shared_ptr<std::atomic_bool>)> handler) {
    power_window_track_request_handler_ = std::move(handler);
}

void ColorWorkspace::setProjectGeneration(quint64 generation) noexcept {
    if (project_generation_ == generation) return;
    cancelPowerWindowTracking();
    project_generation_ = generation;
}

void ColorWorkspace::requestPowerWindowTrack(color::PowerWindowId window_id,
    int direction) {
    if (!active_ || selected_clip_ == 0 || !selected_node_ ||
        !power_window_track_request_handler_ || !preview_widget_ ||
        (direction != 1 && direction != -1)) return;
    const auto* node = color::findNode(graph_, *selected_node_);
    if (!node || (node->type != color::NodeType::Effect &&
        node->type != color::NodeType::Curves) ||
        std::none_of(node->power_windows.begin(), node->power_windows.end(),
            [window_id](const auto& item) { return item.id == window_id; })) return;
    const auto payload = preview_widget_->currentPayload();
    if (!payload.valid() || payload.timeline_frame < selected_clip_start_frame_ ||
        (selected_clip_duration_frames_ > 0 && payload.timeline_frame >=
            selected_clip_start_frame_ + selected_clip_duration_frames_)) {
        if (power_window_status_)
            power_window_status_->setText(QCoreApplication::translate(
                "ColorWorkspace", "Move the playhead into the selected clip to track."));
        return;
    }
    cancelPowerWindowTracking();
    if (next_power_window_request_id_ == 0) ++next_power_window_request_id_;
    const auto request_id = next_power_window_request_id_++;
    active_power_window_request_id_ = request_id;
    power_window_cancel_flag_ = std::make_shared<std::atomic_bool>(false);
    selected_power_window_ = window_id;
    const auto total = selected_clip_duration_frames_ > 0
        ? selected_clip_duration_frames_ : 1;
    power_window_progress_ = new QProgressDialog(
        QCoreApplication::translate("ColorWorkspace", "Tracking Power Window…"),
        QCoreApplication::translate("ColorWorkspace", "Cancel"), 0,
        static_cast<int>(std::min<qint64>(total, std::numeric_limits<int>::max())), this);
    power_window_progress_->setObjectName("colorPowerWindowTrackingProgress");
    power_window_progress_->setWindowTitle(
        QCoreApplication::translate("ColorWorkspace", "Power Window Tracker"));
    power_window_progress_->setWindowModality(Qt::NonModal);
    power_window_progress_->setMinimumDuration(0);
    power_window_progress_->setAutoClose(false);
    power_window_progress_->setAutoReset(false);
    connect(power_window_progress_, &QProgressDialog::canceled, this, [this] {
        if (power_window_cancel_flag_)
            power_window_cancel_flag_->store(true, std::memory_order_release);
        if (power_window_progress_)
            power_window_progress_->setLabelText(QCoreApplication::translate(
                "ColorWorkspace", "Cancelling Power Window tracking…"));
    });
    power_window_progress_->show();
    if (power_window_status_)
        power_window_status_->setText(QCoreApplication::translate(
            "ColorWorkspace", "Tracking in progress…"));
    power_window_track_request_handler_(request_id, selected_clip_, *selected_node_,
        window_id, payload.timeline_frame, direction, project_generation_,
        payload.composition_revision, payload.playback_generation, graph_,
        power_window_cancel_flag_);
}

void ColorWorkspace::cancelPowerWindowTracking() {
    if (power_window_cancel_flag_)
        power_window_cancel_flag_->store(true, std::memory_order_release);
    active_power_window_request_id_ = 0;
    power_window_cancel_flag_.reset();
    if (power_window_progress_ != nullptr) {
        power_window_progress_->close();
        power_window_progress_->deleteLater();
        power_window_progress_ = nullptr;
    }
}

void ColorWorkspace::acceptPowerWindowTrackProgress(quint64 request_id,
    qint64 completed_frames, qint64 total_frames) {
    if (request_id == 0 || request_id != active_power_window_request_id_ ||
        power_window_progress_ == nullptr) return;
    const auto maximum = static_cast<int>(std::clamp<qint64>(
        total_frames, 1, std::numeric_limits<int>::max()));
    const auto value = static_cast<int>(std::clamp<qint64>(
        completed_frames, 0, maximum));
    power_window_progress_->setRange(0, maximum);
    power_window_progress_->setValue(value);
}

void ColorWorkspace::acceptPowerWindowTrack(quint64 request_id,
    quint64 project_generation, timeline::ClipId clip_id,
    color::NodeId node_id, color::PowerWindowId window_id,
    qint64 timeline_frame,
    quint64 composition_revision, quint64 playback_generation,
    color::Graph original_graph, color::Graph tracked_graph,
    qint64 stop_frame, bool reached_end, double confidence,
    bool canceled, const QString& error) {
    if (request_id == 0 || request_id != active_power_window_request_id_) return;
    if (power_window_progress_ != nullptr) {
        power_window_progress_->close();
        power_window_progress_->deleteLater();
        power_window_progress_ = nullptr;
    }
    active_power_window_request_id_ = 0;
    power_window_cancel_flag_.reset();
    if (canceled || !active_ || project_generation != project_generation_) return;
    const auto current_payload = preview_widget_ != nullptr
        ? preview_widget_->currentPayload() : rendering::PreviewFramePayload{};
    const bool current_request = clip_id == selected_clip_ && selected_node_ &&
        node_id == *selected_node_ && selected_power_window_ == window_id &&
        graph_ == original_graph && color::validate(tracked_graph) &&
        current_payload.valid() &&
        current_payload.timeline_frame == timeline_frame &&
        current_payload.composition_revision == composition_revision &&
        current_payload.playback_generation == playback_generation;
    if (!current_request) {
        if (power_window_status_)
            power_window_status_->setText(QCoreApplication::translate(
                "ColorWorkspace", "Tracking result discarded because the grade or Viewer frame changed."));
        return;
    }
    const auto* tracked_node = color::findNode(tracked_graph, node_id);
    if (!tracked_node || std::none_of(tracked_node->power_windows.begin(),
        tracked_node->power_windows.end(), [window_id](const auto& item) {
            return item.id == window_id;
        })) return;
    if (tracked_graph != graph_) {
        if (grade_edit_started_handler_) grade_edit_started_handler_();
        submit(std::move(tracked_graph), node_id, false);
        if (grade_edit_finished_handler_) grade_edit_finished_handler_();
    }
    power_window_status_node_ = node_id;
    power_window_stop_frame_ = stop_frame;
    power_window_confidence_ = std::clamp(confidence, 0.0, 1.0);
    if (power_window_status_) {
        const auto frame_text = QString::number(stop_frame + 1);
        if (reached_end) {
            power_window_status_->setText(QCoreApplication::translate(
                "ColorWorkspace", "Tracking reached the clip boundary (confidence %1%).")
                .arg(qRound(power_window_confidence_ * 100.0)));
        } else {
            power_window_status_->setText(QCoreApplication::translate(
                "ColorWorkspace", "Tracking stopped at clip frame %1 (confidence %2%).")
                .arg(frame_text).arg(qRound(power_window_confidence_ * 100.0)));
        }
        if (!error.isEmpty() && !reached_end)
            power_window_status_->setToolTip(error);
        else
            power_window_status_->setToolTip({});
    }
    refreshPowerWindowOverlay();
}

void ColorWorkspace::refreshPowerWindowOverlay() {
    auto* overlay = dynamic_cast<PowerWindowOverlay*>(power_window_overlay_);
    if (!overlay) return;
    const auto payload = preview_widget_ ? preview_widget_->currentPayload()
        : rendering::PreviewFramePayload{};
    const auto local_frame = payload.timeline_frame - selected_clip_start_frame_;
    overlay->setState(payload, graph_, selected_node_, local_frame,
        active_ && selected_clip_ != 0 && local_frame >= 0 &&
        (selected_clip_duration_frames_ <= 0 ||
            local_frame < selected_clip_duration_frames_));
    overlay->setSelected(selected_power_window_);
}

void ColorWorkspace::setGradeComparisonRequestHandler(
    std::function<void(std::optional<playback::PlaybackColorGradeComparisonRequest>)> handler) {
    grade_comparison_request_handler_ = std::move(handler);
    applyPreviewComparison();
}

void ColorWorkspace::acceptScopeFrame(quint64 request_id, playback::VideoFramePtr frame,
    qint64 timeline_frame, quint64 composition_revision, quint64 playback_generation) {
    if (!active_ || !waveform_pending_ || request_id != active_scope_request_id_) return;
    if (timeline_frame != active_scope_identity_.timeline_frame ||
        composition_revision != active_scope_identity_.composition_revision ||
        playback_generation != active_scope_identity_.playback_generation) {
        waveform_pending_ = false;
        latest_scope_source_ = {};
        refreshMattePreview();
        return;
    }
    if (!frame) {
        waveform_pending_ = false;
        waveform_->setPixmap({});
        waveform_->setText(QCoreApplication::translate("ColorWorkspace", "No frame"));
        latest_scope_source_ = {};
        refreshMattePreview();
        return;
    }
    renderScopeFrame(active_scope_identity_, std::move(frame), request_id);
}

void ColorWorkspace::acceptColorInputFrame(quint64 request_id,
    timeline::ClipId clip_id, color::NodeId node_id,
    playback::VideoFramePtr frame, qint64 timeline_frame,
    quint64 delivery_epoch, quint64 composition_revision,
    quint64 playback_generation) {
    if (!active_ || request_id != active_color_input_request_id_ ||
        clip_id != selected_clip_ || !selected_node_ || node_id != *selected_node_)
        return;
    active_color_input_request_id_ = 0;
    auto* viewer = qobject_cast<PreviewWidget*>(preview_);
    if (!viewer || !frame || frame->width <= 0 || frame->height <= 0 ||
        frame->stride < frame->width * 4 ||
        frame->rgba_pixels.size() < static_cast<std::size_t>(frame->stride) * frame->height) {
        latest_curves_input_ = {};
        refreshMattePreview();
        return;
    }
    const auto current = viewer->currentPayload();
    if (!current.valid() || current.timeline_frame != timeline_frame ||
        current.composition_revision != composition_revision ||
        current.playback_generation != playback_generation ||
        current.delivery_epoch != delivery_epoch ||
        current.delivery_epoch != active_color_input_identity_.delivery_epoch ||
        current.timeline_frame != active_color_input_identity_.timeline_frame ||
        current.composition_revision != active_color_input_identity_.composition_revision ||
        current.playback_generation != active_color_input_identity_.playback_generation) {
        latest_curves_input_ = {};
        refreshMattePreview();
        return;
    }
    QImage source(frame->rgba_pixels.data(), frame->width, frame->height,
        frame->stride, QImage::Format_RGBA8888);
    latest_curves_input_ = source.isNull() ? QImage{} :
        source.scaled(256, 144, Qt::IgnoreAspectRatio,
            Qt::FastTransformation).convertToFormat(QImage::Format_RGB32);
    refreshMattePreview();
}

void ColorWorkspace::acceptGradeComparisonFrame(quint64 request_id,
    quint64 project_generation, timeline::ClipId clip_id,
    const std::string& version_id, rendering::PreviewFramePayload frame) {
    if (!grade_comparison_request_active_ || !grade_comparison_reference_ ||
        request_id == 0 || request_id != grade_comparison_reference_->request_id ||
        project_generation != gallery_project_generation_ ||
        clip_id != grade_comparison_reference_->clip_id ||
        version_id != grade_comparison_reference_->version_id ||
        reference_source_ != ReferenceSource::GradeVersion || !active_ ||
        comparison_mode_->currentData().toInt() ==
            int(creative_suite::composition::FrameComparisonMode::Off)) return;
    if (latest_grade_comparison_frame_.valid() && frame.valid() &&
        latest_grade_comparison_frame_.delivery_epoch == frame.delivery_epoch &&
        latest_grade_comparison_frame_.composition_revision == frame.composition_revision &&
        latest_grade_comparison_frame_.playback_generation == frame.playback_generation &&
        latest_grade_comparison_frame_.timeline_frame > frame.timeline_frame) return;
    latest_grade_comparison_frame_ = std::move(frame);
    if (preview_widget_ != nullptr)
        preview_widget_->setComparisonReferenceFrame(latest_grade_comparison_frame_);
}

void ColorWorkspace::setGalleryStills(std::vector<StillItem> stills,
    quint64 project_generation) {
    const bool project_changed = gallery_project_generation_ != project_generation;
    const auto selected_id = !project_changed && stills_->currentItem()
        ? stills_->currentItem()->data(Qt::UserRole).toString() : QString{};
    gallery_project_generation_ = project_generation;
    int selected_row = -1;
    {
        const QSignalBlocker blocker(stills_);
        stills_->clear();
        for (const auto& still : stills) {
            auto* item = new QListWidgetItem(still.available
                ? still.name
                : QCoreApplication::translate("ColorWorkspace", "%1 (Unavailable)").arg(still.name),
                stills_);
            item->setData(Qt::UserRole, still.id);
            item->setData(Qt::UserRole + 1, still.available);
            item->setData(Qt::UserRole + 2, still.name);
            item->setToolTip(still.available
                ? QCoreApplication::translate("ColorWorkspace", "%1 · Frame %2").arg(still.source).arg(still.frame)
                : QCoreApplication::translate("ColorWorkspace", "Still image unavailable · %1 · Frame %2").arg(still.source).arg(still.frame));
            if (!still.thumbnail.isNull()) item->setIcon(QIcon(QPixmap::fromImage(still.thumbnail)));
            if (!still.available) item->setForeground(palette().brush(QPalette::Disabled, QPalette::Text));
            item->setSizeHint(QSize(128, 92));
            if (still.id == selected_id) selected_row = stills_->count() - 1;
        }
        if (selected_row >= 0) stills_->setCurrentRow(selected_row);
    }
    if (project_changed) {
        clearGradeComparisonReference(true);
        clearGalleryReference(true);
    }
    if (reference_source_ != ReferenceSource::GradeVersion)
        handleGallerySelectionChanged();
}

void ColorWorkspace::setGalleryReferenceRequestHandler(
    std::function<void(quint64, const QString&)> handler) {
    gallery_reference_request_handler_ = std::move(handler);
}

void ColorWorkspace::acceptGalleryReferenceImage(quint64 request_id,
    const QString& still_id, QImage image) {
    if (request_id == 0 || request_id != active_gallery_reference_request_id_ ||
        still_id != reference_still_id_ || reference_source_ != ReferenceSource::Gallery) return;
    active_gallery_reference_request_id_ = 0;
    if (image.isNull()) {
        reference_image_ = {};
        if (preview_widget_ != nullptr) preview_widget_->setComparisonReferenceImage({});
        const QSignalBlocker blocker(comparison_mode_);
        comparison_mode_->setCurrentIndex(0);
        comparison_mode_->setEnabled(false);
        comparison_wipe_slider_->setEnabled(false);
        comparison_reference_label_->setText(
            QCoreApplication::translate("ColorWorkspace", "Reference unavailable"));
        applyPreviewComparison();
        return;
    }
    reference_image_ = image.convertToFormat(QImage::Format_RGBA8888);
    comparison_mode_->setEnabled(true);
    comparison_reference_label_->setText(
        QCoreApplication::translate("ColorWorkspace", "Reference: %1")
            .arg(reference_still_name_));
    if (preview_widget_ != nullptr)
        preview_widget_->setComparisonReferenceImage(reference_image_);
    applyPreviewComparison();
}

void ColorWorkspace::handleGallerySelectionChanged() {
    const auto* item = stills_->currentItem();
    if (item == nullptr) {
        if (reference_source_ == ReferenceSource::Gallery || !reference_still_id_.isEmpty())
            clearGalleryReference(true);
        return;
    }
    if (reference_source_ != ReferenceSource::Gallery) {
        clearGradeComparisonReference(false);
        reference_source_ = ReferenceSource::Gallery;
        active_gallery_reference_request_id_ = 0;
        if (preview_widget_ != nullptr) {
            preview_widget_->setComparisonReferenceFrame({});
            preview_widget_->setComparisonReferenceImage({});
        }
    }
    const QString id = item->data(Qt::UserRole).toString();
    const QString name = item->data(Qt::UserRole + 2).toString();
    const bool available = item->data(Qt::UserRole + 1).toBool();
    if (!available) {
        active_gallery_reference_request_id_ = 0;
        reference_still_id_ = id;
        reference_still_name_ = name;
        reference_image_ = {};
        if (preview_widget_ != nullptr) {
            preview_widget_->setComparisonReferenceImage({});
            preview_widget_->setComparisonReferenceFrame({});
            preview_widget_->setComparison(
                creative_suite::composition::FrameComparisonMode::Off, 0.5F);
        }
        {
            const QSignalBlocker blocker(comparison_mode_);
            comparison_mode_->setCurrentIndex(0);
        }
        comparison_mode_->setEnabled(false);
        comparison_wipe_slider_->setEnabled(false);
        comparison_reference_label_->setText(
            QCoreApplication::translate("ColorWorkspace", "Reference unavailable: %1").arg(name));
        return;
    }
    if (id == reference_still_id_ && (!reference_image_.isNull() ||
        active_gallery_reference_request_id_ != 0)) {
        reference_still_name_ = name;
        if (!reference_image_.isNull()) {
            comparison_reference_label_->setText(
                QCoreApplication::translate("ColorWorkspace", "Reference: %1").arg(name));
            comparison_mode_->setEnabled(true);
            if (preview_widget_ != nullptr)
                preview_widget_->setComparisonReferenceImage(reference_image_);
        }
        applyPreviewComparison();
        return;
    }
    reference_still_id_ = id;
    reference_still_name_ = name;
    reference_image_ = {};
    active_gallery_reference_request_id_ = next_gallery_reference_request_id_++;
    if (next_gallery_reference_request_id_ == 0) next_gallery_reference_request_id_ = 1;
    if (active_gallery_reference_request_id_ == 0)
        active_gallery_reference_request_id_ = next_gallery_reference_request_id_++;
    if (preview_widget_ != nullptr) preview_widget_->setComparisonReferenceImage({});
    if (preview_widget_ != nullptr) preview_widget_->setComparisonReferenceFrame({});
    comparison_mode_->setEnabled(false);
    comparison_wipe_slider_->setEnabled(false);
    comparison_reference_label_->setText(
        QCoreApplication::translate("ColorWorkspace", "Loading reference: %1").arg(name));
    applyPreviewComparison();
    if (gallery_reference_request_handler_) {
        gallery_reference_request_handler_(active_gallery_reference_request_id_, id);
    } else {
        acceptGalleryReferenceImage(active_gallery_reference_request_id_, id, {});
    }
}

void ColorWorkspace::clearGalleryReference(bool reset_mode) {
    active_gallery_reference_request_id_ = 0;
    reference_still_id_.clear();
    reference_still_name_.clear();
    reference_image_ = {};
    if (reference_source_ == ReferenceSource::Gallery)
        reference_source_ = ReferenceSource::None;
    if (preview_widget_ != nullptr) {
        preview_widget_->setComparisonReferenceImage({});
        preview_widget_->setComparisonReferenceFrame({});
        preview_widget_->setComparison(creative_suite::composition::FrameComparisonMode::Off,
            float(comparison_wipe_slider_->value()) / 100.0F);
    }
    if (reset_mode) {
        const QSignalBlocker blocker(comparison_mode_);
        comparison_mode_->setCurrentIndex(0);
    }
    comparison_mode_->setEnabled(false);
    comparison_wipe_slider_->setEnabled(false);
    comparison_reference_label_->setText(
        QCoreApplication::translate("ColorWorkspace", "No comparison reference selected"));
}

void ColorWorkspace::applyPreviewComparison() {
    const auto mode = static_cast<creative_suite::composition::FrameComparisonMode>(
        comparison_mode_->currentData().toInt());
    const float fraction = float(comparison_wipe_slider_->value()) / 100.0F;
    const bool gallery_reference = reference_source_ == ReferenceSource::Gallery &&
        !reference_image_.isNull();
    const bool grade_reference = reference_source_ == ReferenceSource::GradeVersion &&
        grade_comparison_reference_.has_value();
    const bool has_reference = gallery_reference || grade_reference;
    const bool visible = active_ && has_reference &&
        mode != creative_suite::composition::FrameComparisonMode::Off;
    comparison_mode_->setEnabled(has_reference);
    comparison_wipe_slider_->setEnabled(visible &&
        mode == creative_suite::composition::FrameComparisonMode::Wipe);

    if (grade_reference) {
        if (visible && !grade_comparison_request_active_) {
            auto& request = *grade_comparison_reference_;
            request.request_id = next_grade_comparison_request_id_++;
            if (next_grade_comparison_request_id_ == 0)
                next_grade_comparison_request_id_ = 1;
            if (request.request_id == 0) request.request_id = next_grade_comparison_request_id_++;
            grade_comparison_request_active_ = true;
            latest_grade_comparison_frame_ = {};
            if (preview_widget_ != nullptr)
                preview_widget_->setComparisonReferenceFrame({});
            if (grade_comparison_request_handler_)
                grade_comparison_request_handler_(request);
        } else if (!visible && grade_comparison_request_active_) {
            grade_comparison_request_active_ = false;
            latest_grade_comparison_frame_ = {};
            if (grade_comparison_request_handler_)
                grade_comparison_request_handler_(std::nullopt);
        }
        if (preview_widget_ != nullptr) {
            if (!visible)
                preview_widget_->setComparisonReferenceFrame({});
        }
    } else if (grade_comparison_request_active_) {
        grade_comparison_request_active_ = false;
        latest_grade_comparison_frame_ = {};
        if (grade_comparison_request_handler_)
            grade_comparison_request_handler_(std::nullopt);
        if (preview_widget_ != nullptr)
            preview_widget_->setComparisonReferenceFrame({});
    }
    if (preview_widget_ != nullptr)
        preview_widget_->setComparison(visible ? mode :
            creative_suite::composition::FrameComparisonMode::Off, fraction);
}

void ColorWorkspace::compareSelectedGradeVersion() {
    const auto* item = grade_versions_->currentItem();
    if (item == nullptr || selected_clip_ == 0) return;
    const auto id = item->data(Qt::UserRole).toString().toUtf8().toStdString();
    const auto version = std::find_if(selected_grade_versions_.begin(),
        selected_grade_versions_.end(), [&id](const timeline::ColorGradeVersion& entry) {
            return entry.id == id;
        });
    if (version == selected_grade_versions_.end()) return;

    if (grade_comparison_request_active_ && grade_comparison_request_handler_)
        grade_comparison_request_handler_(std::nullopt);
    grade_comparison_request_active_ = false;
    active_gallery_reference_request_id_ = 0;
    reference_image_ = {};
    reference_source_ = ReferenceSource::GradeVersion;
    grade_comparison_reference_ = playback::PlaybackColorGradeComparisonRequest{};
    grade_comparison_reference_->clip_id = selected_clip_;
    grade_comparison_reference_->version_id = version->id;
    grade_comparison_reference_->graph = version->graph;
    grade_comparison_reference_->project_generation = gallery_project_generation_;
    latest_grade_comparison_frame_ = {};
    if (preview_widget_ != nullptr) {
        preview_widget_->setComparisonReferenceImage({});
        preview_widget_->setComparisonReferenceFrame({});
    }
    comparison_reference_label_->setText(
        QCoreApplication::translate("ColorWorkspace", "Reference: %1")
            .arg(QString::fromUtf8(version->name.data(),
                static_cast<qsizetype>(version->name.size()))));
    comparison_mode_->setEnabled(true);
    if (comparison_mode_->currentData().toInt() ==
        int(creative_suite::composition::FrameComparisonMode::Off)) {
        const QSignalBlocker blocker(comparison_mode_);
        comparison_mode_->setCurrentIndex(1);
    }
    applyPreviewComparison();
}

void ColorWorkspace::clearGradeComparisonReference(bool reset_mode) {
    const bool was_grade_source = reference_source_ == ReferenceSource::GradeVersion;
    if (grade_comparison_request_active_ && grade_comparison_request_handler_)
        grade_comparison_request_handler_(std::nullopt);
    grade_comparison_request_active_ = false;
    grade_comparison_reference_.reset();
    latest_grade_comparison_frame_ = {};
    if (was_grade_source) reference_source_ = ReferenceSource::None;
    if (preview_widget_ != nullptr)
        preview_widget_->setComparisonReferenceFrame({});
    if (reset_mode) {
        const QSignalBlocker blocker(comparison_mode_);
        comparison_mode_->setCurrentIndex(0);
    }
    if (was_grade_source) {
        comparison_reference_label_->setText(
            QCoreApplication::translate("ColorWorkspace", "No comparison reference selected"));
    }
}

void ColorWorkspace::setCapturePending(bool pending) {
    capture_still_button_->setEnabled(!pending);
}

void ColorWorkspace::setCaptureStillHandler(std::function<void()> handler) {
    capture_still_handler_ = std::move(handler);
}

void ColorWorkspace::setRenameStillHandler(
    std::function<void(const QString&, const QString&)> handler) {
    rename_still_handler_ = std::move(handler);
}

void ColorWorkspace::setRemoveStillHandler(std::function<void(const QString&)> handler) {
    remove_still_handler_ = std::move(handler);
}

void ColorWorkspace::renameSelectedStill() {
    const auto* item = stills_->currentItem();
    if (!item || !rename_still_handler_) return;
    bool accepted = false;
    const auto name = QInputDialog::getText(this,
        QCoreApplication::translate("ColorWorkspace", "Rename still"),
        QCoreApplication::translate("ColorWorkspace", "Name"),
        QLineEdit::Normal, item->text(), &accepted).trimmed();
    if (accepted && !name.isEmpty())
        rename_still_handler_(item->data(Qt::UserRole).toString(), name);
}

void ColorWorkspace::saveGradeVersion() {
    if (selected_clip_ == 0 || !grade_versions_changed_handler_ ||
        !color::validate(graph_)) return;
    const auto name_exists = [this](const QString& candidate) {
        const auto utf8 = candidate.toUtf8().toStdString();
        return std::any_of(selected_grade_versions_.begin(), selected_grade_versions_.end(),
            [&utf8](const timeline::ColorGradeVersion& version) {
                return version.name == utf8;
            });
    };
    std::size_t next_number = 1;
    QString default_name;
    do {
        default_name = QCoreApplication::translate("ColorWorkspace", "Version %1")
            .arg(static_cast<qulonglong>(next_number++));
    } while (name_exists(default_name));
    bool accepted = false;
    const auto name = QInputDialog::getText(this,
        QCoreApplication::translate("ColorWorkspace", "Save Grade Version"),
        QCoreApplication::translate("ColorWorkspace", "Name"),
        QLineEdit::Normal, default_name, &accepted).trimmed();
    if (!accepted) return;
    if (name.isEmpty() || name_exists(name)) {
        QMessageBox::warning(this,
            QCoreApplication::translate("ColorWorkspace", "Invalid Grade Version Name"),
            QCoreApplication::translate("ColorWorkspace",
                "Version names must be non-empty and unique for this clip."));
        return;
    }
    auto versions = selected_grade_versions_;
    const auto id = QUuid::createUuid().toString(QUuid::WithoutBraces).toUtf8();
    versions.push_back({
        std::string(id.constData(), static_cast<std::size_t>(id.size())),
        name.toUtf8().toStdString(), graph_});
    grade_versions_changed_handler_(selected_clip_, std::move(versions));
}

void ColorWorkspace::applySelectedGradeVersion() {
    const auto* item = grade_versions_->currentItem();
    if (!item || selected_clip_ == 0 || !effects_changed_handler_) return;
    const auto id = item->data(Qt::UserRole).toString().toUtf8().toStdString();
    const auto version = std::find_if(selected_grade_versions_.begin(),
        selected_grade_versions_.end(), [&id](const timeline::ColorGradeVersion& entry) {
            return entry.id == id;
        });
    if (version != selected_grade_versions_.end())
        effects_changed_handler_(selected_clip_, version->graph);
}

void ColorWorkspace::renameSelectedGradeVersion() {
    const auto* item = grade_versions_->currentItem();
    if (!item || selected_clip_ == 0 || !grade_versions_changed_handler_) return;
    const auto id = item->data(Qt::UserRole).toString().toUtf8().toStdString();
    const auto current = std::find_if(selected_grade_versions_.begin(),
        selected_grade_versions_.end(), [&id](const timeline::ColorGradeVersion& entry) {
            return entry.id == id;
        });
    if (current == selected_grade_versions_.end()) return;
    bool accepted = false;
    const auto name = QInputDialog::getText(this,
        QCoreApplication::translate("ColorWorkspace", "Rename Grade Version"),
        QCoreApplication::translate("ColorWorkspace", "Name"), QLineEdit::Normal,
        QString::fromUtf8(current->name.data(),
            static_cast<qsizetype>(current->name.size())), &accepted).trimmed();
    if (!accepted) return;
    const auto utf8_name = name.toUtf8().toStdString();
    const bool duplicate = std::any_of(selected_grade_versions_.begin(),
        selected_grade_versions_.end(), [&id, &utf8_name](
            const timeline::ColorGradeVersion& entry) {
                return entry.id != id && entry.name == utf8_name;
            });
    if (name.isEmpty() || duplicate) {
        QMessageBox::warning(this,
            QCoreApplication::translate("ColorWorkspace", "Invalid Grade Version Name"),
            QCoreApplication::translate("ColorWorkspace",
                "Version names must be non-empty and unique for this clip."));
        return;
    }
    auto versions = selected_grade_versions_;
    const auto updated = std::find_if(versions.begin(), versions.end(),
        [&id](const timeline::ColorGradeVersion& entry) { return entry.id == id; });
    if (updated != versions.end()) updated->name = utf8_name;
    grade_versions_changed_handler_(selected_clip_, std::move(versions));
}

void ColorWorkspace::removeSelectedGradeVersion() {
    const auto* item = grade_versions_->currentItem();
    if (!item || selected_clip_ == 0 || !grade_versions_changed_handler_) return;
    const auto id = item->data(Qt::UserRole).toString().toUtf8().toStdString();
    auto versions = selected_grade_versions_;
    const auto old_size = versions.size();
    std::erase_if(versions, [&id](const timeline::ColorGradeVersion& entry) {
        return entry.id == id;
    });
    if (versions.size() != old_size)
        grade_versions_changed_handler_(selected_clip_, std::move(versions));
}

void ColorWorkspace::refreshNodes(std::optional<color::NodeId> selected) {
    const auto previous_selection = selected_node_;
    if (selected && color::findNode(graph_, *selected)) selected_node_ = selected;
    else if (!selected_node_ || !color::findNode(graph_, *selected_node_)) {
        const auto input = std::find_if(graph_.nodes.begin(), graph_.nodes.end(),
            [](const color::Node& node) { return node.type == color::NodeType::Input; });
        selected_node_ = input == graph_.nodes.end()
            ? std::optional<color::NodeId>{}
            : std::optional<color::NodeId>{input->id};
    }
    nodes_->setGraph(graph_, selected_node_);
    if (previous_selection != selected_node_) {
        active_color_input_request_id_ = 0;
        latest_curves_input_ = {};
    }
    refreshControls();
}

void ColorWorkspace::refreshControls() {
    matte_preview_ = nullptr;
    matte_preview_mode_ = nullptr;
    power_window_status_ = nullptr;
    while (auto* item = controls_layout_->takeAt(0)) {
        if (auto* widget = item->widget()) {
            widget->hide();
            widget->deleteLater();
        }
        delete item;
    }
    const auto* node = selected_node_ ? color::findNode(graph_, *selected_node_) : nullptr;
    const bool effect_selected = node && node->type == color::NodeType::Effect && node->effect;
    const bool curves_selected = node && node->type == color::NodeType::Curves && node->curves;
    auto* toggle = findChild<QPushButton*>(QStringLiteral("colorToggleNodeButton"));
    auto* remove = findChild<QPushButton*>(QStringLiteral("colorRemoveNodeButton"));
    auto* add = findChild<QPushButton*>(QStringLiteral("colorAddNodeButton"));
    const bool primary_grade_selected = effect_selected &&
        node->effect->id == "video.primary_grade";
    if (primary_grade_mode_ != nullptr)
        primary_grade_mode_->setVisible(primary_grade_selected);
    if (toggle) toggle->setEnabled(effect_selected);
    if (remove) remove->setEnabled(effect_selected ||
        (node && node->type == color::NodeType::ParallelMixer));
    if (add) add->setEnabled(node && node->type != color::NodeType::Output);
    if (add_branch_button_) add_branch_button_->setEnabled(node &&
        (node->type == color::NodeType::Input || node->type == color::NodeType::Effect));

    if (effect_selected) {
        const auto* definition = creative_suite::effects::findDefinition(node->effect->id);
        if (primary_grade_selected) {
            const auto add_wheel = [this, node](const QString& label, const QString& key,
                std::array<std::string, 3> parameter_ids, double minimum, double maximum,
                double neutral) {
                auto* wheel = new PrimaryGradeWheel(key, minimum, maximum, neutral, controls_);
                const std::array<double, 3> values{
                    creative_suite::effects::parameterValue(*node->effect, parameter_ids[0]),
                    creative_suite::effects::parameterValue(*node->effect, parameter_ids[1]),
                    creative_suite::effects::parameterValue(*node->effect, parameter_ids[2])};
                wheel->setValues(values);
                const auto node_id = node->id;
                wheel->setHandlers(
                    [this] { if (grade_edit_started_handler_) grade_edit_started_handler_(); },
                    [this] { if (grade_edit_finished_handler_) grade_edit_finished_handler_(); },
                    [this, node_id, parameter_ids](std::array<double, 3> adjusted) {
                        auto graph = graph_;
                        bool changed = false;
                        for (int channel = 0; channel < 3; ++channel)
                            changed = color::setEffectParameter(graph, node_id,
                                parameter_ids[channel], adjusted[channel]) || changed;
                        if (changed) submit(std::move(graph), node_id, false);
                    });
                controls_layout_->addRow(label, wheel);
            };
            const auto add_bar = [this, node](const QString& label, const QString& key,
                std::array<std::string, 3> parameter_ids, double minimum, double maximum,
                double neutral) {
                auto* bar = new PrimaryGradeBars(key, minimum, maximum, neutral, controls_);
                const std::array<double, 3> values{
                    creative_suite::effects::parameterValue(*node->effect, parameter_ids[0]),
                    creative_suite::effects::parameterValue(*node->effect, parameter_ids[1]),
                    creative_suite::effects::parameterValue(*node->effect, parameter_ids[2])};
                bar->setValues(values);
                const auto node_id = node->id;
                bar->setHandlers(
                    [this] { if (grade_edit_started_handler_) grade_edit_started_handler_(); },
                    [this] { if (grade_edit_finished_handler_) grade_edit_finished_handler_(); },
                    [this, node_id, parameter_ids](std::array<double, 3> adjusted) {
                        auto graph = graph_;
                        bool changed = false;
                        for (int channel = 0; channel < 3; ++channel)
                            changed = color::setEffectParameter(graph, node_id,
                                parameter_ids[channel], adjusted[channel]) || changed;
                        if (changed) submit(std::move(graph), node_id, false);
                    });
                controls_layout_->addRow(label, bar);
            };
            const auto mode = primary_grade_mode_->currentData().toString();
            using PrimaryGroupAdder = std::function<void(const QString&, const QString&,
                std::array<std::string, 3>, double, double, double)>;
            const PrimaryGroupAdder add_primary_groups = mode == QLatin1String("bars")
                ? PrimaryGroupAdder(add_bar) : PrimaryGroupAdder(add_wheel);
            if (mode == QLatin1String("log")) {
                add_wheel(QCoreApplication::translate("ColorWorkspace", "Shadows"),
                    QStringLiteral("log_shadows"),
                    {"log_shadows_red", "log_shadows_green", "log_shadows_blue"},
                    -100.0, 100.0, 0.0);
                add_wheel(QCoreApplication::translate("ColorWorkspace", "Midtones"),
                    QStringLiteral("log_midtones"),
                    {"log_midtones_red", "log_midtones_green", "log_midtones_blue"},
                    -100.0, 100.0, 0.0);
                add_wheel(QCoreApplication::translate("ColorWorkspace", "Highlights"),
                    QStringLiteral("log_highlights"),
                    {"log_highlights_red", "log_highlights_green", "log_highlights_blue"},
                    -100.0, 100.0, 0.0);
                add_wheel(QCoreApplication::translate("ColorWorkspace", "Offset"), QStringLiteral("offset"),
                    {"offset_red", "offset_green", "offset_blue"}, -100.0, 100.0, 0.0);
            } else {
                add_primary_groups(QCoreApplication::translate("ColorWorkspace", "Lift"), QStringLiteral("lift"),
                    {"lift_red", "lift_green", "lift_blue"}, -100.0, 100.0, 0.0);
                add_primary_groups(QCoreApplication::translate("ColorWorkspace", "Gamma"), QStringLiteral("gamma"),
                    {"gamma_red", "gamma_green", "gamma_blue"}, 25.0, 400.0, 100.0);
                add_primary_groups(QCoreApplication::translate("ColorWorkspace", "Gain"), QStringLiteral("gain"),
                    {"red_gain", "green_gain", "blue_gain"}, 0.0, 200.0, 100.0);
                add_primary_groups(QCoreApplication::translate("ColorWorkspace", "Offset"), QStringLiteral("offset"),
                    {"offset_red", "offset_green", "offset_blue"}, -100.0, 100.0, 0.0);
            }
        }
        const auto channel_wheel_parameter = [](std::string_view id) {
            return id == "lift_red" || id == "lift_green" || id == "lift_blue" ||
                id == "gamma_red" || id == "gamma_green" || id == "gamma_blue" ||
                id == "red_gain" || id == "green_gain" || id == "blue_gain" ||
                id == "offset_red" || id == "offset_green" || id == "offset_blue" ||
                id == "log_shadows_red" || id == "log_shadows_green" || id == "log_shadows_blue" ||
                id == "log_midtones_red" || id == "log_midtones_green" || id == "log_midtones_blue" ||
                id == "log_highlights_red" || id == "log_highlights_green" || id == "log_highlights_blue";
        };
        if (definition) for (const auto& parameter : definition->parameters) {
            if (node->effect->id == "video.primary_grade" &&
                channel_wheel_parameter(parameter.id)) continue;
            auto* spin = new QDoubleSpinBox(controls_);
            spin->setObjectName(QStringLiteral("colorParameter_%1").arg(
                QString::fromLatin1(parameter.id.data(), parameter.id.size())));
            spin->setRange(parameter.minimum, parameter.maximum);
            spin->setSingleStep(parameter.step);
            spin->setDecimals(0);
            spin->setFixedWidth(110);
            spin->setValue(creative_suite::effects::parameterValue(*node->effect, parameter.id));
            controls_layout_->addRow(parameterLabel(parameter.id), spin);
            const auto parameter_id = std::string(parameter.id);
            const auto node_id = node->id;
            connect(spin, &QDoubleSpinBox::editingFinished, this,
                [this, spin, node_id, parameter_id] {
                    auto graph = graph_;
                    if (!color::setEffectParameter(graph, node_id, parameter_id, spin->value())) return;
                    submit(std::move(graph), node_id);
                });
        }
    } else if (curves_selected) {
        using creative_suite::effects::TonalQualifier;
        using creative_suite::effects::VideoCurvesParameters;
        const auto node_id = node->id;
        auto* curve_kind = new QComboBox(controls_);
        curve_kind->setObjectName(QStringLiteral("colorCurveKind"));
        const std::array<std::pair<QString, color::CurveKind>, 9> kinds{{
            {QCoreApplication::translate("ColorWorkspace", "Master"), color::CurveKind::Master},
            {QCoreApplication::translate("ColorWorkspace", "Red"), color::CurveKind::Red},
            {QCoreApplication::translate("ColorWorkspace", "Green"), color::CurveKind::Green},
            {QCoreApplication::translate("ColorWorkspace", "Blue"), color::CurveKind::Blue},
            {QCoreApplication::translate("ColorWorkspace", "Hue vs Hue"), color::CurveKind::HueVsHue},
            {QCoreApplication::translate("ColorWorkspace", "Hue vs Saturation"), color::CurveKind::HueVsSaturation},
            {QCoreApplication::translate("ColorWorkspace", "Hue vs Luminance"), color::CurveKind::HueVsLuminance},
            {QCoreApplication::translate("ColorWorkspace", "Luminance vs Saturation"), color::CurveKind::LuminanceVsSaturation},
            {QCoreApplication::translate("ColorWorkspace", "Saturation vs Saturation"), color::CurveKind::SaturationVsSaturation}}};
        for (const auto& [label, kind] : kinds)
            curve_kind->addItem(label, static_cast<int>(kind));
        controls_layout_->addRow(QCoreApplication::translate("ColorWorkspace", "Curve"), curve_kind);
        auto* editor = new CurveEditor(controls_);
        const auto initial_kind = static_cast<color::CurveKind>(curve_kind->currentData().toInt());
        editor->setPoints(initial_kind, curvePointsFor(node->curves->parameters, initial_kind));
        editor->setHandlers(
            [this] { if (grade_edit_started_handler_) grade_edit_started_handler_(); },
            [this] { if (grade_edit_finished_handler_) grade_edit_finished_handler_(); },
            [this, node_id, curve_kind](creative_suite::effects::CurvesPointList points) {
                auto graph = graph_;
                const auto kind = static_cast<color::CurveKind>(curve_kind->currentData().toInt());
                if (color::setCurvePoints(graph, node_id, kind, std::move(points)))
                    submit(std::move(graph), node_id, false);
            });
        controls_layout_->addRow(editor);
        connect(curve_kind, qOverload<int>(&QComboBox::currentIndexChanged), this,
            [this, editor, node_id, curve_kind] {
                const auto* selected = color::findNode(graph_, node_id);
                if (!selected || !selected->curves) return;
                const auto kind = static_cast<color::CurveKind>(curve_kind->currentData().toInt());
                editor->setPoints(kind, curvePointsFor(selected->curves->parameters, kind));
            });

        auto* enabled = new QCheckBox(
            QCoreApplication::translate("ColorWorkspace", "Enable tonal qualifier"), controls_);
        enabled->setObjectName(QStringLiteral("colorCurvesQualifierEnabled"));
        enabled->setChecked(node->curves->parameters.qualifier.enabled);
        controls_layout_->addRow(enabled);
        connect(enabled, &QCheckBox::toggled, this, [this, node_id](bool checked) {
            auto graph = graph_;
            auto* selected = color::findNode(graph, node_id);
            if (!selected || !selected->curves) return;
            auto qualifier = selected->curves->parameters.qualifier;
            qualifier.enabled = checked;
            if (grade_edit_started_handler_) grade_edit_started_handler_();
            if (color::setCurvesQualifier(graph, node_id, qualifier))
                submit(std::move(graph), node_id, false);
            if (grade_edit_finished_handler_) grade_edit_finished_handler_();
            refreshMattePreview();
        });
        struct QualifierControl {
            const char* id;
            const char* label;
            double minimum;
            double maximum;
            double step;
        };
        const std::array<QualifierControl, 14> qualifier_controls{{
            {"hue_min", "Hue minimum", 0, 360, 1}, {"hue_max", "Hue maximum", 0, 360, 1},
            {"saturation_min", "Saturation minimum", 0, 100, 1},
            {"saturation_max", "Saturation maximum", 0, 100, 1},
            {"luminance_min", "Luminance minimum", 0, 100, 1},
            {"luminance_max", "Luminance maximum", 0, 100, 1},
            {"hue_softness", "Hue softness", 0, 50, 1},
            {"saturation_softness", "Saturation softness", 0, 50, 1},
            {"luminance_softness", "Luminance softness", 0, 50, 1},
            {"denoise_percent", "Denoise", 0, 100, 1},
            {"clean_black_percent", "Clean Black", 0, 99, 1},
            {"clean_white_percent", "Clean White", 1, 100, 1},
            {"in_out_percent", "In/Out", -100, 100, 1},
            {nullptr, nullptr, 0, 0, 0}}};
        const auto qualifierValue = [](const TonalQualifier& q, const char* id) {
            if (std::strcmp(id, "hue_min") == 0) return q.hue_min;
            if (std::strcmp(id, "hue_max") == 0) return q.hue_max;
            if (std::strcmp(id, "saturation_min") == 0) return q.saturation_min;
            if (std::strcmp(id, "saturation_max") == 0) return q.saturation_max;
            if (std::strcmp(id, "luminance_min") == 0) return q.luminance_min;
            if (std::strcmp(id, "luminance_max") == 0) return q.luminance_max;
            if (std::strcmp(id, "hue_softness") == 0) return q.hue_softness;
            if (std::strcmp(id, "saturation_softness") == 0) return q.saturation_softness;
            if (std::strcmp(id, "luminance_softness") == 0) return q.luminance_softness;
            if (std::strcmp(id, "denoise_percent") == 0) return q.denoise_percent;
            if (std::strcmp(id, "clean_black_percent") == 0) return q.clean_black_percent;
            if (std::strcmp(id, "clean_white_percent") == 0) return q.clean_white_percent;
            return q.in_out_percent;
        };
        for (const auto& control : qualifier_controls) {
            if (!control.id) continue;
            auto* spin = new QDoubleSpinBox(controls_);
            spin->setObjectName(QStringLiteral("colorQualifier_%1").arg(
                QString::fromLatin1(control.id)));
            spin->setRange(control.minimum, control.maximum);
            spin->setSingleStep(control.step);
            spin->setDecimals(0);
            spin->setFixedWidth(92);
            spin->setValue(qualifierValue(node->curves->parameters.qualifier, control.id));
            QString translated_label = QCoreApplication::translate("ColorWorkspace", control.label);
            if (std::strcmp(control.id, "denoise_percent") == 0)
                translated_label = QCoreApplication::translate("ColorWorkspace", "Denoise");
            else if (std::strcmp(control.id, "clean_black_percent") == 0)
                translated_label = QCoreApplication::translate("ColorWorkspace", "Clean Black");
            else if (std::strcmp(control.id, "clean_white_percent") == 0)
                translated_label = QCoreApplication::translate("ColorWorkspace", "Clean White");
            else if (std::strcmp(control.id, "in_out_percent") == 0)
                translated_label = QCoreApplication::translate("ColorWorkspace", "In/Out");
            controls_layout_->addRow(translated_label, spin);
            const auto key = std::string(control.id);
            connect(spin, &QDoubleSpinBox::editingFinished, this,
                [this, spin, node_id, key] {
                    auto graph = graph_;
                    auto* selected = color::findNode(graph, node_id);
                    if (!selected || !selected->curves) return;
                    auto q = selected->curves->parameters.qualifier;
                    if (key == "hue_min") q.hue_min = spin->value();
                    else if (key == "hue_max") q.hue_max = spin->value();
                    else if (key == "saturation_min") q.saturation_min = spin->value();
                    else if (key == "saturation_max") q.saturation_max = spin->value();
                    else if (key == "luminance_min") q.luminance_min = spin->value();
                    else if (key == "luminance_max") q.luminance_max = spin->value();
                    else if (key == "hue_softness") q.hue_softness = spin->value();
                    else if (key == "saturation_softness") q.saturation_softness = spin->value();
                    else if (key == "luminance_softness") q.luminance_softness = spin->value();
                    else if (key == "denoise_percent") q.denoise_percent = spin->value();
                    else if (key == "clean_black_percent") q.clean_black_percent = spin->value();
                    else if (key == "clean_white_percent") q.clean_white_percent = spin->value();
                    else if (key == "in_out_percent") q.in_out_percent = spin->value();
                    if (q.saturation_min > q.saturation_max) q.saturation_max = q.saturation_min;
                    if (q.luminance_min > q.luminance_max) q.luminance_max = q.luminance_min;
                    if (q.clean_black_percent >= q.clean_white_percent) {
                        if (key == "clean_black_percent") q.clean_black_percent = q.clean_white_percent - 1.0;
                        else q.clean_white_percent = q.clean_black_percent + 1.0;
                    }
                    if (grade_edit_started_handler_) grade_edit_started_handler_();
                    if (color::setCurvesQualifier(graph, node_id, q))
                        submit(std::move(graph), node_id, false);
                    if (grade_edit_finished_handler_) grade_edit_finished_handler_();
                    refreshControls();
                    refreshMattePreview();
                });
        }
        auto* blur = new QDoubleSpinBox(controls_);
        blur->setObjectName(QStringLiteral("colorQualifier_blur_radius_pixels"));
        blur->setRange(0.0, 8.0);
        blur->setSingleStep(0.25);
        blur->setDecimals(2);
        blur->setFixedWidth(92);
        blur->setValue(node->curves->parameters.qualifier.blur_radius_pixels);
        controls_layout_->addRow(QCoreApplication::translate("ColorWorkspace", "Blur"), blur);
        connect(blur, &QDoubleSpinBox::editingFinished, this, [this, blur, node_id] {
            auto graph = graph_;
            auto* selected = color::findNode(graph, node_id);
            if (!selected || !selected->curves) return;
            auto q = selected->curves->parameters.qualifier;
            q.blur_radius_pixels = blur->value();
            if (grade_edit_started_handler_) grade_edit_started_handler_();
            if (color::setCurvesQualifier(graph, node_id, q))
                submit(std::move(graph), node_id, false);
            if (grade_edit_finished_handler_) grade_edit_finished_handler_();
            refreshMattePreview();
        });
        matte_preview_mode_ = new QComboBox(controls_);
        matte_preview_mode_->setObjectName(QStringLiteral("colorQualifierPreviewMode"));
        matte_preview_mode_->addItem(QCoreApplication::translate("ColorWorkspace", "Matte"), "matte");
        matte_preview_mode_->addItem(QCoreApplication::translate("ColorWorkspace", "Highlight"), "highlight");
        controls_layout_->addRow(QCoreApplication::translate("ColorWorkspace", "Preview"), matte_preview_mode_);
        connect(matte_preview_mode_, qOverload<int>(&QComboBox::currentIndexChanged), this,
            [this] { refreshMattePreview(); });
        matte_preview_ = new QLabel(controls_);
        matte_preview_->setObjectName(QStringLiteral("colorQualifierMattePreview"));
        matte_preview_->setMinimumSize(160, 88);
        matte_preview_->setMaximumHeight(110);
        matte_preview_->setAlignment(Qt::AlignCenter);
        matte_preview_->setScaledContents(true);
        matte_preview_->setText(QCoreApplication::translate("ColorWorkspace", "No frame"));
        controls_layout_->addRow(QCoreApplication::translate("ColorWorkspace", "Matte preview"), matte_preview_);
        refreshMattePreview();
    } else if (node && node->type == color::NodeType::ParallelMixer) {
        for (const auto& edge : graph_.connections) {
            if (edge.to != node->id) continue;
            auto* spin = new QDoubleSpinBox(controls_);
            spin->setObjectName(QStringLiteral("colorMixerWeight_%1").arg(edge.input));
            spin->setRange(0.0, 1.0);
            spin->setSingleStep(0.05);
            spin->setDecimals(2);
            spin->setFixedWidth(110);
            spin->setValue(edge.weight);
            controls_layout_->addRow(
                QCoreApplication::translate("ColorWorkspace", "Branch %1 weight")
                    .arg(edge.input + 1), spin);
            const auto node_id = node->id;
            const auto input = edge.input;
            connect(spin, &QDoubleSpinBox::editingFinished, this,
                [this, spin, node_id, input] {
                    auto graph = graph_;
                    if (color::setMixerInputWeight(graph, node_id, input, spin->value()))
                        submit(std::move(graph), node_id);
                });
        }
    }
    if (node && (node->type == color::NodeType::Effect ||
        node->type == color::NodeType::Curves)) {
        const auto node_id = node->id;
        auto* windows = new QListWidget(controls_);
        windows->setObjectName("colorPowerWindowList");
        windows->setMaximumHeight(112);
        windows->setDragDropMode(QAbstractItemView::InternalMove);
        windows->setDefaultDropAction(Qt::MoveAction);
        windows->setDragDropOverwriteMode(false);
        windows->setToolTip(QCoreApplication::translate("ColorWorkspace",
            "Drag to reorder windows; later operations combine in list order."));
        int selected_row = -1;
        for (const auto& window : node->power_windows) {
            const auto label = window.kind == creative_suite::composition::ShapeMaskKind::Ellipse
                ? QCoreApplication::translate("ColorWorkspace", "Ellipse")
                : QCoreApplication::translate("ColorWorkspace", "Rectangle");
            auto* item = new QListWidgetItem(label, windows);
            item->setData(Qt::UserRole, QVariant::fromValue<qulonglong>(window.id));
            if (selected_power_window_ == window.id) selected_row = windows->count() - 1;
        }
        if (selected_row < 0 && windows->count() > 0) selected_row = 0;
        if (selected_row >= 0) {
            windows->setCurrentRow(selected_row);
            selected_power_window_ = windows->currentItem()->data(Qt::UserRole).toULongLong();
        } else {
            selected_power_window_.reset();
        }
        controls_layout_->addRow(QCoreApplication::translate("ColorWorkspace",
            "Power Windows"), windows);
        connect(windows, &QListWidget::currentRowChanged, this,
            [this, windows](int row) {
                selected_power_window_ = row >= 0 && windows->item(row)
                    ? std::optional<color::PowerWindowId>{
                        windows->item(row)->data(Qt::UserRole).toULongLong()}
                    : std::optional<color::PowerWindowId>{};
                refreshPowerWindowOverlay();
                refreshControls();
            });
        connect(windows->model(), &QAbstractItemModel::rowsMoved, this,
            [this, windows, node_id] {
                auto graph = graph_;
                auto* target = color::findNode(graph, node_id);
                if (!target || target->power_windows.size() !=
                    static_cast<std::size_t>(windows->count())) return;
                bool changed = false;
                for (int destination = 0; destination < windows->count(); ++destination) {
                    const auto id = windows->item(destination)->data(Qt::UserRole).toULongLong();
                    const auto found = std::find_if(target->power_windows.begin(),
                        target->power_windows.end(), [id](const auto& window) {
                            return window.id == id;
                        });
                    if (found == target->power_windows.end()) return;
                    const auto source = static_cast<std::size_t>(
                        std::distance(target->power_windows.begin(), found));
                    if (source != static_cast<std::size_t>(destination))
                        changed = color::reorderPowerWindow(graph, node_id, source,
                            static_cast<std::size_t>(destination)) || changed;
                    target = color::findNode(graph, node_id);
                }
                if (changed) {
                    if (grade_edit_started_handler_) grade_edit_started_handler_();
                    submit(std::move(graph), node_id, true);
                    if (grade_edit_finished_handler_) grade_edit_finished_handler_();
                }
            });

        const color::PowerWindow* window = nullptr;
        if (selected_power_window_) {
            const auto found = std::find_if(node->power_windows.begin(),
                node->power_windows.end(), [this](const auto& item) {
                    return item.id == *selected_power_window_;
                });
            if (found != node->power_windows.end()) window = &*found;
        }
        if (window) {
            auto* combine = new QComboBox(controls_);
            combine->setObjectName("colorPowerWindowCombineMode");
            combine->addItem(QCoreApplication::translate("ColorWorkspace", "Add"),
                static_cast<int>(color::WindowCombineMode::Add));
            combine->addItem(QCoreApplication::translate("ColorWorkspace", "Subtract"),
                static_cast<int>(color::WindowCombineMode::Subtract));
            combine->addItem(QCoreApplication::translate("ColorWorkspace", "Intersect"),
                static_cast<int>(color::WindowCombineMode::Intersect));
            combine->setCurrentIndex(combine->findData(static_cast<int>(window->combine_mode)));
            combine->setEnabled(node->power_windows.front().id != window->id);
            controls_layout_->addRow(QCoreApplication::translate("ColorWorkspace",
                "Combine"), combine);
            auto* softness = new QDoubleSpinBox(controls_);
            softness->setObjectName("colorPowerWindowSoftness");
            softness->setRange(0.0, 1.0); softness->setSingleStep(0.01);
            softness->setDecimals(3); softness->setValue(window->parameters.soft_edge);
            controls_layout_->addRow(QCoreApplication::translate("ColorWorkspace",
                "Softness"), softness);
            auto* invert = new QCheckBox(
                QCoreApplication::translate("ColorWorkspace", "Invert"), controls_);
            invert->setObjectName("colorPowerWindowInvert");
            invert->setChecked(window->parameters.invert);
            controls_layout_->addRow(invert);
            const auto commit_settings = [this, node_id, combine, softness, invert] {
                auto graph = graph_;
                if (!selected_power_window_) return;
                if (grade_edit_started_handler_) grade_edit_started_handler_();
                const bool changed = color::setPowerWindowSettings(graph, node_id,
                    *selected_power_window_, softness->value(), invert->isChecked(),
                    static_cast<color::WindowCombineMode>(combine->currentData().toInt()));
                if (changed) submit(std::move(graph), node_id, false);
                if (grade_edit_finished_handler_) grade_edit_finished_handler_();
            };
            connect(combine, qOverload<int>(&QComboBox::currentIndexChanged), this,
                [commit_settings](int) { commit_settings(); });
            connect(softness, &QDoubleSpinBox::editingFinished, this, commit_settings);
            connect(invert, &QCheckBox::toggled, this,
                [commit_settings](bool) { commit_settings(); });
        }
        power_window_status_ = new QLabel(controls_);
        power_window_status_->setObjectName("colorPowerWindowTrackerStatus");
        power_window_status_->setWordWrap(true);
        power_window_status_->setTextInteractionFlags(Qt::TextSelectableByMouse);
        if (power_window_status_node_ == node_id && power_window_stop_frame_ >= 0) {
            power_window_status_->setText(QCoreApplication::translate("ColorWorkspace",
                "Last track stopped at clip frame %1 (confidence %2%).")
                .arg(power_window_stop_frame_ + 1)
                .arg(qRound(power_window_confidence_ * 100.0)));
        }
        controls_layout_->addRow(QCoreApplication::translate("ColorWorkspace",
            "Tracker"), power_window_status_);
    }
    refreshPowerWindowOverlay();
    syncSizingDockPages();
}

std::optional<color::NodeId> ColorWorkspace::targetWindowNode() const {
    if (selected_node_) {
        const auto* n = color::findNode(graph_, *selected_node_);
        if (n && (n->type == color::NodeType::Effect || n->type == color::NodeType::Curves)) {
            return n->id;
        }
    }
    const auto order = color::effectNodesInOrder(graph_);
    return order.empty() ? std::optional<color::NodeId>{} : std::optional<color::NodeId>{order.front()};
}

std::optional<color::NodeId> ColorWorkspace::ensureCurvesNode(color::Graph& graph) {
    if (selected_node_) {
        const auto* n = color::findNode(graph, *selected_node_);
        if (n && n->type == color::NodeType::Curves && n->curves) return n->id;
    }
    for (const auto& n : graph.nodes) {
        if (n.type == color::NodeType::Curves && n.curves) return n.id;
    }
    color::NodeId anchor = 0;
    for (const auto& n : graph.nodes) {
        if (n.type == color::NodeType::Input) { anchor = n.id; break; }
    }
    if (anchor == 0) return std::nullopt;
    if (!color::insertCurvesAfter(graph, anchor)) return std::nullopt;
    for (const auto& n : graph.nodes) {
        if (n.type == color::NodeType::Curves && n.curves) return n.id;
    }
    return std::nullopt;
}

void ColorWorkspace::upsertEffectNode(const creative_suite::effects::EffectInstance& effect) {
    auto graph = graph_;
    std::optional<color::NodeId> target;
    if (selected_node_) {
        const auto* n = color::findNode(graph, *selected_node_);
        if (n && n->type == color::NodeType::Effect && n->effect && n->effect->id == effect.id) {
            target = n->id;
        }
    }
    if (!target) {
        for (const auto& n : graph.nodes) {
            if (n.type == color::NodeType::Effect && n.effect && n.effect->id == effect.id) {
                target = n.id;
                break;
            }
        }
    }
    if (target) {
        if (auto* n = color::findNode(graph, *target)) {
            if (n->effect == effect) return;
            n->effect = effect;
            if (grade_edit_started_handler_) grade_edit_started_handler_();
            submit(std::move(graph), *target, false);
            if (grade_edit_finished_handler_) grade_edit_finished_handler_();
        }
        return;
    }
    color::NodeId anchor = 0;
    if (selected_node_) {
        const auto* n = color::findNode(graph, *selected_node_);
        if (n && n->type != color::NodeType::Output) anchor = n->id;
    }
    if (anchor == 0) {
        for (const auto& n : graph.nodes) {
            if (n.type == color::NodeType::Input) { anchor = n.id; break; }
        }
    }
    if (anchor == 0) return;
    if (color::insertEffectAfter(graph, anchor, effect)) {
        std::optional<color::NodeId> created;
        for (const auto& n : graph.nodes) {
            if (n.type == color::NodeType::Effect && n.effect && n.effect->id == effect.id) {
                created = n.id;
            }
        }
        if (grade_edit_started_handler_) grade_edit_started_handler_();
        submit(std::move(graph), created, true);
        if (grade_edit_finished_handler_) grade_edit_finished_handler_();
    }
}

void ColorWorkspace::syncSizingDockPages() {
    const auto find_effect = [this](std::string_view id) -> const creative_suite::effects::EffectInstance* {
        if (selected_node_) {
            const auto* n = color::findNode(graph_, *selected_node_);
            if (n && n->type == color::NodeType::Effect && n->effect && n->effect->id == id) {
                return &(*n->effect);
            }
        }
        for (const auto& n : graph_.nodes) {
            if (n.type == color::NodeType::Effect && n.effect && n.effect->id == id) {
                return &(*n.effect);
            }
        }
        return nullptr;
    };
    const color::Node* curves_node = nullptr;
    if (selected_node_) {
        const auto* n = color::findNode(graph_, *selected_node_);
        if (n && n->type == color::NodeType::Curves && n->curves) curves_node = n;
    }
    if (!curves_node) {
        for (const auto& n : graph_.nodes) {
            if (n.type == color::NodeType::Curves && n.curves) { curves_node = &n; break; }
        }
    }
    if (curves_page_ && curves_node && curves_node->curves) {
        curves_page_->setCurvePoints(curves_page_->currentKind(),
            curvePointsFor(curves_node->curves->parameters, curves_page_->currentKind()));
    }
    if (qualifier_page_ && curves_node && curves_node->curves &&
        curves_node->curves->parameters.qualifier != creative_suite::effects::TonalQualifier{}) {
        qualifier_page_->setQualifier(curves_node->curves->parameters.qualifier);
    }
    if (window_page_) {
        const auto nid = targetWindowNode();
        const auto* n = nid ? color::findNode(graph_, *nid) : nullptr;
        if (n && (!n->power_windows.empty() || window_page_->isBound())) {
            window_page_->syncWindows(n->power_windows, selected_power_window_,
                std::max<qint64>(0, playhead_frame_ - selected_clip_start_frame_));
        }
    }
    if (tracker_page_) {
        tracker_page_->setTrackingState(
            selected_power_window_.has_value(), active_power_window_request_id_ != 0);
    }
    if (blur_page_) {
        if (const auto* eff = find_effect("video.color_blur")) blur_page_->setEffect(*eff);
    }
    if (key_page_) {
        if (const auto* eff = find_effect("video.color_key")) key_page_->setEffect(*eff);
    }
    if (input_sizing_page_) {
        if (const auto* eff = find_effect("video.input_sizing")) input_sizing_page_->setEffect(*eff);
    }
    if (color_slice_page_) {
        if (const auto* eff = find_effect("video.color_slice")) color_slice_page_->setEffect(*eff);
    }
    syncMotionDockPages();
}

void ColorWorkspace::syncMotionDockPages() {
    const auto find_effect = [this](std::string_view id) -> const creative_suite::effects::EffectInstance* {
        if (selected_node_) {
            const auto* n = color::findNode(graph_, *selected_node_);
            if (n && n->type == color::NodeType::Effect && n->effect && n->effect->id == id) {
                return &(*n->effect);
            }
        }
        for (const auto& n : graph_.nodes) {
            if (n.type == color::NodeType::Effect && n.effect && n.effect->id == id) {
                return &(*n.effect);
            }
        }
        return nullptr;
    };
    if (camera_raw_page_) {
        if (const auto* eff = find_effect("video.camera_raw")) camera_raw_page_->setEffect(*eff);
    }
    if (primaries_bars_page_) {
        if (const auto* eff = find_effect("video.primary_grade")) primaries_bars_page_->setEffect(*eff);
    }
    if (hdr_wheels_page_) {
        if (const auto* eff = find_effect("video.hdr_wheels")) hdr_wheels_page_->setEffect(*eff);
    }
    if (rgb_mixer_page_) {
        if (const auto* eff = find_effect("video.rgb_mixer")) rgb_mixer_page_->setEffect(*eff);
    }
    if (motion_effects_page_) {
        if (const auto* eff = find_effect("video.motion_effects")) motion_effects_page_->setEffect(*eff);
    }
    syncKeyframesDockPages();
}

void ColorWorkspace::syncKeyframesDockPages() {
    if (scopes_page_) {
        if (!latest_scope_plot_.isNull()) scopes_page_->setScopeImage(latest_scope_plot_);
        else scopes_page_->clearScopeImage();
    }
    const ClipItem* selected_item = nullptr;
    if (selected_clip_ != 0) {
        for (const auto& item : clips_data_) {
            if (item.id == selected_clip_) {
                selected_item = &item;
                break;
            }
        }
    }
    if (keyframes_page_ && selected_item != nullptr && selected_item->duration_frames > 0) {
        keyframes_page_->setTimelineContext(selected_item->timeline_start_frame,
            selected_item->duration_frames, frame_rate_numerator_, frame_rate_denominator_);
        keyframes_page_->setPlayheadFrame(playhead_frame_);

        std::vector<double> corrector_kfs;
        std::vector<double> sizing_kfs;
        bool has_corrector = false;
        bool corrector_enabled = false;
        bool has_sizing = false;
        bool sizing_enabled = false;
        for (const auto& node : graph_.nodes) {
            if (node.type == color::NodeType::Effect && node.effect) {
                if (node.effect->id == "video.input_sizing") {
                    has_sizing = true;
                    if (node.effect->enabled) sizing_enabled = true;
                } else {
                    has_corrector = true;
                    if (node.effect->enabled) corrector_enabled = true;
                }
            }
            for (const auto& win : node.power_windows) {
                for (const auto& keys : win.keyframes) {
                    for (const auto& kf : keys) {
                        const double frac = std::clamp(
                            static_cast<double>(kf.frame) / static_cast<double>(selected_item->duration_frames),
                            0.0, 1.0);
                        corrector_kfs.push_back(frac);
                    }
                }
            }
        }
        if (corrector_kfs.empty()) corrector_kfs.push_back(0.0);
        if (sizing_kfs.empty()) sizing_kfs.push_back(0.0);
        keyframes_page_->setTrackKeyframes(std::move(corrector_kfs), std::move(sizing_kfs));
        keyframes_page_->setTrackEnabledState(
            has_corrector ? corrector_enabled : true,
            has_sizing ? sizing_enabled : true);
    }
    if (info_page_ && selected_item != nullptr) {
        const QString unknown = QString::fromUtf8("–");
        info_page_->setValue(QStringLiteral("ClipFileName"),
            !selected_item->file_name.isEmpty() ? selected_item->file_name : selected_item->name);
        info_page_->setValue(QStringLiteral("ClipReelName"),
            !selected_item->reel_name.isEmpty() ? selected_item->reel_name
                                                : QStringLiteral("V%1").arg(selected_item->track_number));
        info_page_->setValue(QStringLiteral("ClipStartTC"),
            formatFrameTimecode(selected_item->timeline_start_frame,
                frame_rate_numerator_, frame_rate_denominator_));
        info_page_->setValue(QStringLiteral("ClipEndTC"),
            formatFrameTimecode(selected_item->timeline_start_frame + selected_item->duration_frames,
                frame_rate_numerator_, frame_rate_denominator_));
        info_page_->setValue(QStringLiteral("ClipDuration"),
            formatFrameTimecode(selected_item->duration_frames,
                frame_rate_numerator_, frame_rate_denominator_));
        info_page_->setValue(QStringLiteral("ClipFrames"),
            QString::number(selected_item->duration_frames));
        info_page_->setValue(QStringLiteral("ClipVersion"),
            selected_item->grade_versions.empty()
                ? QStringLiteral("Version 1")
                : QStringLiteral("%1 (%2)").arg(
                    QString::fromStdString(selected_item->grade_versions.back().name))
                    .arg(selected_item->grade_versions.size()));
        const double fps = static_cast<double>(std::max(1, frame_rate_numerator_)) /
            static_cast<double>(std::max(1, frame_rate_denominator_));
        info_page_->setValue(QStringLiteral("ClipFrameRate"),
            QStringLiteral("%1 fps").arg(fps, 0, 'f', 2));
        info_page_->setValue(QStringLiteral("ClipSourceRes"),
            (selected_item->source_width > 0 && selected_item->source_height > 0)
                ? QStringLiteral("%1x%2").arg(selected_item->source_width).arg(selected_item->source_height)
                : unknown);
        info_page_->setValue(QStringLiteral("ClipCodec"),
            !selected_item->codec.isEmpty() ? selected_item->codec : unknown);

        info_page_->setValue(QStringLiteral("SystemClips"),
            QString::number(clips_data_.size()));
        const QString ref_mode = reference_source_ == ReferenceSource::Gallery
            ? QStringLiteral("Gallery")
            : (reference_source_ == ReferenceSource::GradeVersion
                ? QStringLiteral("Grade Version")
                : QStringLiteral("Off"));
        info_page_->setValue(QStringLiteral("SystemRefMode"), ref_mode);
        if (comparison_mode_) {
            info_page_->setValue(QStringLiteral("SystemWipeStyle"), comparison_mode_->currentText());
        }
    }
}

void ColorWorkspace::applyAutoBalance() {
    if (latest_scope_source_.isNull() ||
        latest_scope_source_.width() <= 0 || latest_scope_source_.height() <= 0) {
        return;
    }
    const auto img = latest_scope_source_.scaled(
        std::min(160, latest_scope_source_.width()),
        std::min(90, latest_scope_source_.height()),
        Qt::IgnoreAspectRatio, Qt::FastTransformation).convertToFormat(QImage::Format_RGB32);
    double sr = 0.0, sg = 0.0, sb = 0.0;
    const int total = img.width() * img.height();
    if (total <= 0) return;
    for (int y = 0; y < img.height(); ++y) {
        const auto* row = reinterpret_cast<const QRgb*>(img.constScanLine(y));
        for (int x = 0; x < img.width(); ++x) {
            sr += qRed(row[x]) / 255.0;
            sg += qGreen(row[x]) / 255.0;
            sb += qBlue(row[x]) / 255.0;
        }
    }
    const double mr = std::max(0.02, sr / total);
    const double mg = std::max(0.02, sg / total);
    const double mb = std::max(0.02, sb / total);
    const double avg = (mr + mg + mb) / 3.0;
    auto eff = creative_suite::effects::makeDefaultInstance("video.primary_grade");
    (void)creative_suite::effects::setParameterValue(eff, "red_gain", std::clamp((avg / mr) * 100.0, 20.0, 200.0));
    (void)creative_suite::effects::setParameterValue(eff, "green_gain", std::clamp((avg / mg) * 100.0, 20.0, 200.0));
    (void)creative_suite::effects::setParameterValue(eff, "blue_gain", std::clamp((avg / mb) * 100.0, 20.0, 200.0));
    upsertEffectNode(eff);
    syncMotionDockPages();
}

void ColorWorkspace::submit(color::Graph graph, std::optional<color::NodeId> selected,
    bool rebuild_controls) {
    if (graph == graph_) return;
    cancelPowerWindowTracking();
    bool preserve_curves_input = false;
    if (selected && selected_node_ == selected && !latest_curves_input_.isNull()) {
        auto comparable_graph = graph;
        auto* comparable_node = color::findNode(comparable_graph, *selected);
        const auto* previous_node = color::findNode(graph_, *selected);
        if (comparable_node && previous_node && comparable_node->curves &&
            previous_node->curves && comparable_node->type == color::NodeType::Curves &&
            previous_node->type == color::NodeType::Curves) {
            comparable_node->curves = previous_node->curves;
            preserve_curves_input = comparable_graph == graph_;
        }
    }
    graph_ = std::move(graph);
    if (!preserve_curves_input) latest_curves_input_ = {};
    active_color_input_request_id_ = 0;
    selected_node_ = selected && color::findNode(graph_, *selected)
        ? selected : std::optional<color::NodeId>{};
    if (rebuild_controls) refreshNodes(selected_node_);
    else nodes_->setGraph(graph_, selected_node_);
    if (preserve_curves_input) refreshMattePreview();
    if (selected_clip_ && effects_changed_handler_)
        effects_changed_handler_(selected_clip_, graph_);
    refreshPowerWindowOverlay();
}

void ColorWorkspace::scheduleWaveform() {
    if (!active_ || waveform_pending_ || !preview_) return;
    auto* viewer = qobject_cast<PreviewWidget*>(preview_);
    if (!viewer) return;
    const auto payload = viewer->currentPayload();
    refreshPowerWindowOverlay();
    if (!payload.valid()) {
        waveform_->setPixmap({});
        waveform_->setText(QCoreApplication::translate("ColorWorkspace", "No frame"));
        latest_scope_source_ = {};
        latest_curves_input_ = {};
        active_color_input_request_id_ = 0;
        refreshMattePreview();
        return;
    }
    if (next_scope_request_id_ == 0) ++next_scope_request_id_;
    const auto request_id = next_scope_request_id_++;
    waveform_pending_ = true;
    active_scope_request_id_ = request_id;
    active_scope_identity_ = payload;
    if (payload.rgba) {
        const auto& frame = *payload.rgba;
        if (frame.width <= 0 || frame.height <= 0 || frame.stride < frame.width * 4 ||
            frame.rgba_pixels.size() < static_cast<std::size_t>(frame.stride) * frame.height) {
            waveform_pending_ = false;
            waveform_->setPixmap({});
            waveform_->setText(QCoreApplication::translate("ColorWorkspace", "No frame"));
            latest_scope_source_ = {};
            latest_curves_input_ = {};
            active_color_input_request_id_ = 0;
            refreshMattePreview();
            return;
        }
        renderScopeFrame(payload, payload.rgba, request_id);
        return;
    }
    if (!scope_frame_request_handler_) {
        waveform_pending_ = false;
        waveform_->setPixmap({});
        waveform_->setText(QCoreApplication::translate("ColorWorkspace", "No frame"));
        latest_scope_source_ = {};
        latest_curves_input_ = {};
        active_color_input_request_id_ = 0;
        refreshMattePreview();
        return;
    }
    scope_frame_request_handler_(request_id, payload.timeline_frame,
        payload.composition_revision, payload.playback_generation);
}

void ColorWorkspace::renderScopeFrame(rendering::PreviewFramePayload identity,
    playback::VideoFramePtr frame, quint64 request_id) {
    if (!frame || frame->width <= 0 || frame->height <= 0 || frame->stride < frame->width * 4 ||
        frame->rgba_pixels.size() < static_cast<std::size_t>(frame->stride) * frame->height) {
        if (request_id == active_scope_request_id_) {
            waveform_pending_ = false;
            waveform_->setPixmap({});
            waveform_->setText(QCoreApplication::translate("ColorWorkspace", "No frame"));
            latest_curves_input_ = {};
            active_color_input_request_id_ = 0;
            refreshMattePreview();
        }
        return;
    }
    QImage source(frame->rgba_pixels.data(), frame->width, frame->height,
        frame->stride, QImage::Format_RGBA8888);
    if (source.isNull()) {
        waveform_pending_ = false;
        waveform_->setPixmap({});
        waveform_->setText(QCoreApplication::translate("ColorWorkspace", "No frame"));
        latest_scope_source_ = {};
        latest_curves_input_ = {};
        active_color_input_request_id_ = 0;
        refreshMattePreview();
        return;
    }
    latest_scope_source_ = source.scaled(256, 144, Qt::IgnoreAspectRatio,
        Qt::FastTransformation).convertToFormat(QImage::Format_RGB32);
    refreshMattePreview();
    requestCurvesInputFrame(identity);
    const auto generation = waveform_generation_;
    const auto scope_mode = scope_mode_->currentData().toString();
    const QPointer<ColorWorkspace> target(this);
    const auto frame_owner = frame;
    QThreadPool::globalInstance()->start([target, generation, identity = std::move(identity),
        request_id, source = std::move(source), frame_owner, scope_mode] {
        auto image = calculateScope(source, scope_mode);
        if (!target) return;
        QMetaObject::invokeMethod(target, [target, generation, identity, request_id,
            image = std::move(image), frame_owner] {
            if (!target || generation != target->waveform_generation_ ||
                request_id != target->active_scope_request_id_) return;
            target->waveform_pending_ = false;
            if (!target->active_) return;
            auto* viewer = qobject_cast<PreviewWidget*>(target->preview_);
            if (!viewer) return;
            const auto current = viewer->currentPayload();
            const bool same_frame = current.valid() &&
                current.delivery_epoch == identity.delivery_epoch &&
                current.composition_revision == identity.composition_revision &&
                current.playback_generation == identity.playback_generation &&
                current.timeline_frame == identity.timeline_frame &&
                current.rgba == identity.rgba && current.gpu == identity.gpu;
            if (same_frame) {
                target->latest_scope_plot_ = image;
                target->waveform_->setText({});
                target->waveform_->setPixmap(QPixmap::fromImage(image));
                if (target->scopes_page_) target->scopes_page_->setScopeImage(image);
            }
            (void)frame_owner;
        }, Qt::QueuedConnection);
    });
}

void ColorWorkspace::requestCurvesInputFrame(
    const rendering::PreviewFramePayload& identity) {
    const auto* node = selected_node_ ? color::findNode(graph_, *selected_node_) : nullptr;
    if (!identity.valid() || !node || node->type != color::NodeType::Curves ||
        !node->curves || selected_clip_ == 0 || !color_input_frame_request_handler_) {
        active_color_input_request_id_ = 0;
        latest_curves_input_ = {};
        refreshMattePreview();
        if (identity.valid() && selected_clip_ != 0 &&
            color_input_frame_request_handler_) {
            if (next_scope_request_id_ == 0) ++next_scope_request_id_;
            const auto cancel_id = next_scope_request_id_++;
            color_input_frame_request_handler_(cancel_id, selected_clip_,
                node ? node->id : color::NodeId{}, identity.timeline_frame,
                identity.delivery_epoch, identity.composition_revision,
                identity.playback_generation, graph_);
        }
        return;
    }
    const bool same_identity =
        active_color_input_identity_.delivery_epoch == identity.delivery_epoch &&
        active_color_input_identity_.composition_revision == identity.composition_revision &&
        active_color_input_identity_.playback_generation == identity.playback_generation &&
        active_color_input_identity_.timeline_frame == identity.timeline_frame;
    if ((active_color_input_request_id_ != 0 || !latest_curves_input_.isNull()) &&
        same_identity) return;
    if (next_scope_request_id_ == 0) ++next_scope_request_id_;
    const auto request_id = next_scope_request_id_++;
    active_color_input_request_id_ = request_id;
    active_color_input_identity_ = identity;
    latest_curves_input_ = {};
    refreshMattePreview();
    color_input_frame_request_handler_(request_id, selected_clip_, node->id,
        identity.timeline_frame, identity.delivery_epoch,
        identity.composition_revision,
        identity.playback_generation, graph_);
}

void ColorWorkspace::refreshMattePreview() {
    if (!matte_preview_) return;
    const auto* node = selected_node_ ? color::findNode(graph_, *selected_node_) : nullptr;
    if (!node || node->type != color::NodeType::Curves || !node->curves ||
        latest_curves_input_.isNull()) {
        matte_preview_->setPixmap({});
        matte_preview_->setText(QCoreApplication::translate("ColorWorkspace", "No frame"));
        return;
    }
    auto qualifier = node->curves->parameters.qualifier;
    qualifier.enabled = true;
    const int width = latest_curves_input_.width();
    const int height = latest_curves_input_.height();
    const int stride = width * 4;
    std::vector<std::uint8_t> rgba(static_cast<std::size_t>(stride) * height);
    for (int y = 0; y < height; ++y) {
        const auto* source = reinterpret_cast<const QRgb*>(
            latest_curves_input_.constScanLine(y));
        auto* target = rgba.data() + static_cast<std::size_t>(y) * stride;
        for (int x = 0; x < width; ++x) {
            target[x * 4] = static_cast<std::uint8_t>(qRed(source[x]));
            target[x * 4 + 1] = static_cast<std::uint8_t>(qGreen(source[x]));
            target[x * 4 + 2] = static_cast<std::uint8_t>(qBlue(source[x]));
            target[x * 4 + 3] = 255;
        }
    }
    auto coverage = creative_suite::effects::refinedTonalQualifierMatte(
        qualifier, rgba, width, height, stride);
    if (coverage.size() != static_cast<std::size_t>(width) * height) {
        matte_preview_->setPixmap({});
        matte_preview_->setText(QCoreApplication::translate("ColorWorkspace", "No frame"));
        return;
    }
    QImage matte(width, height, QImage::Format_RGB32);
    const bool highlight = matte_preview_mode_ &&
        matte_preview_mode_->currentData().toString() == QLatin1String("highlight");
    for (int y = 0; y < height; ++y) {
        const auto* source = reinterpret_cast<const QRgb*>(
            latest_curves_input_.constScanLine(y));
        auto* target = reinterpret_cast<QRgb*>(matte.scanLine(y));
        for (int x = 0; x < width; ++x) {
            const double amount = coverage[static_cast<std::size_t>(y) * width + x] / 255.0;
            if (!highlight) {
                const int value = static_cast<int>(std::lround(amount * 255.0));
                target[x] = qRgb(value, value, value);
            } else {
                const auto pixel = source[x];
                const double shade = 0.18 + amount * 0.82;
                target[x] = qRgb(static_cast<int>(qRed(pixel) * shade),
                    static_cast<int>(qGreen(pixel) * shade),
                    static_cast<int>(qBlue(pixel) * shade));
            }
        }
    }
    matte_preview_->setText({});
    matte_preview_->setPixmap(QPixmap::fromImage(matte));
}

}  // namespace ui
