#include "rgb_mixer_page.h"

#include <QCheckBox>
#include <QCoreApplication>
#include <QDoubleSpinBox>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QPainter>
#include <QPushButton>
#include <QRegularExpression>
#include <QSignalBlocker>
#include <QSlider>
#include <QVBoxLayout>

#include <cmath>

namespace ui {
namespace {

QString tr(const char* text) {
    return QCoreApplication::translate("RgbMixerPage", text);
}

constexpr double kSliderScale = 100.0;
constexpr double kMinimum = -2.0;
constexpr double kMaximum = 2.0;

// Holds the three bars of one output and paints the zero line behind them.
class BarsRow final : public QWidget {
public:
    explicit BarsRow(QWidget* parent) : QWidget(parent) {}

protected:
    void paintEvent(QPaintEvent*) override {
        QPainter painter(this);
        painter.setPen(QPen(QColor(QStringLiteral("#39424e")), 1.0));
        const int y = height() / 2;
        painter.drawLine(0, y, width(), y);
    }
};

// Pill button showing "source > destination" with two colored dots.
class RoutePill final : public QPushButton {
public:
    RoutePill(const QString& from, const QString& to, QWidget* parent)
        : QPushButton(parent), from_(from), to_(to) {
        setFixedSize(52, 22);
        setFocusPolicy(Qt::NoFocus);
    }

protected:
    void paintEvent(QPaintEvent*) override {
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);
        painter.setPen(QPen(QColor(isDown() ? QStringLiteral("#6aa3d8")
                                            : QStringLiteral("#526070")), 1.0));
        painter.setBrush(QColor(underMouse() ? QStringLiteral("#39516a")
                                             : QStringLiteral("#14181e")));
        painter.drawRoundedRect(QRectF(0.5, 0.5, width() - 1.0, height() - 1.0), 10.0, 10.0);
        painter.setPen(Qt::NoPen);
        painter.setBrush(QColor(from_));
        painter.drawEllipse(QPointF(14.0, height() / 2.0), 5.0, 5.0);
        painter.setBrush(QColor(to_));
        painter.drawEllipse(QPointF(width() - 14.0, height() / 2.0), 5.0, 5.0);
        painter.setPen(QColor(QStringLiteral("#d7e0ea")));
        painter.drawText(rect(), Qt::AlignCenter, QStringLiteral(">"));
    }

private:
    QString from_;
    QString to_;
};

QPushButton* makeIconButton(QWidget* parent, const QString& text, const QString& name,
    const QString& accessible_name, int width = 28) {
    auto* button = new QPushButton(text, parent);
    button->setObjectName(name);
    button->setAccessibleName(accessible_name);
    button->setToolTip(accessible_name);
    button->setFixedSize(width, 26);
    button->setFocusPolicy(Qt::NoFocus);
    return button;
}

struct Channel {
    const char* id;     // object-name suffix
    const char* color;  // hint-bar color
    const char* key;    // stylesheet property value
};

constexpr Channel kChannels[] = {
    {"R", "#d9423f", "r"},
    {"G", "#3fbf5a", "g"},
    {"B", "#4a5fd9", "b"},
};

}  // namespace

