#include "keyframes_page.h"

#include <QComboBox>
#include <QCoreApplication>
#include <QHBoxLayout>
#include <QLabel>
#include <QMouseEvent>
#include <QPainter>
#include <QPolygonF>
#include <QPushButton>
#include <QSignalBlocker>
#include <QSlider>
#include <QVBoxLayout>

#include <algorithm>
#include <array>
#include <cmath>
#include <functional>
#include <vector>

namespace ui {
namespace {

QString tr(const char* text) {
    return QCoreApplication::translate("KeyframesPage", text);
}

constexpr int kRulerHeight = 32;
constexpr int kRowHeight = 26;
constexpr int kTrackCount = 3;  // Master, Corrector 1, Sizing
// Notional timeline used when no clip is bound: the second ruler label sits
// 69% along and reads 26:40 at 60 fps.
constexpr double kSecondTickFraction = 0.69;
constexpr double kSecondTickSeconds = 26.0 + 40.0 / 60.0;
constexpr double kTotalSeconds = kSecondTickSeconds / kSecondTickFraction;
constexpr int kDefaultFramesPerSecond = 60;

QString formatFramesTimecode(qint64 frame, int fps_num, int fps_den) {
    const qint64 clamped = std::max<qint64>(0, frame);
    const int fps = std::max(1, static_cast<int>(std::lround(
        static_cast<double>(std::max(1, fps_num)) / std::max(1, fps_den))));
    const qint64 total_seconds = clamped / fps;
    const int ff = static_cast<int>(clamped % fps);
    const int ss = static_cast<int>(total_seconds % 60);
    const int mm = static_cast<int>((total_seconds / 60) % 60);
    const int hh = static_cast<int>(total_seconds / 3600);
    return QStringLiteral("%1:%2:%3:%4")
        .arg(hh, 2, 10, QLatin1Char('0'))
        .arg(mm, 2, 10, QLatin1Char('0'))
        .arg(ss, 2, 10, QLatin1Char('0'))
        .arg(ff, 2, 10, QLatin1Char('0'));
}

QString notionalTimecodeAt(double fraction) {
    const double seconds = std::clamp(fraction, 0.0, 1.0) * kTotalSeconds;
    const int whole = static_cast<int>(seconds);
    const int frames = static_cast<int>((seconds - whole) * kDefaultFramesPerSecond);
    return QStringLiteral("%1:%2:%3:%4")
        .arg(whole / 3600, 2, 10, QLatin1Char('0'))
        .arg(whole / 60 % 60, 2, 10, QLatin1Char('0'))
        .arg(whole % 60, 2, 10, QLatin1Char('0'))
        .arg(frames, 2, 10, QLatin1Char('0'));
}

// Timeline: a ruler, one row per track, keyframe markers and a draggable
// playhead. The Master row shows the union of the other rows' keyframes.
class KeyframesGraph final : public QWidget {
public:
    explicit KeyframesGraph(QWidget* parent) : QWidget(parent) {
        setMinimumSize(220, kRulerHeight + kTrackCount * kRowHeight + 40);
        setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        resetKeyframes();
    }

    void resetKeyframes() {
        keyframes_ = {std::vector<double>{}, std::vector<double>{0.0}, std::vector<double>{0.0}};
        playhead_ = 0.0;
        zoom_ = 0;
        filter_mode_ = 0;
        collapsed_ = false;
        publish();
        update();
    }

    void setTimelineContext(qint64 clip_start, qint64 clip_duration, int fps_num, int fps_den) {
        clip_start_ = clip_start;
        clip_duration_ = clip_duration;
        fps_num_ = std::max(1, fps_num);
        fps_den_ = std::max(1, fps_den);
        update();
    }

    void setTrackKeyframes(std::vector<double> corrector, std::vector<double> sizing) {
        keyframes_[1] = std::move(corrector);
        keyframes_[2] = std::move(sizing);
        std::sort(keyframes_[1].begin(), keyframes_[1].end());
        std::sort(keyframes_[2].begin(), keyframes_[2].end());
        publish();
        update();
    }

    void setZoom(int zoom) {
        zoom_ = std::clamp(zoom, 0, 100);
        update();
    }

    void setFilterMode(int mode) {
        filter_mode_ = std::clamp(mode, 0, 2);
        update();
    }

    void setCollapsed(bool collapsed) {
        collapsed_ = collapsed;
        update();
    }

    void setPlayheadChangedHandler(std::function<void(double, bool)> handler) {
        playhead_changed_ = std::move(handler);
    }

