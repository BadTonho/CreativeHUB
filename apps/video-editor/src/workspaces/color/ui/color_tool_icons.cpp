#include "workspaces/color/ui/color_tool_icons.h"

#include <QIconEngine>
#include <QPainter>
#include <QPainterPath>
#include <QPen>
#include <QPixmap>

#include <algorithm>
#include <cmath>
#include <numbers>

namespace ui {
namespace {

class ColorToolIconEngine final : public QIconEngine {
public:
    explicit ColorToolIconEngine(ColorToolIcon kind) : kind_(kind) {}

    QIconEngine* clone() const override { return new ColorToolIconEngine(kind_); }

    QString key() const override {
        return QStringLiteral("ColorToolIcon:%1").arg(static_cast<int>(kind_));
    }

    QPixmap pixmap(const QSize& size, QIcon::Mode mode,
                   QIcon::State state) override {
        QPixmap result(size);
        result.fill(Qt::transparent);
        QPainter painter(&result);
        paint(&painter, QRect(QPoint(0, 0), size), mode, state);
        return result;
    }

    void paint(QPainter* painter, const QRect& rect,
               QIcon::Mode mode, QIcon::State state) override {
        if (painter == nullptr || rect.isEmpty()) return;

        painter->save();
        painter->setRenderHint(QPainter::Antialiasing, true);

        const qreal side = std::min(rect.width(), rect.height());
        const qreal offset_x = rect.x() + (rect.width() - side) / 2.0;
        const qreal offset_y = rect.y() + (rect.height() - side) / 2.0;
        painter->translate(offset_x, offset_y);
        painter->scale(side / 24.0, side / 24.0);

        QColor stroke = state == QIcon::On
            ? QColor(QStringLiteral("#ffffff"))
            : QColor(QStringLiteral("#cfd8e3"));
        if (mode == QIcon::Disabled) stroke.setAlpha(110);

        QColor soft_fill = stroke;
        soft_fill.setAlpha(mode == QIcon::Disabled ? 40 : (state == QIcon::On ? 90 : 65));

        const QPen pen(stroke, 1.6, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
        const QPen thin_pen(stroke, 1.2, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
        painter->setPen(pen);
        painter->setBrush(Qt::NoBrush);

        switch (kind_) {
        case ColorToolIcon::CameraRaw: {
            painter->drawRoundedRect(QRectF(3.0, 7.0, 18.0, 12.0), 2.2, 2.2);
            QPainterPath bump;
            bump.moveTo(7.5, 7.0);
            bump.lineTo(9.0, 4.5);
            bump.lineTo(15.0, 4.5);
            bump.lineTo(16.5, 7.0);
            painter->drawPath(bump);
            painter->drawEllipse(QPointF(12.0, 13.0), 3.6, 3.6);
            painter->setBrush(stroke);
            painter->setPen(Qt::NoPen);
            painter->drawEllipse(QPointF(17.5, 10.0), 0.9, 0.9);
            break;
        }
        case ColorToolIcon::ColorMatch: {
            painter->drawRoundedRect(QRectF(3.0, 5.0, 18.0, 14.0), 2.0, 2.0);
            painter->setPen(Qt::NoPen);
            for (int row = 0; row < 2; ++row) {
                for (int col = 0; col < 3; ++col) {
                    const bool bright = ((row + col) % 2) == 0;
                    painter->setBrush(bright ? stroke : soft_fill);
                    painter->drawRoundedRect(
                        QRectF(5.2 + col * 4.8, 7.2 + row * 5.2, 3.6, 3.8), 0.7, 0.7);
                }
            }
            break;
        }
        case ColorToolIcon::PrimariesBars: {
            constexpr qreal xs[4] = {5.5, 9.8, 14.2, 18.5};
            constexpr qreal tops[4] = {9.0, 5.5, 12.0, 7.5};
            for (int i = 0; i < 4; ++i) {
                painter->setPen(thin_pen);
                painter->drawLine(QPointF(xs[i], 4.5), QPointF(xs[i], 19.5));
                painter->setPen(Qt::NoPen);
                painter->setBrush(stroke);
                painter->drawRoundedRect(QRectF(xs[i] - 1.4, tops[i], 2.8, 19.5 - tops[i]), 0.8, 0.8);
            }
            break;
        }
        case ColorToolIcon::HdrWheels: {
            const QPointF centers[3] = {{12.0, 7.2}, {7.3, 15.6}, {16.7, 15.6}};
            for (const auto& c : centers) {
                painter->setPen(pen);
                painter->setBrush(Qt::NoBrush);
                painter->drawEllipse(c, 3.9, 3.9);
                painter->setPen(Qt::NoPen);
                painter->setBrush(stroke);
                painter->drawEllipse(c, 1.1, 1.1);
            }
            break;
        }
        case ColorToolIcon::RgbMixer: {
            const QPointF centers[3] = {{12.0, 8.6}, {8.4, 14.8}, {15.6, 14.8}};
            painter->setPen(pen);
            painter->setBrush(soft_fill);
            for (const auto& c : centers) {
                painter->drawEllipse(c, 4.9, 4.9);
            }
            break;
        }
        case ColorToolIcon::MotionEffects: {
            painter->setPen(thin_pen);
            painter->setBrush(soft_fill);
            painter->drawRoundedRect(QRectF(4.0, 8.0, 9.0, 11.0), 1.8, 1.8);
            painter->setPen(pen);
            painter->setBrush(Qt::NoBrush);
            painter->drawRoundedRect(QRectF(10.0, 5.0, 10.0, 12.0), 2.0, 2.0);
            painter->drawLine(QPointF(3.5, 5.5), QPointF(7.5, 5.5));
            painter->drawLine(QPointF(14.0, 19.5), QPointF(19.5, 19.5));
            break;
        }
        case ColorToolIcon::Curves: {
            painter->setPen(thin_pen);
            painter->drawLine(QPointF(4.0, 4.0), QPointF(4.0, 20.0));
            painter->drawLine(QPointF(4.0, 20.0), QPointF(20.0, 20.0));
            QPainterPath curve;
            curve.moveTo(5.0, 18.5);
            curve.cubicTo(10.5, 18.5, 12.5, 5.5, 19.0, 5.5);
            painter->setPen(pen);
            painter->drawPath(curve);
            painter->setPen(Qt::NoPen);
            painter->setBrush(stroke);
            painter->drawEllipse(QPointF(9.5, 15.2), 1.4, 1.4);
            painter->drawEllipse(QPointF(14.5, 8.8), 1.4, 1.4);
            break;
        }
        case ColorToolIcon::ColorSlice: {
            const QRectF circle(4.0, 4.0, 16.0, 16.0);
            painter->setPen(Qt::NoPen);
            painter->setBrush(soft_fill);
            painter->drawPie(circle, 30 * 16, 60 * 16);
            painter->drawPie(circle, 150 * 16, 60 * 16);
            painter->drawPie(circle, 270 * 16, 60 * 16);
            painter->setPen(pen);
            painter->setBrush(Qt::NoBrush);
            painter->drawEllipse(circle);
            painter->setPen(thin_pen);
            for (int k = 0; k < 3; ++k) {
                const qreal angle = (k * 60.0 + 30.0) * std::numbers::pi / 180.0;
                const qreal dx = std::cos(angle) * 8.0;
                const qreal dy = std::sin(angle) * 8.0;
                painter->drawLine(QPointF(12.0 - dx, 12.0 - dy), QPointF(12.0 + dx, 12.0 + dy));
            }
            break;
        }
        case ColorToolIcon::ChromaWarp: {
            painter->setPen(thin_pen);
            painter->drawEllipse(QPointF(12.0, 12.0), 8.0, 8.0);
            painter->drawEllipse(QPointF(12.0, 12.0), 4.2, 4.2);
            for (int k = 0; k < 6; ++k) {
                const qreal angle = (k * 60.0) * std::numbers::pi / 180.0;
                painter->drawLine(QPointF(12.0, 12.0),
                    QPointF(12.0 + std::cos(angle) * 8.0, 12.0 + std::sin(angle) * 8.0));
            }
            painter->setPen(Qt::NoPen);
            painter->setBrush(stroke);
            painter->drawEllipse(QPointF(16.2, 9.4), 1.7, 1.7);
            painter->drawEllipse(QPointF(8.2, 14.5), 1.4, 1.4);
            break;
        }
        case ColorToolIcon::Qualifier: {
            // Eyedropper angled from bottom-left tip to top-right bulb.
            QPainterPath body;
            body.moveTo(5.0, 19.0);
            body.lineTo(7.2, 14.2);
            body.lineTo(13.8, 7.6);
            body.lineTo(16.4, 10.2);
            body.lineTo(9.8, 16.8);
            body.closeSubpath();
            painter->drawPath(body);
            painter->drawLine(QPointF(12.4, 6.2), QPointF(17.8, 11.6));
            QPainterPath bulb;
            bulb.moveTo(14.5, 6.9);
            bulb.lineTo(16.8, 4.6);
            bulb.quadTo(18.6, 3.6, 19.6, 4.6);
            bulb.quadTo(20.6, 5.6, 19.6, 7.4);
            bulb.lineTo(17.1, 9.5);
            painter->setBrush(soft_fill);
            painter->drawPath(bulb);
            break;
        }
        case ColorToolIcon::Window: {
            // Corner brackets around an ellipse.
            painter->drawEllipse(QPointF(12.0, 12.0), 5.2, 4.6);
            painter->setPen(thin_pen);
            // Top-left
            painter->drawLine(QPointF(4.0, 7.5), QPointF(4.0, 4.0));
            painter->drawLine(QPointF(4.0, 4.0), QPointF(7.5, 4.0));
            // Top-right
            painter->drawLine(QPointF(16.5, 4.0), QPointF(20.0, 4.0));
            painter->drawLine(QPointF(20.0, 4.0), QPointF(20.0, 7.5));
            // Bottom-left
            painter->drawLine(QPointF(4.0, 16.5), QPointF(4.0, 20.0));
            painter->drawLine(QPointF(4.0, 20.0), QPointF(7.5, 20.0));
            // Bottom-right
            painter->drawLine(QPointF(16.5, 20.0), QPointF(20.0, 20.0));
            painter->drawLine(QPointF(20.0, 20.0), QPointF(20.0, 16.5));
            break;
        }
        case ColorToolIcon::Tracker: {
            painter->drawEllipse(QPointF(12.0, 12.0), 6.2, 6.2);
            painter->drawLine(QPointF(12.0, 3.0), QPointF(12.0, 7.2));
            painter->drawLine(QPointF(12.0, 16.8), QPointF(12.0, 21.0));
            painter->drawLine(QPointF(3.0, 12.0), QPointF(7.2, 12.0));
            painter->drawLine(QPointF(16.8, 12.0), QPointF(21.0, 12.0));
            painter->setPen(Qt::NoPen);
            painter->setBrush(stroke);
            painter->drawEllipse(QPointF(12.0, 12.0), 1.6, 1.6);
            break;
        }
        case ColorToolIcon::SmartMask: {
            // Person silhouette + 4-point sparkle.
            painter->drawEllipse(QPointF(9.5, 8.2), 2.8, 2.8);
            QPainterPath shoulders;
            shoulders.moveTo(4.2, 19.0);
            shoulders.quadTo(4.6, 13.4, 9.5, 13.4);
            shoulders.quadTo(14.4, 13.4, 14.8, 19.0);
            painter->setBrush(soft_fill);
            painter->drawPath(shoulders);
            // 4-point magic star at top-right
            QPainterPath star;
            star.moveTo(18.0, 4.0);
            star.lineTo(18.9, 6.6);
            star.lineTo(21.5, 7.5);
            star.lineTo(18.9, 8.4);
            star.lineTo(18.0, 11.0);
            star.lineTo(17.1, 8.4);
            star.lineTo(14.5, 7.5);
            star.lineTo(17.1, 6.6);
            star.closeSubpath();
            painter->setPen(Qt::NoPen);
            painter->setBrush(stroke);
            painter->drawPath(star);
            break;
        }
        case ColorToolIcon::Blur: {
            // Water droplet
            QPainterPath drop;
            drop.moveTo(12.0, 3.5);
            drop.cubicTo(15.2, 8.2, 18.2, 11.2, 18.2, 14.4);
            drop.arcTo(QRectF(5.8, 8.2, 12.4, 12.4), 0.0, -180.0);
            drop.cubicTo(5.8, 11.2, 8.8, 8.2, 12.0, 3.5);
            painter->setBrush(soft_fill);
            painter->drawPath(drop);
            break;
        }
        case ColorToolIcon::Key: {
            // Classic key icon
            painter->drawEllipse(QPointF(7.8, 12.0), 3.8, 3.8);
            painter->drawLine(QPointF(11.6, 12.0), QPointF(20.5, 12.0));
            painter->drawLine(QPointF(16.6, 12.0), QPointF(16.6, 15.4));
            painter->drawLine(QPointF(19.6, 12.0), QPointF(19.6, 15.0));
            break;
        }
        case ColorToolIcon::InputSizing: {
            // Frame with diagonal resize arrow
            painter->drawRoundedRect(QRectF(4.0, 5.0, 16.0, 14.0), 1.8, 1.8);
            painter->setPen(thin_pen);
            painter->drawLine(QPointF(7.5, 16.0), QPointF(16.5, 8.0));
            // Top-right arrowhead
            painter->drawLine(QPointF(13.2, 8.0), QPointF(16.5, 8.0));
            painter->drawLine(QPointF(16.5, 8.0), QPointF(16.5, 11.2));
            // Bottom-left arrowhead
            painter->drawLine(QPointF(7.5, 12.8), QPointF(7.5, 16.0));
            painter->drawLine(QPointF(7.5, 16.0), QPointF(10.8, 16.0));
            break;
        }
        case ColorToolIcon::Keyframes: {
            painter->setPen(thin_pen);
            painter->drawLine(QPointF(3.0, 12.0), QPointF(21.0, 12.0));
            auto draw_diamond = [&](qreal cx, qreal r, bool filled) {
                QPainterPath d;
                d.moveTo(cx, 12.0 - r);
                d.lineTo(cx + r, 12.0);
                d.lineTo(cx, 12.0 + r);
                d.lineTo(cx - r, 12.0);
                d.closeSubpath();
                painter->setPen(pen);
                painter->setBrush(filled ? QBrush(stroke) : QBrush(soft_fill));
                painter->drawPath(d);
            };
            draw_diamond(12.0, 4.8, true);
            draw_diamond(5.2, 2.2, false);
            draw_diamond(18.8, 2.2, false);
            break;
        }
        case ColorToolIcon::Scopes: {
            painter->drawRoundedRect(QRectF(3.5, 4.5, 17.0, 15.0), 2.0, 2.0);
            QPainterPath wave;
            wave.moveTo(5.2, 13.5);
            wave.lineTo(8.0, 13.5);
            wave.lineTo(9.8, 8.0);
            wave.lineTo(12.2, 16.0);
            wave.lineTo(14.6, 10.2);
            wave.lineTo(16.4, 13.5);
            wave.lineTo(18.8, 13.5);
            painter->setPen(pen);
            painter->drawPath(wave);
            break;
        }
        case ColorToolIcon::Info: {
            painter->drawEllipse(QPointF(12.0, 12.0), 8.2, 8.2);
            painter->setPen(Qt::NoPen);
            painter->setBrush(stroke);
            painter->drawEllipse(QPointF(12.0, 7.9), 1.2, 1.2);
            painter->setPen(pen);
            painter->drawLine(QPointF(12.0, 11.2), QPointF(12.0, 16.5));
            break;
        }
        }

        painter->restore();
    }

private:
    ColorToolIcon kind_;
};

}  // namespace

QIcon colorToolIcon(ColorToolIcon kind) {
    return QIcon(new ColorToolIconEngine(kind));
}

}  // namespace ui