RgbMixerPage::RgbMixerPage(QWidget* parent) : QWidget(parent) {
    setObjectName("colorRgbMixerPage");
    setStyleSheet(QStringLiteral(R"(
        QWidget#colorRgbMixerPage QDoubleSpinBox { padding: 2px 2px; }
        QWidget#colorRgbMixerPage QSlider::groove:vertical {
            background: #14181e; border: 1px solid #39424e; border-radius: 6px; width: 16px;
        }
        QWidget#colorRgbMixerPage QSlider::handle:vertical {
            background: #e6ebf0; height: 8px; margin: 0 -3px; border-radius: 2px;
        }
        QWidget#colorRgbMixerPage QSlider[channel="r"]::handle:vertical { background: #d9423f; }
        QWidget#colorRgbMixerPage QSlider[channel="g"]::handle:vertical { background: #3fbf5a; }
        QWidget#colorRgbMixerPage QSlider[channel="b"]::handle:vertical { background: #4a5fd9; }
    )"));
    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(0, 0, 0, 0);
    root->setSpacing(6);

    auto* header = new QHBoxLayout;
    auto* title = new QLabel(tr("RGB Mixer"), this);
    title->setObjectName("colorRgbMixerTitle");
    QFont title_font = title->font();
    title_font.setBold(true);
    title->setFont(title_font);
    header->addWidget(title);
    header->addStretch();
    auto* reset_all = makeIconButton(this, QStringLiteral("↺"),
        QStringLiteral("colorRgbMixerResetButton"), tr("Reset RGB Mixer"));
    header->addWidget(reset_all);
    root->addLayout(header);

    // One column per output channel; each mixes the three input channels.
    auto* outputs = new QHBoxLayout;
    outputs->setSpacing(20);
    const struct { const char* name; const char* label; int identity; } output_specs[] = {
        {"Red", "Red Output", 0},
        {"Green", "Green Output", 1},
        {"Blue", "Blue Output", 2},
    };
    for (const auto& output : output_specs) {
        const QString output_name = QLatin1String(output.name);
        auto* column = new QVBoxLayout;
        column->setSpacing(6);

        auto* column_header = new QHBoxLayout;
        column_header->addWidget(makeIconButton(this, QStringLiteral("A"),
            QStringLiteral("colorRgbMixer%1AutoButton").arg(output_name),
            tr("Auto mix"), 24));
        column_header->addStretch();
        column_header->addWidget(new QLabel(tr(output.label), this));
        column_header->addStretch();
        auto* column_reset = makeIconButton(this, QStringLiteral("↺"),
            QStringLiteral("colorRgbMixer%1ResetButton").arg(output_name),
            tr("Reset output"), 24);
        column_header->addWidget(column_reset);
        column->addLayout(column_header);

        auto* bars = new BarsRow(this);
        auto* bars_layout = new QHBoxLayout(bars);
        bars_layout->setContentsMargins(0, 0, 0, 0);
        bars_layout->setSpacing(8);
        auto* values = new QHBoxLayout;
        values->setSpacing(8);
        for (int i = 0; i < 3; ++i) {
            const Channel& channel = kChannels[i];
            const QString suffix = output_name + QStringLiteral("Output") + QLatin1String(channel.id);
            const double default_value = i == output.identity ? 1.0 : 0.0;
            auto* slider = new QSlider(Qt::Vertical, bars);
            slider->setObjectName(QStringLiteral("colorRgbMixer%1Slider").arg(suffix));
            slider->setProperty("channel", QLatin1String(channel.key));
            slider->setRange(static_cast<int>(std::lround(kMinimum * kSliderScale)),
                static_cast<int>(std::lround(kMaximum * kSliderScale)));
            slider->setValue(static_cast<int>(std::lround(default_value * kSliderScale)));
            slider->setFixedHeight(120);
            slider->setFocusPolicy(Qt::NoFocus);
            bars_layout->addWidget(slider, 0, Qt::AlignHCenter);

            auto* cell = new QWidget(this);
            auto* cell_layout = new QVBoxLayout(cell);
            cell_layout->setContentsMargins(0, 0, 0, 0);
            cell_layout->setSpacing(1);
            auto* box = new QDoubleSpinBox(cell);
            box->setObjectName(QStringLiteral("colorRgbMixer%1Value").arg(suffix));
            box->setRange(kMinimum, kMaximum);
            box->setDecimals(2);
            box->setValue(default_value);
            box->setButtonSymbols(QAbstractSpinBox::NoButtons);
            box->setAlignment(Qt::AlignCenter);
            box->setFixedWidth(48);
            box->setKeyboardTracking(false);
            box->setProperty("defaultValue", default_value);
            cell_layout->addWidget(box);
            auto* hint = new QFrame(cell);
            hint->setFixedHeight(3);
            hint->setStyleSheet(QStringLiteral(
                "QFrame { border: none; border-radius: 1px; background: %1; }")
                    .arg(QLatin1String(channel.color)));
            cell_layout->addWidget(hint);
            values->addWidget(cell);

            // Bar and field mirror each other.
            connect(slider, &QSlider::valueChanged, box,
                [box](int value) { box->setValue(value / kSliderScale); });
            connect(box, qOverload<double>(&QDoubleSpinBox::valueChanged), slider,
                [slider](double value) {
                    slider->setValue(static_cast<int>(std::lround(value * kSliderScale)));
                });
        }
        column->addWidget(bars, 1);
        column->addLayout(values);
        outputs->addLayout(column, 1);
        connect(column_reset, &QPushButton::clicked, this, [this, output_name] {
            for (auto* box : findChildren<QDoubleSpinBox*>(QRegularExpression(
                     QStringLiteral("^colorRgbMixer%1Output[RGB]Value$").arg(output_name))))
                box->setValue(box->property("defaultValue").toDouble());
        });
    }
    root->addLayout(outputs, 1);

    // Footer: route shortcuts on the left, options on the right.
    auto* footer = new QHBoxLayout;
    footer->setSpacing(8);
    const struct {
        const char* object; const char* label; const char* from; const char* to;
        const char* first_out; const char* second_out;
    } routes[] = {
        {"colorRgbMixerRouteRedGreenButton", "Red to Green", "#d9423f", "#3fbf5a", "Red", "Green"},
        {"colorRgbMixerRouteGreenBlueButton", "Green to Blue", "#3fbf5a", "#4a5fd9", "Green", "Blue"},
        {"colorRgbMixerRouteBlueRedButton", "Blue to Red", "#4a5fd9", "#d9423f", "Blue", "Red"},
    };
    for (const auto& route : routes) {
        auto* pill = new RoutePill(QLatin1String(route.from), QLatin1String(route.to), this);
        pill->setObjectName(QLatin1String(route.object));
        pill->setAccessibleName(tr(route.label));
        pill->setToolTip(tr(route.label));
        const QString first_out = QLatin1String(route.first_out);
        const QString second_out = QLatin1String(route.second_out);
        connect(pill, &QPushButton::clicked, this, [this, first_out, second_out] {
            swapOutputs(first_out, second_out);
        });
        footer->addWidget(pill);
    }
    footer->addStretch();
    auto* monochrome = new QCheckBox(tr("Monochrome"), this);
    monochrome->setObjectName("colorRgbMixerMonochrome");
    footer->addWidget(monochrome);
    auto* preserve = new QCheckBox(tr("Preserve Luminance"), this);
    preserve->setObjectName("colorRgbMixerPreserveLuminance");
    preserve->setChecked(true);
    footer->addWidget(preserve);
    root->addLayout(footer);

    connect(reset_all, &QPushButton::clicked, this, [this] { restoreDefaults(); });

    for (auto* box : findChildren<QDoubleSpinBox*>()) {
        connect(box, qOverload<double>(&QDoubleSpinBox::valueChanged), this, [this](double) {
            if (!updating_) emitEffect();
        });
    }
    connect(monochrome, &QCheckBox::toggled, this, [this](bool) {
        if (!updating_) emitEffect();
    });
    connect(preserve, &QCheckBox::toggled, this, [this](bool) {
        if (!updating_) emitEffect();
    });
}