    // Adds a keyframe at the playhead on a track (1 = Corrector, 2 = Sizing).
    void addKeyframe(int track) {
        auto& list = keyframes_.at(static_cast<std::size_t>(track));
        const bool exists = std::any_of(list.begin(), list.end(),
            [this](double value) { return std::abs(value - playhead_) < 1e-6; });
        if (!exists) {
            list.push_back(playhead_);
            std::sort(list.begin(), list.end());
        }
        publish();
        update();
    }

    void setPlayhead(double fraction, bool from_user = false) {
        playhead_ = std::clamp(fraction, 0.0, 1.0);
        publish();
        update();
        if (playhead_changed_) playhead_changed_(playhead_, from_user);
    }

    [[nodiscard]] double playhead() const noexcept { return playhead_; }

    [[nodiscard]] QString formattedTimecode(double fraction) const {
        if (clip_duration_ > 0) {
            const qint64 frame = clip_start_ + static_cast<qint64>(std::lround(
                std::clamp(fraction, 0.0, 1.0) * static_cast<double>(clip_duration_)));
            return formatFramesTimecode(frame, fps_num_, fps_den_);
        }
        return notionalTimecodeAt(fraction);
    }

protected:
    void paintEvent(QPaintEvent*) override {
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);
        painter.fillRect(rect(), QColor("#20242a"));

        const auto [win_start, win_span] = visibleWindow();
        auto fraction_to_x = [&](double fraction) {
            return ((fraction - win_start) / win_span) * width();
        };

        // Ruler with two timecodes.
        painter.fillRect(QRectF(0, 0, width(), kRulerHeight), QColor("#1a1e24"));
        painter.setPen(QColor("#9aa4b0"));
        painter.drawText(QPointF(6.0, kRulerHeight - 8.0), formattedTimecode(win_start));
        const double second_x = width() * kSecondTickFraction;
        const double second_frac = win_start + win_span * kSecondTickFraction;
        const QString second_label = clip_duration_ > 0
            ? formattedTimecode(second_frac)
            : (zoom_ == 0 ? QStringLiteral("00:00:26:40") : notionalTimecodeAt(second_frac));
        painter.drawText(QPointF(second_x + 6.0, kRulerHeight - 8.0), second_label);
        painter.setPen(QPen(QColor("#39424e"), 1.0));
        painter.drawLine(QPointF(second_x, kRulerHeight - 10.0), QPointF(second_x, height()));

        // Determine visible tracks in order.
        std::vector<int> visible_tracks{0};
        if (!collapsed_) {
            if (filter_mode_ == 0 || filter_mode_ == 1) visible_tracks.push_back(1);
            if (filter_mode_ == 0 || filter_mode_ == 2) visible_tracks.push_back(2);
        }

        // Master row: a grey bar across the whole timeline.
        painter.fillRect(QRectF(0, kRulerHeight, width(), kRowHeight), QColor("#6b6b6b"));
        painter.setPen(QPen(QColor("#14181e"), 1.0));
        for (int row = 1; row <= static_cast<int>(visible_tracks.size()); ++row)
            painter.drawLine(QPointF(0, kRulerHeight + row * kRowHeight),
                QPointF(width(), kRulerHeight + row * kRowHeight));

        // Keyframe markers.
        painter.setPen(QPen(QColor("#14181e"), 1.0));
        painter.setBrush(QColor("#f2f5f8"));
        for (int row = 0; row < static_cast<int>(visible_tracks.size()); ++row) {
            const int track = visible_tracks[static_cast<std::size_t>(row)];
            const double y = kRulerHeight + row * kRowHeight + kRowHeight / 2.0;
            for (const double value : keyframesFor(track)) {
                const double x = fraction_to_x(value);
                if (x >= -6.0 && x <= width() + 6.0)
                    painter.drawEllipse(QPointF(x, y), 3.5, 3.5);
            }
        }

        // Playhead: red line with a flag.
        const double x = fraction_to_x(playhead_);
        painter.setPen(QPen(QColor("#e0403a"), 1.5));
        painter.drawLine(QPointF(x, 6.0), QPointF(x, height()));
        painter.setPen(Qt::NoPen);
        painter.setBrush(QColor("#e0403a"));
        painter.drawPolygon(QPolygonF({QPointF(x - 6.0, 2.0), QPointF(x + 6.0, 2.0),
            QPointF(x + 6.0, 10.0), QPointF(x, 16.0), QPointF(x - 6.0, 10.0)}));
    }

    void mousePressEvent(QMouseEvent* event) override {
        if (event->button() == Qt::LeftButton) setPlayheadFromX(event->position().x());
    }