void RgbMixerPage::setEffectChangedHandler(
    std::function<void(const creative_suite::effects::EffectInstance&)> on_changed) {
    on_changed_ = std::move(on_changed);
}

void RgbMixerPage::setEffect(const creative_suite::effects::EffectInstance& effect) {
    if (effect.id != "video.rgb_mixer") return;
    updating_ = true;
    auto set_weight = [this](const QString& suffix, double value) {
        if (auto* box = findChild<QDoubleSpinBox*>(QStringLiteral("colorRgbMixer%1Value").arg(suffix))) {
            const QSignalBlocker blocker(box);
            box->setValue(value);
        }
        if (auto* slider = findChild<QSlider*>(QStringLiteral("colorRgbMixer%1Slider").arg(suffix))) {
            const QSignalBlocker blocker(slider);
            slider->setValue(static_cast<int>(std::lround(value * kSliderScale)));
        }
    };
    using creative_suite::effects::parameterValue;
    set_weight(QStringLiteral("RedOutputR"), parameterValue(effect, "rr"));
    set_weight(QStringLiteral("RedOutputG"), parameterValue(effect, "rg"));
    set_weight(QStringLiteral("RedOutputB"), parameterValue(effect, "rb"));
    set_weight(QStringLiteral("GreenOutputR"), parameterValue(effect, "gr"));
    set_weight(QStringLiteral("GreenOutputG"), parameterValue(effect, "gg"));
    set_weight(QStringLiteral("GreenOutputB"), parameterValue(effect, "gb"));
    set_weight(QStringLiteral("BlueOutputR"), parameterValue(effect, "br"));
    set_weight(QStringLiteral("BlueOutputG"), parameterValue(effect, "bg"));
    set_weight(QStringLiteral("BlueOutputB"), parameterValue(effect, "bb"));
    if (auto* mono = findChild<QCheckBox*>("colorRgbMixerMonochrome")) {
        const QSignalBlocker blocker(mono);
        mono->setChecked(parameterValue(effect, "monochrome") >= 0.5);
    }
    if (auto* pres = findChild<QCheckBox*>("colorRgbMixerPreserveLuminance")) {
        const QSignalBlocker blocker(pres);
        pres->setChecked(parameterValue(effect, "preserve_luminance") >= 0.5);
    }
    updating_ = false;
}