    void mouseMoveEvent(QMouseEvent* event) override {
        if (event->buttons() & Qt::LeftButton) setPlayheadFromX(event->position().x());
    }

private:
    [[nodiscard]] std::pair<double, double> visibleWindow() const noexcept {
        const double factor = 1.0 + (zoom_ / 100.0) * 7.0;  // 1x to 8x zoom
        const double span = 1.0 / factor;
        double start = playhead_ - span * 0.5;
        start = std::clamp(start, 0.0, std::max(0.0, 1.0 - span));
        return {start, span};
    }

    void setPlayheadFromX(double x) {
        if (width() <= 0) return;
        const auto [win_start, win_span] = visibleWindow();
        const double frac = win_start + std::clamp(x / width(), 0.0, 1.0) * win_span;
        setPlayhead(frac, true);
    }

    // Master shows the union of the other tracks.
    [[nodiscard]] std::vector<double> keyframesFor(int track) const {
        if (track != 0) return keyframes_[static_cast<std::size_t>(track)];
        std::vector<double> merged = keyframes_[1];
        merged.insert(merged.end(), keyframes_[2].begin(), keyframes_[2].end());
        std::sort(merged.begin(), merged.end());
        merged.erase(std::unique(merged.begin(), merged.end(),
                         [](double a, double b) { return std::abs(a - b) < 1e-6; }),
            merged.end());
        return merged;
    }

    // Playhead and counts are exposed as properties for tests.
    void publish() {
        setProperty("playhead", playhead_);
        setProperty("keyframeCountMaster", static_cast<int>(keyframesFor(0).size()));
        setProperty("keyframeCountCorrector", static_cast<int>(keyframes_[1].size()));
        setProperty("keyframeCountSizing", static_cast<int>(keyframes_[2].size()));
    }

    std::array<std::vector<double>, kTrackCount> keyframes_;
    double playhead_ = 0.0;
    int zoom_ = 0;
    int filter_mode_ = 0;
    bool collapsed_ = false;
    qint64 clip_start_ = 0;
    qint64 clip_duration_ = 0;
    int fps_num_ = kDefaultFramesPerSecond;
    int fps_den_ = 1;
    std::function<void(double, bool)> playhead_changed_;
};

QPushButton* makeButton(QWidget* parent, const QString& text, const QString& name,
    const QString& accessible_name, int width = 22) {
    auto* button = new QPushButton(text, parent);
    button->setObjectName(name);
    button->setAccessibleName(accessible_name);
    button->setToolTip(accessible_name);
    button->setFixedSize(width, 22);
    button->setFocusPolicy(Qt::NoFocus);
    button->setFlat(true);
    return button;
}

}  // namespace