void RgbMixerPage::swapOutputs(const QString& first_output, const QString& second_output) {
    updating_ = true;
    for (const char* ch : {"R", "G", "B"}) {
        const QString c = QLatin1String(ch);
        auto* a = findChild<QDoubleSpinBox*>(QStringLiteral("colorRgbMixer%1Output%2Value").arg(first_output, c));
        auto* b = findChild<QDoubleSpinBox*>(QStringLiteral("colorRgbMixer%1Output%2Value").arg(second_output, c));
        if (a && b) {
            const double va = a->value();
            const double vb = b->value();
            a->setValue(vb);
            b->setValue(va);
        }
    }
    updating_ = false;
    emitEffect();
}

void RgbMixerPage::emitEffect() {
    if (!on_changed_) return;
    auto val = [this](const char* name, double fallback) {
        if (auto* box = findChild<QDoubleSpinBox*>(QLatin1String(name))) return box->value();
        return fallback;
    };
    auto eff = creative_suite::effects::makeDefaultInstance("video.rgb_mixer");
    auto set = [&](std::string_view key, double v) {
        (void)creative_suite::effects::setParameterValue(eff, key, v);
    };
    set("rr", val("colorRgbMixerRedOutputRValue", 1.0));
    set("rg", val("colorRgbMixerRedOutputGValue", 0.0));
    set("rb", val("colorRgbMixerRedOutputBValue", 0.0));
    set("gr", val("colorRgbMixerGreenOutputRValue", 0.0));
    set("gg", val("colorRgbMixerGreenOutputGValue", 1.0));
    set("gb", val("colorRgbMixerGreenOutputBValue", 0.0));
    set("br", val("colorRgbMixerBlueOutputRValue", 0.0));
    set("bg", val("colorRgbMixerBlueOutputGValue", 0.0));
    set("bb", val("colorRgbMixerBlueOutputBValue", 1.0));
    if (auto* mono = findChild<QCheckBox*>("colorRgbMixerMonochrome"))
        set("monochrome", mono->isChecked() ? 1.0 : 0.0);
    if (auto* pres = findChild<QCheckBox*>("colorRgbMixerPreserveLuminance"))
        set("preserve_luminance", pres->isChecked() ? 1.0 : 0.0);
    on_changed_(eff);
}

void RgbMixerPage::restoreDefaults() {
    updating_ = true;
    for (auto* box : findChildren<QDoubleSpinBox*>())
        box->setValue(box->property("defaultValue").toDouble());
    if (auto* monochrome = findChild<QCheckBox*>("colorRgbMixerMonochrome"))
        monochrome->setChecked(false);
    if (auto* preserve = findChild<QCheckBox*>("colorRgbMixerPreserveLuminance"))
        preserve->setChecked(true);
    updating_ = false;
    emitEffect();
}

}  // namespace ui