KeyframesPage::KeyframesPage(QWidget* parent) : QWidget(parent) {
    setObjectName("colorKeyframesPage");
    setStyleSheet(QStringLiteral(R"(
        QWidget#colorKeyframesPage QPushButton:checked { background: #2f5f8f; }
        QWidget#colorKeyframesPage QSlider::groove:horizontal { background: #3a424e; height: 3px; }
        QWidget#colorKeyframesPage QSlider::handle:horizontal {
            background: #9aa4b0; width: 9px; height: 9px; margin: -3px 0; border-radius: 4px;
        }
    )"));
    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(0, 0, 0, 0);
    root->setSpacing(4);

    // Header: title, track filter, zoom slider and collapse button.
    auto* header = new QHBoxLayout;
    auto* title = new QLabel(tr("Keyframes"), this);
    title->setObjectName("colorKeyframesPageTitle");
    QFont title_font = title->font();
    title_font.setBold(true);
    title->setFont(title_font);
    header->addWidget(title);
    header->addStretch();
    auto* filter = new QComboBox(this);
    filter->setObjectName("colorKeyframesFilter");
    filter->addItem(tr("All"));
    filter->addItem(tr("Corrector"));
    filter->addItem(tr("Sizing"));
    header->addWidget(filter);
    auto* zoom = new QSlider(Qt::Horizontal, this);
    zoom->setObjectName("colorKeyframesZoomSlider");
    zoom->setAccessibleName(tr("Timeline zoom"));
    zoom->setRange(0, 100);
    zoom->setValue(0);
    zoom->setFixedWidth(110);
    zoom->setFocusPolicy(Qt::NoFocus);
    header->addWidget(zoom);
    auto* collapse = makeButton(this, QStringLiteral("⇤"),
        QStringLiteral("colorKeyframesCollapseButton"), tr("Collapse"), 26);
    collapse->setCheckable(true);
    header->addWidget(collapse);
    root->addLayout(header);

    // Body: track list on the left, timeline on the right, rows aligned.
    auto* body = new QHBoxLayout;
    body->setSpacing(0);
    auto* list = new QWidget(this);
    list->setFixedWidth(190);
    auto* list_layout = new QVBoxLayout(list);
    list_layout->setContentsMargins(0, 0, 0, 0);
    list_layout->setSpacing(0);
    auto* timecode = new QLabel(notionalTimecodeAt(0.0), list);
    timecode->setObjectName("colorKeyframesTimecode");
    timecode->setAlignment(Qt::AlignCenter);
    timecode->setFixedHeight(kRulerHeight);
    QFont timecode_font = timecode->font();
    timecode_font.setPointSize(timecode_font.pointSize() + 2);
    timecode->setFont(timecode_font);
    timecode->setStyleSheet(QStringLiteral("color: #9aa4b0;"));
    list_layout->addWidget(timecode);
    auto* master = new QLabel(tr("Master"), list);
    master->setObjectName("colorKeyframesTrackMaster");
    master->setAlignment(Qt::AlignCenter);
    master->setFixedHeight(kRowHeight);
    QFont master_font = master->font();
    master_font.setBold(true);
    master->setFont(master_font);
    list_layout->addWidget(master);
    const struct { const char* name; const char* label; } tracks[] = {
        {"Corrector", "Corrector 1"}, {"Sizing", "Sizing"},
    };
    int track_index = 0;
    for (const auto& track : tracks) {
        ++track_index;
        const QString stem = QStringLiteral("colorKeyframesTrack") + QLatin1String(track.name);
        auto* row = new QWidget(list);
        row->setObjectName(stem + QStringLiteral("Row"));
        row->setFixedHeight(kRowHeight);
        auto* row_layout = new QHBoxLayout(row);
        row_layout->setContentsMargins(4, 0, 4, 0);
        row_layout->setSpacing(2);
        auto* enable = makeButton(row, QStringLiteral("●"), stem + QStringLiteral("Enable"),
            tr("Enable track"));
        enable->setCheckable(true);
        enable->setChecked(true);
        auto* lock = makeButton(row, QStringLiteral("▣"), stem + QStringLiteral("Lock"),
            tr("Lock track"));
        lock->setCheckable(true);
        auto* diamond = makeButton(row, QStringLiteral("◆"), stem + QStringLiteral("Diamond"),
            tr("Add keyframe at playhead"));
        auto* expand = makeButton(row, QStringLiteral("›"), stem + QStringLiteral("Expand"),
            tr("Expand track"));
        expand->setCheckable(true);
        for (auto* button : {enable, lock, diamond, expand}) row_layout->addWidget(button);
        row_layout->addWidget(new QLabel(tr(track.label), row), 1);
        list_layout->addWidget(row);
        connect(expand, &QPushButton::toggled, this, [expand](bool open) {
            expand->setText(open ? QStringLiteral("⌄") : QStringLiteral("›"));
        });
        const int index = track_index;
        connect(enable, &QPushButton::toggled, this, [this, index](bool checked) {
            if (!updating_ && on_track_enabled_) on_track_enabled_(index, checked);
        });
        connect(diamond, &QPushButton::clicked, this, [this, index, lock] {
            if (lock->isChecked()) return;
            if (auto* graph = dynamic_cast<KeyframesGraph*>(findChild<QWidget*>("colorKeyframesGraph"))) {
                graph->addKeyframe(index);
                if (on_add_keyframe_ && clip_duration_frames_ > 0) {
                    const qint64 local_frame = static_cast<qint64>(std::lround(
                        graph->playhead() * static_cast<double>(clip_duration_frames_)));
                    on_add_keyframe_(index, local_frame);
                }
            }
        });
    }
    list_layout->addStretch(1);
    body->addWidget(list);
    auto* graph = new KeyframesGraph(this);
    graph->setObjectName("colorKeyframesGraph");
    graph->setPlayheadChangedHandler([this, graph, timecode](double fraction, bool from_user) {
        timecode->setText(graph->formattedTimecode(fraction));
        if (from_user && on_seek_ && clip_duration_frames_ > 0) {
            const qint64 target_frame = clip_start_frame_ + static_cast<qint64>(std::lround(
                std::clamp(fraction, 0.0, 1.0) * static_cast<double>(clip_duration_frames_)));
            on_seek_(target_frame);
        }
    });
    body->addWidget(graph, 1);
    root->addLayout(body, 1);

    connect(filter, qOverload<int>(&QComboBox::currentIndexChanged), this, [this, graph](int index) {
        graph->setFilterMode(index);
        applyRowVisibility();
    });
    connect(zoom, &QSlider::valueChanged, graph, [graph](int value) {
        graph->setZoom(value);
    });
    connect(collapse, &QPushButton::toggled, this, [this, graph](bool checked) {
        collapsed_ = checked;
        graph->setCollapsed(checked);
        applyRowVisibility();
    });
}

void KeyframesPage::setTimelineContext(qint64 clip_start_frame, qint64 clip_duration_frames,
    int fps_numerator, int fps_denominator) {
    clip_start_frame_ = clip_start_frame;
    clip_duration_frames_ = std::max<qint64>(0, clip_duration_frames);
    fps_numerator_ = std::max(1, fps_numerator);
    fps_denominator_ = std::max(1, fps_denominator);
    if (auto* graph = dynamic_cast<KeyframesGraph*>(findChild<QWidget*>("colorKeyframesGraph"))) {
        graph->setTimelineContext(clip_start_frame_, clip_duration_frames_, fps_numerator_, fps_denominator_);
        if (auto* tc = findChild<QLabel*>("colorKeyframesTimecode")) {
            tc->setText(graph->formattedTimecode(graph->playhead()));
        }
    }
}

void KeyframesPage::setPlayheadFrame(qint64 timeline_frame) {
    if (clip_duration_frames_ <= 0) return;
    const double frac = std::clamp(
        static_cast<double>(timeline_frame - clip_start_frame_) /
            static_cast<double>(clip_duration_frames_),
        0.0, 1.0);
    if (auto* graph = dynamic_cast<KeyframesGraph*>(findChild<QWidget*>("colorKeyframesGraph"))) {
        graph->setPlayhead(frac, false);
    }
}

void KeyframesPage::setTrackKeyframes(std::vector<double> corrector_fractions,
    std::vector<double> sizing_fractions) {
    if (auto* graph = dynamic_cast<KeyframesGraph*>(findChild<QWidget*>("colorKeyframesGraph"))) {
        graph->setTrackKeyframes(std::move(corrector_fractions), std::move(sizing_fractions));
    }
}

void KeyframesPage::setTrackEnabledState(bool corrector_enabled, bool sizing_enabled) {
    updating_ = true;
    if (auto* btn = findChild<QPushButton*>("colorKeyframesTrackCorrectorEnable")) {
        const QSignalBlocker blocker(btn);
        btn->setChecked(corrector_enabled);
    }
    if (auto* btn = findChild<QPushButton*>("colorKeyframesTrackSizingEnable")) {
        const QSignalBlocker blocker(btn);
        btn->setChecked(sizing_enabled);
    }
    updating_ = false;
}

void KeyframesPage::setSeekRequestedHandler(std::function<void(qint64)> on_seek) {
    on_seek_ = std::move(on_seek);
}

void KeyframesPage::setAddKeyframeHandler(std::function<void(int, qint64)> on_add_keyframe) {
    on_add_keyframe_ = std::move(on_add_keyframe);
}

void KeyframesPage::setTrackEnabledChangedHandler(std::function<void(int, bool)> on_track_enabled) {
    on_track_enabled_ = std::move(on_track_enabled);
}

void KeyframesPage::applyRowVisibility() {
    const auto* filter = findChild<QComboBox*>("colorKeyframesFilter");
    const int mode = filter ? filter->currentIndex() : 0;
    if (auto* row = findChild<QWidget*>("colorKeyframesTrackCorrectorRow")) {
        row->setVisible(!collapsed_ && (mode == 0 || mode == 1));
    }
    if (auto* row = findChild<QWidget*>("colorKeyframesTrackSizingRow")) {
        row->setVisible(!collapsed_ && (mode == 0 || mode == 2));
    }
}

void KeyframesPage::restoreDefaults() {
    updating_ = true;
    for (auto* button : findChildren<QPushButton*>()) {
        if (!button->isCheckable()) continue;
        // Track enables are on by default; locks, collapse and expanders are off.
        button->setChecked(button->objectName().endsWith(QLatin1String("Enable")));
    }
    if (auto* filter = findChild<QComboBox*>("colorKeyframesFilter")) filter->setCurrentIndex(0);
    if (auto* zoom = findChild<QSlider*>("colorKeyframesZoomSlider")) zoom->setValue(0);
    collapsed_ = false;
    if (auto* graph = dynamic_cast<KeyframesGraph*>(findChild<QWidget*>("colorKeyframesGraph"))) {
        graph->resetKeyframes();
        graph->setPlayhead(0.0, false);
    }
    applyRowVisibility();
    updating_ = false;
}

}  // namespace ui
