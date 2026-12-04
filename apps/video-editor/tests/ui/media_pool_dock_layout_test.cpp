#include "main_window/main_window.h"
#include "ui/preview/preview_widget.h"
#include "ui/workspace/workspace_host.h"
#include "ui/workspace/workspace_page_id.h"
#include "media/video_frame.h"

#include <QRect>
#include <QAction>
#include <QApplication>
#include <QDockWidget>
#include <QDir>
#include <QDebug>
#include <QEventLoop>
#include <QMenuBar>
#include <QSettings>
#include <QStatusBar>
#include <QTemporaryDir>
#include <QTimer>
#include <QToolBar>
#include <QToolButton>

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <stdexcept>

namespace {

void require(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

void settleLayout() {
    for (int index = 0; index < 10; ++index) {
        QApplication::processEvents(QEventLoop::AllEvents);
    }
}

int dockWorkspaceBottom(QMainWindow& window) {
    auto* status_bar = window.statusBar();
    return status_bar != nullptr && status_bar->isVisible()
        ? status_bar->geometry().top() - 1
        : window.contentsRect().bottom();
}

int dockWorkspaceTop(QMainWindow& window) {
    auto* menu_bar = window.menuBar();
    int top = menu_bar != nullptr && menu_bar->isVisible()
        ? menu_bar->geometry().bottom() + 1
        : window.contentsRect().top();
    for (auto* toolbar : window.findChildren<QToolBar*>()) {
        if (toolbar == nullptr || toolbar->isHidden() ||
            window.toolBarArea(toolbar) != Qt::TopToolBarArea) {
            continue;
        }
        top = std::max(top,
            toolbar->mapTo(&window, QPoint(0, toolbar->height())).y());
    }
    return top;
}

void waitForWidthPersistence(int delay_ms = 180) {
    QEventLoop loop;
    QTimer::singleShot(delay_ms, &loop, &QEventLoop::quit);
    loop.exec();
    settleLayout();
}

void captureLayout(MainWindow& window, const QString& name) {
    const auto path = qEnvironmentVariable("CREATIVE_SUITE_LAYOUT_TEST_CAPTURE_DIR");
    if (path.isEmpty()) return;
    QDir directory(path);
    require(directory.mkpath(QStringLiteral(".")), "Cannot create layout capture directory.");
    require(window.grab().save(directory.filePath(name + QStringLiteral(".png"))),
            "Cannot save layout capture.");
}

struct Docks {
    QDockWidget* bins = nullptr;
    QDockWidget* media = nullptr;
    QDockWidget* preview = nullptr;
    QDockWidget* inspector = nullptr;
    QDockWidget* timeline = nullptr;
    QDockWidget* toolbox = nullptr;
    QDockWidget* favorites = nullptr;
    QDockWidget* effects = nullptr;
    QToolButton* expand = nullptr;
    QToolButton* inspector_expand = nullptr;
};

Docks findDocks(QWidget& window) {
    return {
        window.findChild<QDockWidget*>("binsDock"),
        window.findChild<QDockWidget*>("mediaDock"),
        window.findChild<QDockWidget*>("previewDock"),
        window.findChild<QDockWidget*>("inspectorDock"),
        window.findChild<QDockWidget*>("timelineDock"),
        window.findChild<QDockWidget*>("toolboxDock"),
        window.findChild<QDockWidget*>("favoritesDock"),
        window.findChild<QDockWidget*>("effectsDock"),
        window.findChild<QToolButton*>("mediaPoolExpandButton"),
        window.findChild<QToolButton*>("inspectorExpandButton")};
}

void requireAllPanelsVisible(const Docks& docks) {
    require(docks.bins != nullptr && docks.media != nullptr &&
                docks.preview != nullptr && docks.inspector != nullptr &&
                docks.timeline != nullptr,
            "One or more Media Pool, Preview, Inspector, or Timeline docks are missing.");
    require(docks.bins->isVisible() && docks.media->isVisible() &&
                docks.preview->isVisible() && docks.inspector->isVisible() &&
                docks.timeline->isVisible(),
            "Changing dock expansion must not hide any editor dock.");
}

void requireInspectorExpandedGeometry(const Docks& docks) {
    requireAllPanelsVisible(docks);
    require(docks.inspector->y() <= docks.preview->y() + 2 &&
                docks.inspector->geometry().bottom() >=
                    docks.timeline->geometry().bottom() - 24,
            "The expanded Inspector must span the full dock workspace height.");
    require(docks.timeline->y() > docks.preview->y(),
            "The Timeline must remain below Preview when Inspector is expanded.");
    const bool media_expanded = docks.expand->isChecked();
    if ((!media_expanded && docks.timeline->x() > docks.media->x() + 2) ||
        docks.timeline->geometry().right() > docks.inspector->x() + 2) {
        QString geometries;
        QDebug(&geometries) << "Timeline/Media/Inspector:" << docks.timeline->geometry()
                           << docks.media->geometry() << docks.inspector->geometry()
                           << "Minimum Timeline/Inspector/window:" << docks.timeline->minimumSize()
                           << docks.timeline->minimumSizeHint() << docks.inspector->minimumSize()
                           << docks.inspector->minimumSizeHint() << docks.inspector->window()->minimumSize();
        std::cerr << geometries.toStdString() << '\n';
    }
    require((media_expanded
                 ? docks.timeline->x() >= docks.media->geometry().right()
                 : docks.timeline->x() <= docks.media->x() + 2) &&
                docks.timeline->geometry().right() <= docks.inspector->x() + 2,
            "Inspector-only expansion must keep Timeline below Media Pool and Preview without an empty left column.");
    if (!media_expanded) {
        if (std::abs(docks.media->geometry().bottom() -
                     docks.preview->geometry().bottom()) > 3 ||
            docks.timeline->y() <= docks.media->geometry().bottom() ||
            docks.timeline->y() > docks.media->geometry().bottom() + 12) {
            QString geometries;
            const auto* main_window =
                static_cast<const MainWindow*>(docks.media->window());
            QDebug(&geometries) << "Inspector-only Media/Preview/Timeline/window:"
                               << docks.media->geometry() << docks.preview->geometry()
                               << docks.timeline->geometry()
                               << main_window->contentsRect()
                               << "Preview area:" << main_window->dockWidgetArea(docks.preview)
                               << "Lower-right owner:"
                               << main_window->corner(Qt::BottomRightCorner);
            std::cerr << geometries.toStdString() << '\n';
        }
        require(std::abs(docks.media->geometry().bottom() -
                         docks.preview->geometry().bottom()) <= 3 &&
                    docks.timeline->y() > docks.media->geometry().bottom() &&
                    docks.timeline->y() <= docks.media->geometry().bottom() + 12,
                "Inspector-only expansion must not leave unused space below Media Pool.");
    }
}

void requireExpandedGeometry(const Docks& docks) {
    requireAllPanelsVisible(docks);
    require(docks.bins->x() == docks.media->x() &&
                docks.bins->y() < docks.media->y(),
            "Bins and Media must remain stacked together in the left column.");
    require(docks.timeline->x() >= docks.media->x() + docks.media->width() - 1,
            "The Timeline must move to the right of the full-height Media Pool.");
    require(docks.media->geometry().bottom() >=
                docks.timeline->geometry().bottom() - 24,
            "The Media Pool column must extend to the bottom of the window.");
    require(docks.preview->x() >= docks.media->x() + docks.media->width() - 1 &&
                docks.inspector->x() >= docks.preview->x(),
            "Preview and Inspector must remain arranged to the right of Media Pool.");
    require(docks.timeline->y() > docks.preview->y(),
            "The Timeline must remain below Preview in the expanded layout.");
    if (docks.inspector_expand == nullptr ||
        !docks.inspector_expand->isChecked()) {
        require(docks.timeline->y() > docks.inspector->y(),
                "The Timeline must remain below Inspector unless it is expanded.");
    }
}

void requirePreviewAndInspectorUnchanged(
    const Docks& docks,
    const QRect& preview_geometry,
    const QRect& inspector_geometry) {
    const auto near_rect = [](const QRect& actual, const QRect& expected) {
        return std::abs(actual.x() - expected.x()) <= 8 &&
            std::abs(actual.y() - expected.y()) <= 6 &&
            std::abs(actual.width() - expected.width()) <= 8 &&
            std::abs(actual.height() - expected.height()) <= 6;
    };
    require(near_rect(docks.preview->geometry(), preview_geometry),
            "Expanding the Media Pool must not move or resize the Preview.");
    require(near_rect(docks.inspector->geometry(), inspector_geometry),
            "Expanding the Media Pool must not move or resize the Inspector.");
}

void requirePreviewUnchanged(const Docks& docks, const QRect& preview_geometry) {
    const auto actual = docks.preview->geometry();
    // Merging Preview into the upper-left dock tree removes the central
    // widget's one-pixel area and one five-pixel outer separator.
    const int horizontal_tolerance = 12;
    if (std::abs(actual.x() - preview_geometry.x()) > horizontal_tolerance ||
        std::abs(actual.y() - preview_geometry.y()) > 6 ||
        std::abs(actual.width() - preview_geometry.width()) > horizontal_tolerance ||
        std::abs(actual.height() - preview_geometry.height()) > 6) {
        QString geometries;
        QDebug(&geometries) << "Preview expected/actual:" << preview_geometry << actual;
        std::cerr << geometries.toStdString() << '\n';
    }
    require(std::abs(actual.x() - preview_geometry.x()) <= horizontal_tolerance &&
                std::abs(actual.y() - preview_geometry.y()) <= 6 &&
                std::abs(actual.width() - preview_geometry.width()) <= horizontal_tolerance &&
                std::abs(actual.height() - preview_geometry.height()) <= 6,
            "Expanding the Inspector must not move or resize the Preview.");
}

void requireMediaPoolGeometryUnchanged(
    const Docks& docks,
    const QRect& bins_geometry,
    const QRect& media_geometry) {
    require(docks.expand != nullptr && !docks.expand->isChecked(),
            "The Media Pool expansion action changed while only Inspector was toggled.");
    const auto near_rect = [](const QRect& actual, const QRect& expected) {
        return std::abs(actual.x() - expected.x()) <= 8 &&
            std::abs(actual.y() - expected.y()) <= 8 &&
            std::abs(actual.width() - expected.width()) <= 8 &&
            std::abs(actual.height() - expected.height()) <= 8;
    };
    if (!near_rect(docks.bins->geometry(), bins_geometry) ||
        !near_rect(docks.media->geometry(), media_geometry)) {
        QString geometries;
        QDebug(&geometries) << "Bins expected/actual:" << bins_geometry << docks.bins->geometry()
                           << "Media expected/actual:" << media_geometry << docks.media->geometry();
        std::cerr << geometries.toStdString() << '\n';
    }
    require(near_rect(docks.bins->geometry(), bins_geometry) &&
                near_rect(docks.media->geometry(), media_geometry),
            "Expanding Inspector changed the Media Pool dock geometry.");
}

void requireMediaPoolNotExpanded(const Docks& docks) {
    require(docks.expand != nullptr && !docks.expand->isChecked(),
            "The Media Pool expansion action changed while only Inspector was toggled.");
    require(docks.media->geometry().bottom() <
                docks.timeline->geometry().bottom() - 24,
            "Inspector-only expansion stretched the Media Pool to full height.");
}

void requirePreviewAspect(
    const QRect& area,
    const QRect& canvas,
    double expected_aspect,
    const char* message) {
    require(area.isValid() && canvas.isValid(), message);
    const double actual_aspect = static_cast<double>(canvas.width()) /
        static_cast<double>(canvas.height());
    require(std::abs(actual_aspect - expected_aspect) < 0.015, message);
    require(std::abs((canvas.left() + canvas.right()) -
                     (area.left() + area.right())) <= 2,
            "The Preview canvas must remain horizontally centered.");
}

void verifyPreviewSideDockAspect(MainWindow& window) {
    auto* preview = window.findChild<PreviewWidget*>("sharedPreviewWidget");
    auto* area = window.findChild<QWidget*>("previewCanvasArea");
    auto* host_widget = window.findChild<QWidget*>("workspaceHost");
    auto* host = static_cast<ui::WorkspaceHost*>(host_widget);
    const auto docks = findDocks(window);
    require(preview != nullptr && area != nullptr && host_widget != nullptr,
            "The Edit Preview aspect layout is missing.");
    require(preview->parentWidget() == area,
            "Edit must keep the shared Preview inside its canvas area.");

    const auto applyFrame = [preview](int width, int height) {
        auto frame = std::make_shared<media::VideoFrame>();
        frame->width = width;
        frame->height = height;
        frame->stride = width * 4;
        frame->rgba_pixels.resize(static_cast<std::size_t>(frame->stride) *
                                  static_cast<std::size_t>(height));
        preview->setFrame(std::move(frame));
        settleLayout();
    };
    const auto verify = [area, preview](double aspect) {
        const auto canvas = preview->geometry();
        if (!canvas.isValid() || std::abs(static_cast<double>(canvas.width()) /
                                          static_cast<double>(canvas.height()) - aspect) >= 0.015) {
            QString geometry;
            const auto payload = preview->currentPayload();
            QDebug(&geometry) << "Aspect/area/canvas/payload/expected:"
                              << area->rect() << canvas << payload.width()
                              << payload.height() << aspect;
            std::cerr << geometry.toStdString() << '\n';
        }
        requirePreviewAspect(area->rect(), canvas, aspect,
                             "The Preview canvas does not match the project aspect ratio.");
    };

    const auto dockPreviewOnSide = [&window, &docks, &applyFrame, &verify](
        Qt::DockWidgetArea side, bool outermost) {
        const bool had_saved_side_width = QSettings().contains(
            "workspace/preview_side_media_pool_width");
        const bool leaving_side_layout = !outermost && QSettings().value(
            "workspace/preview_side_panel_widths_active", false).toBool();
        const int expected_normal_media_width = QSettings().value(
            "workspace/preview_side_saved_media_pool_width", 0).toInt();
        window.addDockWidget(side, docks.preview);
        if (side == Qt::LeftDockWidgetArea) {
            window.splitDockWidget(
                outermost ? docks.preview : docks.bins,
                outermost ? docks.bins : docks.preview,
                Qt::Horizontal);
        } else {
            window.splitDockWidget(
                outermost ? docks.inspector : docks.preview,
                outermost ? docks.preview : docks.inspector,
                Qt::Horizontal);
        }
        settleLayout();
        require(window.dockWidgetArea(docks.preview) == side,
                "The Preview must remain dockable in either side area.");
        require(docks.preview->isVisible() && docks.timeline->isVisible(),
                "Docking the Preview must not hide Preview or Timeline.");
        const auto corner = side == Qt::LeftDockWidgetArea
            ? Qt::BottomLeftCorner : Qt::BottomRightCorner;
        require(window.corner(corner) ==
                    (outermost ? side : Qt::BottomDockWidgetArea),
                "Only an outermost Preview dock may own the lower corner.");
        const auto saved_side = QSettings().value(
            "workspace/preview_side_dock_area", -1).toInt();
        require(saved_side == (outermost ? static_cast<int>(side) : -1),
                "Only an outermost Preview dock may persist full-height mode.");
        if (leaving_side_layout) {
            waitForWidthPersistence();
            require(expected_normal_media_width > 0 &&
                        std::abs(std::max(docks.bins->width(), docks.media->width()) -
                                 expected_normal_media_width) <= 24,
                    "Leaving the side layout must restore the normal Media Pool width.");
        }
        const auto window_edge = window.contentsRect();
        const auto preview_rect = QRect(
            docks.preview->mapTo(&window, QPoint(0, 0)),
            docks.preview->size());
        if (outermost) {
            require(side == Qt::LeftDockWidgetArea
                        ? preview_rect.left() <= window_edge.left() + 16
                        : preview_rect.right() >= window_edge.right() - 16,
                    "A full-height Preview must touch the matching outer window edge.");
            require(docks.preview->geometry().bottom() >=
                        docks.timeline->geometry().bottom() - 24,
                    "An outermost Preview must extend beside the bottom Timeline.");
        } else {
            require(docks.preview->geometry().bottom() <
                        docks.timeline->geometry().bottom() - 24,
                    "An internal side Preview must keep its normal height.");
        }
        if (outermost) {
            const auto* media_action = window.findChild<QAction*>(
                "mediaPoolGroupAction");
            const bool media_active = media_action != nullptr &&
                media_action->isChecked();
            applyFrame(9, 16);
            verify(9.0 / 16.0);
            const QRect current_preview_rect(
                docks.preview->mapTo(&window, QPoint(0, 0)),
                docks.preview->size());
            const bool preview_fills_height =
                current_preview_rect.top() <= dockWorkspaceTop(window) + 16 &&
                current_preview_rect.bottom() >= dockWorkspaceBottom(window) - 16;
            if (preview_fills_height) {
                require(QSettings().value(
                            "workspace/preview_side_panel_widths_active", false)
                            .toBool(),
                        "A full-height Preview must preserve the panel widths from before side docking.");
                const int initial_cap = window.contentsRect().width() / 4;
                if (media_active && !had_saved_side_width) {
                    require(std::max(docks.bins->width(), docks.media->width()) <=
                                initial_cap + 20,
                            "The Media Pool must start within the 25% width target when Preview moves to an outer edge.");
                    window.resizeDocks(
                        {docks.bins, docks.media},
                        {std::max(120, initial_cap - 60),
                         std::max(120, initial_cap - 60)},
                        Qt::Horizontal);
                    settleLayout();
                    require(std::max(docks.bins->width(), docks.media->width()) <
                                initial_cap,
                            "The Media Pool divider must allow a width below the initial 25% target.");
                    window.resizeDocks(
                        {docks.bins, docks.media},
                        {initial_cap + 90, initial_cap + 90},
                        Qt::Horizontal);
                    settleLayout();
                    waitForWidthPersistence();
                    const int adjusted_width =
                        std::max(docks.bins->width(), docks.media->width());
                    require(adjusted_width > initial_cap + 20,
                            "The Media Pool divider must allow a width above the initial 25% target.");
                    require(QSettings().value(
                                "workspace/preview_side_media_pool_width").toInt() ==
                                adjusted_width,
                            "The manually adjusted Media Pool width must be persisted.");
                }
            }
            window.resize(1280, 900);
            settleLayout();
            verify(9.0 / 16.0);
            applyFrame(16, 9);
            verify(16.0 / 9.0);
            window.resize(1920, 1080);
            settleLayout();
            verify(16.0 / 9.0);
        }
    };

    const bool bins_visible = docks.bins->isVisible();
    const bool media_visible = docks.media->isVisible();
    const bool inspector_visible = docks.inspector->isVisible();
    const bool timeline_visible = docks.timeline->isVisible();
    require(preview->minimumSize() == QSize(0, 0),
            "Edit must let the Preview scale below its non-Edit minimum size.");
    window.resize(1920, 1080);
    applyFrame(9, 16);
    verify(9.0 / 16.0);
    const auto left_space = preview->x();
    const auto right_space = area->width() - preview->geometry().right() - 1;
    require(std::abs(left_space - right_space) <= 2,
            "The portrait Preview must have equal invisible side spaces.");

    window.resize(1280, 900);
    settleLayout();
    verify(9.0 / 16.0);
    applyFrame(16, 9);
    verify(16.0 / 9.0);
    window.resize(1920, 1080);
    settleLayout();
    verify(16.0 / 9.0);

    preview->clearFrame(QStringLiteral("Preview placeholder"));
    settleLayout();
    require(preview->geometry() == area->rect(),
            "Without a frame, the Preview placeholder must use the available canvas area.");

    dockPreviewOnSide(Qt::LeftDockWidgetArea, false);
    dockPreviewOnSide(Qt::LeftDockWidgetArea, true);
    dockPreviewOnSide(Qt::RightDockWidgetArea, false);
    dockPreviewOnSide(Qt::RightDockWidgetArea, true);

    host->setPage(ui::WorkspacePageId::Fusion);
    settleLayout();
    require(preview->minimumSize() == QSize(320, 180),
            "Fusion must retain the Preview's existing minimum size.");
    require(!area->property("previewAspectConstrained").toBool(),
            "Fusion must disable the Edit Preview aspect constraint.");
    host->setPage(ui::WorkspacePageId::Edit);
    settleLayout();
    require(preview->minimumSize() == QSize(0, 0),
            "Returning to Edit must restore unconstrained Preview sizing.");
    require(docks.bins->isVisible() == bins_visible &&
                docks.media->isVisible() == media_visible &&
                docks.inspector->isVisible() == inspector_visible &&
                docks.timeline->isVisible() == timeline_visible,
            "Docking the Preview must preserve the other docks' visibility.");
}

void verifyEffectsPreviewSideLayout() {
    for (const auto side : {Qt::LeftDockWidgetArea, Qt::RightDockWidgetArea}) {
        QSettings().clear();
        MainWindow window;
        window.setDockOptions(window.dockOptions() & ~QMainWindow::AnimatedDocks);
        window.showNormal();
        window.resize(1920, 1080);
        settleLayout();
        const auto docks = findDocks(window);
        auto* effects_action = window.findChild<QAction*>("effectsGroupAction");
        require(effects_action != nullptr && docks.toolbox != nullptr &&
                    docks.effects != nullptr,
                "The Effects group or Preview docking controls are missing.");
        effects_action->trigger();
        settleLayout();
        require(docks.toolbox->isVisible() && docks.effects->isVisible() &&
                    docks.preview->isVisible() && docks.timeline->isVisible(),
                "Activating Effects must keep the side Preview and Timeline visible.");
        waitForWidthPersistence();
        const int normal_effects_width =
            docks.toolbox->width() + docks.effects->width();
        window.removeDockWidget(docks.preview);
        if (side == Qt::LeftDockWidgetArea) {
            window.removeDockWidget(docks.toolbox);
            window.removeDockWidget(docks.favorites);
            window.removeDockWidget(docks.effects);
            window.addDockWidget(side, docks.preview);
            window.addDockWidget(side, docks.toolbox);
            window.splitDockWidget(docks.preview, docks.toolbox, Qt::Horizontal);
            window.addDockWidget(side, docks.effects);
            window.splitDockWidget(docks.toolbox, docks.effects, Qt::Horizontal);
            window.addDockWidget(side, docks.favorites);
            window.splitDockWidget(docks.toolbox, docks.favorites, Qt::Vertical);
            docks.toolbox->show();
            docks.favorites->show();
            docks.effects->show();
        } else {
            window.addDockWidget(side, docks.preview);
            window.splitDockWidget(docks.inspector, docks.preview, Qt::Horizontal);
        }
        docks.preview->show();
        docks.timeline->show();
        settleLayout();
        require(window.dockWidgetArea(docks.preview) == side &&
                    !docks.preview->isHidden() && !docks.timeline->isHidden(),
                "The Effects layout must keep Preview and Timeline visible on either side.");
        const auto client = window.contentsRect();
        const QRect preview_rect(docks.preview->mapTo(&window, QPoint(0, 0)),
                                 docks.preview->size());
        const bool fills_height = preview_rect.top() <= dockWorkspaceTop(window) + 16 &&
            preview_rect.bottom() >= dockWorkspaceBottom(window) - 16;
        require(fills_height,
                "The Effects Preview must fill the dock workspace height at an outer edge.");
        int custom_side_width = 0;
        if (fills_height) {
            const int initial_width =
                docks.toolbox->width() + docks.effects->width();
            const int initial_cap = client.width() / 4;
            require(initial_width <= initial_cap + 20,
                    "The Effects group must start within the 25% width target when Preview moves to an outer edge.");
            require(QSettings().value(
                        "workspace/preview_side_panel_widths_active", false)
                        .toBool(),
                    "The Effects layout must retain its original widths while Preview is on an outer edge.");
            require(QSettings().value(
                        "workspace/preview_side_saved_toolbox_width", 0).toInt() > 0 &&
                        QSettings().value(
                            "workspace/preview_side_saved_effects_width", 0).toInt() > 0,
                    "The Effects layout must save both normal widths before side docking.");
            window.resizeDocks(
                {docks.toolbox, docks.effects},
                {std::max(20, initial_cap / 2 - 40),
                 std::max(30, initial_cap / 2 - 20)},
                Qt::Horizontal);
            settleLayout();
            require(docks.toolbox->width() + docks.effects->width() < initial_cap,
                    "The Effects dividers must allow a width below the initial 25% target.");
            window.resizeDocks(
                {docks.toolbox, docks.effects},
                {initial_cap / 2 + 100, initial_cap / 2 + 100},
                Qt::Horizontal);
            settleLayout();
            waitForWidthPersistence();
            custom_side_width = docks.toolbox->width() + docks.effects->width();
            require(custom_side_width > initial_cap + 20,
                    "The Effects dividers must allow a width above the initial 25% target.");
            require(QSettings().value(
                        "workspace/preview_side_toolbox_width").toInt() ==
                            docks.toolbox->width() &&
                        QSettings().value(
                            "workspace/preview_side_effects_width").toInt() ==
                            docks.effects->width(),
                    "Manually adjusted Effects widths must be persisted separately.");
        }
        window.resize(1800, 1000);
        settleLayout();
        settleLayout();
        require(QSettings().value(
                    "workspace/preview_side_panel_widths_active", false).toBool(),
                "Resizing the side Preview must keep the normal-width snapshot active.");
        require(window.close(), "The Effects side-dock test window did not close cleanly.");
        MainWindow reopened;
        reopened.setDockOptions(reopened.dockOptions() & ~QMainWindow::AnimatedDocks);
        reopened.showNormal();
        waitForWidthPersistence(300);
        const auto reopened_docks = findDocks(reopened);
        const int reopened_effects_width =
            reopened_docks.toolbox->width() + reopened_docks.effects->width();
        const QRect reopened_preview_rect(
            reopened_docks.preview->mapTo(&reopened, QPoint(0, 0)),
            reopened_docks.preview->size());
        require(reopened.dockWidgetArea(reopened_docks.preview) == side &&
                    reopened_docks.preview->isVisible() &&
                    reopened_docks.timeline->isVisible(),
                "The external Preview and Timeline must remain visible after reopening.");
        if (custom_side_width > 0) {
            const int reopened_initial_target = reopened.contentsRect().width() / 4;
            const int persisted_side_width =
                QSettings().value("workspace/preview_side_toolbox_width").toInt() +
                QSettings().value("workspace/preview_side_effects_width").toInt();
            if (!(reopened_effects_width > reopened_initial_target + 20 &&
                  persisted_side_width > reopened_initial_target + 20)) {
                std::cerr << "Effects side-layout reopened_effects_width=" << reopened_effects_width
                          << " persisted_side_width=" << persisted_side_width
                          << " reopened_initial_target=" << reopened_initial_target
                          << " reopened_width=" << reopened.width()
                          << " custom_side_width=" << custom_side_width
                          << " toolbox=" << reopened_docks.toolbox->width()
                          << " effects=" << reopened_docks.effects->width()
                          << " reopened_height=" << reopened.height()
                          << " platform=" << QGuiApplication::platformName().toStdString()
                          << "\n";
            }
            require(reopened_effects_width > reopened_initial_target + 20 &&
                        persisted_side_width > reopened_initial_target + 20,
                    "The custom Effects width must persist when reopening the side Preview layout.");
        }
        const int saved_normal_width =
            QSettings().value("workspace/preview_side_saved_toolbox_width", 0).toInt() +
            QSettings().value("workspace/preview_side_saved_effects_width", 0).toInt();
        reopened.addDockWidget(Qt::RightDockWidgetArea, reopened_docks.preview);
        reopened.splitDockWidget(
            reopened_docks.preview, reopened_docks.inspector, Qt::Horizontal);
        settleLayout();
        require(!QSettings().value(
                     "workspace/preview_side_panel_widths_active", false).toBool(),
                "Moving Preview inside the dock layout must clear its temporary panel-width snapshot.");
        const int restored_normal_width = reopened_docks.toolbox->width() +
            reopened_docks.effects->width();
        if (std::abs(restored_normal_width - normal_effects_width) > 32) {
            std::cerr << "Effects normal/snapshot/restored widths: "
                      << normal_effects_width << '/' << saved_normal_width << '/'
                      << restored_normal_width << '\n';
        }
        require(std::abs(restored_normal_width - normal_effects_width) <= 32,
                "Leaving the side layout must restore the normal Effects widths.");
        require(reopened.close(), "The reopened Effects layout test window did not close cleanly.");
    }
}

void verifyAnimatedInspectorExpansion() {
    QSettings().clear();
    MainWindow window;
    window.showNormal();
    window.resize(1920, 1080);
    waitForWidthPersistence();
    const auto docks = findDocks(window);
    const auto bins_geometry = docks.bins->geometry();
    const auto media_geometry = docks.media->geometry();
    captureLayout(window, QStringLiteral("normal"));
    docks.inspector_expand->click();
    captureLayout(window, QStringLiteral("inspector-immediate"));
    requireMediaPoolGeometryUnchanged(docks, bins_geometry, media_geometry);
    waitForWidthPersistence(300);
    captureLayout(window, QStringLiteral("inspector-only"));
    requireInspectorExpandedGeometry(docks);
    requireMediaPoolGeometryUnchanged(docks, bins_geometry, media_geometry);
    docks.inspector_expand->click();
    waitForWidthPersistence(300);
    docks.expand->click();
    waitForWidthPersistence(300);
    docks.inspector_expand->click();
    waitForWidthPersistence(300);
    docks.expand->click();
    waitForWidthPersistence(300);
    requireInspectorExpandedGeometry(docks);
    requireMediaPoolGeometryUnchanged(docks, bins_geometry, media_geometry);
    require(window.close(), "The animated editor did not close cleanly.");

    MainWindow reopened;
    reopened.showNormal();
    waitForWidthPersistence(300);
    captureLayout(reopened, QStringLiteral("inspector-reopened"));
    const auto reopened_docks = findDocks(reopened);
    requireInspectorExpandedGeometry(reopened_docks);
    requireMediaPoolNotExpanded(reopened_docks);

    // Simulate a saved v9 Inspector-only layout from before this fix, whose
    // right-area Timeline reserves a full-height, mostly empty left column.
    reopened.addDockWidget(Qt::RightDockWidgetArea, reopened_docks.preview);
    reopened.addDockWidget(Qt::RightDockWidgetArea, reopened_docks.inspector);
    reopened.splitDockWidget(reopened_docks.preview, reopened_docks.inspector, Qt::Horizontal);
    reopened.addDockWidget(Qt::RightDockWidgetArea, reopened_docks.timeline);
    reopened.splitDockWidget(reopened_docks.preview, reopened_docks.timeline, Qt::Vertical);
    require(reopened.close(), "The restored animated editor did not close cleanly.");

    MainWindow migrated;
    migrated.showNormal();
    waitForWidthPersistence(300);
    const auto migrated_docks = findDocks(migrated);
    requireAllPanelsVisible(migrated_docks);
    requireMediaPoolNotExpanded(migrated_docks);
    require(migrated.corner(Qt::BottomRightCorner) == Qt::BottomDockWidgetArea &&
                migrated_docks.preview->geometry().bottom() <
                    migrated_docks.timeline->y(),
            "A restored internal Preview split must not expand to the Timeline footer.");
    captureLayout(migrated, QStringLiteral("inspector-migrated"));
    const auto actions = migrated.findChildren<QAction*>();
    const auto restore = std::find_if(actions.begin(), actions.end(), [](QAction* action) {
        return action->text() == QStringLiteral("Restore &Default Layout");
    });
    require(restore != actions.end(), "The default-layout action is missing.");
    (*restore)->trigger();
    waitForWidthPersistence(300);
    requireAllPanelsVisible(migrated_docks);
    require(!migrated_docks.expand->isChecked() &&
                !migrated_docks.inspector_expand->isChecked() &&
                migrated_docks.timeline->x() <= migrated_docks.media->x() + 2 &&
                migrated_docks.timeline->geometry().right() >=
                    migrated_docks.inspector->geometry().right() - 2,
            "Restoring the default layout must put Timeline below both side columns.");
    require(migrated.close(), "The migrated editor did not close cleanly.");
    QSettings().clear();
}

} // namespace

int main(int argc, char** argv) {
    QApplication application(argc, argv);
    QCoreApplication::setOrganizationName("CreativeSuiteTests");
    QCoreApplication::setApplicationName("MediaPoolDockLayoutTest");
    QSettings::setDefaultFormat(QSettings::IniFormat);
    QTemporaryDir settings_directory;
    if (!settings_directory.isValid()) return 1;
    QSettings::setPath(
        QSettings::IniFormat, QSettings::UserScope, settings_directory.path());

    try {
        verifyAnimatedInspectorExpansion();
        MainWindow window;
        window.setDockOptions(window.dockOptions() & ~QMainWindow::AnimatedDocks);
        window.showNormal();
        window.resize(1920, 1080);
        settleLayout();

        auto docks = findDocks(window);
        require(docks.expand != nullptr,
                "The reusable dock title bar is missing the Media Pool expansion button.");
        require(docks.expand->isCheckable(),
                "The Media Pool expansion action must expose its toggle state.");
        require(docks.inspector_expand != nullptr &&
                    docks.inspector_expand->isCheckable(),
                "The Inspector title bar is missing its expansion toggle.");
        require(docks.bins != nullptr && docks.media != nullptr &&
                    docks.preview != nullptr && docks.inspector != nullptr &&
                    docks.timeline != nullptr,
                "The test could not locate the editor dock set.");

        const int original_normal_width = docks.media->width();
        window.resizeDocks(
            {docks.media, docks.preview},
            {original_normal_width + 100,
             std::max(280, docks.preview->width() - 100)},
            Qt::Horizontal);
        settleLayout();
        const int normal_width_before_expand = docks.media->width();
        require(normal_width_before_expand > original_normal_width,
                "The normal Media Pool dock could not be widened before expansion.");
        const auto normal_bins_geometry = docks.bins->geometry();
        const auto normal_media_geometry = docks.media->geometry();
        QSettings().setValue(
            "workspace/media_pool_expanded_width", original_normal_width);
        const auto preview_geometry = docks.preview->geometry();
        const auto inspector_geometry = docks.inspector->geometry();

        docks.inspector_expand->click();
        requireMediaPoolGeometryUnchanged(
            docks, normal_bins_geometry, normal_media_geometry);
        settleLayout();
        waitForWidthPersistence();
        require(!docks.expand->isChecked() &&
                    docks.inspector_expand->isChecked(),
                "Expanding Inspector alone changed the Media Pool toggle state.");
        requireInspectorExpandedGeometry(docks);
        requireMediaPoolGeometryUnchanged(
            docks, normal_bins_geometry, normal_media_geometry);
        requirePreviewUnchanged(docks, preview_geometry);
        docks.inspector_expand->click();
        settleLayout();
        require(!docks.expand->isChecked() &&
                    !docks.inspector_expand->isChecked(),
                "Collapsing Inspector alone changed the Media Pool toggle state.");

        docks.expand->click();
        settleLayout();
        require(docks.expand->isChecked(),
                "The expansion button did not enter its checked state.");
        requireExpandedGeometry(docks);
        requirePreviewAndInspectorUnchanged(
            docks, preview_geometry, inspector_geometry);
        require(std::abs(docks.media->width() - normal_width_before_expand) <= 8,
                "Expansion reapplied a stale expanded width instead of the current dock width.");
        require(std::abs(QSettings().value("workspace/media_pool_width").toInt() -
                         normal_width_before_expand) <= 8,
                "Expansion did not update the shared Media Pool width.");

        const int initial_expanded_width = docks.media->width();
        window.resizeDocks(
            {docks.media, docks.preview},
            {initial_expanded_width + 120,
             std::max(280, docks.preview->width() - 120)},
            Qt::Horizontal);
        settleLayout();
        const int widened_expanded_width = docks.media->width();
        require(widened_expanded_width > initial_expanded_width,
                "The expanded Media Pool column could not be widened.");
        const int target_expanded_width = widened_expanded_width - 40;
        window.resizeDocks(
            {docks.media, docks.preview},
            {target_expanded_width,
             docks.preview->width() +
                 (widened_expanded_width - target_expanded_width)},
            Qt::Horizontal);
        settleLayout();
        int resized_expanded_width = docks.media->width();
        require(resized_expanded_width < widened_expanded_width,
                "The expanded Media Pool column could not be narrowed.");

        docks.expand->click();
        settleLayout();
        require(!docks.expand->isChecked(),
                "The expansion button did not return to its unchecked state.");
        requireAllPanelsVisible(docks);
        require(docks.timeline->x() < docks.media->x() + docks.media->width(),
                "Restoring the normal layout did not return the Timeline below the side docks.");
        waitForWidthPersistence();
        const int persisted_after_collapse = QSettings().value(
            "workspace/media_pool_width").toInt();
        if (std::abs(persisted_after_collapse - resized_expanded_width) > 8) {
            std::cerr << "Collapse media_pool_width persisted=" << persisted_after_collapse
                      << " expected=" << resized_expanded_width
                      << " actual_media=" << docks.media->width() << "\n";
        }
        require(std::abs(persisted_after_collapse - resized_expanded_width) <= 8,
                "Collapsing the Media Pool did not preserve its latest width.");
        require(std::abs(docks.media->width() - resized_expanded_width) <= 8,
                "Collapsing the Media Pool restored an older width.");

        docks.expand->click();
        settleLayout();
        requireExpandedGeometry(docks);
        require(std::abs(docks.media->width() - resized_expanded_width) <= 8,
                "Re-expanding did not restore the previous expanded width.");

        docks.expand->click();
        settleLayout();
        require(!docks.expand->isChecked(),
                "The Media Pool did not collapse after restoring its expanded width.");
        const int changed_normal_width_target = normal_width_before_expand + 60;
        window.resizeDocks(
            {docks.media, docks.preview},
            {changed_normal_width_target,
             std::max(280, docks.preview->width() - 60)},
            Qt::Horizontal);
        settleLayout();
        const int changed_normal_width = docks.media->width();
        require(changed_normal_width != resized_expanded_width,
                "The normal Media Pool width did not change after collapse.");
        waitForWidthPersistence();
        require(QSettings().value("workspace/media_pool_width").toInt() ==
                    changed_normal_width,
                "A normal-layout resize did not update the shared Media Pool width.");
        const auto changed_preview_geometry = docks.preview->geometry();
        const auto changed_inspector_geometry = docks.inspector->geometry();

        docks.expand->click();
        settleLayout();
        requireExpandedGeometry(docks);
        requirePreviewAndInspectorUnchanged(
            docks, changed_preview_geometry, changed_inspector_geometry);
        require(std::abs(docks.media->width() - changed_normal_width) <= 8,
                "Expansion did not preserve the latest normal-layout width.");

        const int next_target_expanded_width = changed_normal_width + 70;
        window.resizeDocks(
            {docks.media, docks.preview},
            {next_target_expanded_width,
             std::max(280, docks.preview->width() - 70)},
            Qt::Horizontal);
        settleLayout();
        resized_expanded_width = docks.media->width();
        require(resized_expanded_width > next_target_expanded_width - 10,
                "The expanded Media Pool could not accept a later width adjustment.");
        waitForWidthPersistence();
        require(QSettings().value(
                    "workspace/media_pool_width").toInt() ==
                    resized_expanded_width,
                "A later expanded-width adjustment did not update the shared width after the dock settled.");

        const auto preview_before_inspector_expand = docks.preview->geometry();
        docks.inspector_expand->click();
        settleLayout();
        require(docks.expand->isChecked() && docks.inspector_expand->isChecked(),
                "Expanding the Inspector must keep the Media Pool expanded.");
        requireExpandedGeometry(docks);
        requireInspectorExpandedGeometry(docks);
        requirePreviewUnchanged(docks, preview_before_inspector_expand);
        waitForWidthPersistence();
        require(std::abs(docks.media->width() - resized_expanded_width) <= 8,
                "Expanding Inspector changed the Media Pool's saved width.");

        const int inspector_width_before_resize = docks.inspector->width();
        window.resizeDocks(
            {docks.inspector}, {inspector_width_before_resize + 80},
            Qt::Horizontal);
        settleLayout();
        const int resized_inspector_width = docks.inspector->width();
        const int latest_media_pool_width = docks.media->width();
        require(resized_inspector_width > inspector_width_before_resize,
                "The expanded Inspector could not be resized.");
        waitForWidthPersistence();
        require(QSettings().value("workspace/inspector_width").toInt() ==
                    resized_inspector_width,
                "A resized Inspector width was not persisted independently.");
        require(QSettings().value("workspace/media_pool_width").toInt() ==
                    latest_media_pool_width,
                "The Media Pool's latest width was not persisted independently.");
        require(window.close(), "The expanded editor did not close cleanly.");

        MainWindow reopened;
        reopened.setDockOptions(reopened.dockOptions() & ~QMainWindow::AnimatedDocks);
        reopened.resize(1920, 1080);
        reopened.showNormal();
        settleLayout();
        const auto reopened_docks = findDocks(reopened);
        require(reopened_docks.expand != nullptr &&
                    reopened_docks.expand->isChecked(),
                "Reopening the editor did not restore the expanded Media Pool state.");
        require(reopened_docks.inspector_expand != nullptr &&
                    reopened_docks.inspector_expand->isChecked(),
                "Reopening the editor did not restore the expanded Inspector state.");
        requireExpandedGeometry(reopened_docks);
        requireInspectorExpandedGeometry(reopened_docks);
        require(std::abs(reopened_docks.media->width() - latest_media_pool_width) <= 8,
                "Reopening the editor did not restore the adjusted expanded width.");
        if (std::abs(reopened_docks.inspector->width() - resized_inspector_width) > 20) {
            std::cerr << "Reopened inspector width=" << reopened_docks.inspector->width()
                      << " expected=" << resized_inspector_width << "\n";
        }
        require(std::abs(reopened_docks.inspector->width() - resized_inspector_width) <= 20,
                "Reopening did not restore the Inspector's independent width.");

        reopened_docks.inspector_expand->click();
        settleLayout();
        require(reopened_docks.expand->isChecked() &&
                    !reopened_docks.inspector_expand->isChecked(),
                "Collapsing Inspector must preserve the expanded Media Pool.");
        requireExpandedGeometry(reopened_docks);
        reopened_docks.inspector_expand->click();
        settleLayout();
        require(reopened_docks.expand->isChecked() &&
                    reopened_docks.inspector_expand->isChecked(),
                "The combined expanded layout was not restored.");
        reopened_docks.expand->click();
        settleLayout();
        require(!reopened_docks.expand->isChecked() &&
                    reopened_docks.inspector_expand->isChecked(),
                "Collapsing Media Pool must preserve the expanded Inspector.");
        requireInspectorExpandedGeometry(reopened_docks);
        reopened_docks.expand->click();
        settleLayout();
        require(reopened_docks.expand->isChecked() &&
                    reopened_docks.inspector_expand->isChecked(),
                "Re-expanding Media Pool must preserve the expanded Inspector.");
        reopened_docks.inspector_expand->click();
        settleLayout();
        require(reopened_docks.expand->isChecked() &&
                    !reopened_docks.inspector_expand->isChecked(),
                "Collapsing Inspector must leave Media Pool expanded.");
        reopened_docks.expand->click();
        settleLayout();
        require(!reopened_docks.expand->isChecked() &&
                    !reopened_docks.inspector_expand->isChecked(),
                "Both docks should return to the normal layout independently.");

        reopened.resizeDocks(
            {reopened_docks.inspector},
            {reopened_docks.inspector->width() + 40}, Qt::Horizontal);
        settleLayout();
        const int normal_mode_inspector_width =
            reopened_docks.inspector->width();
        waitForWidthPersistence();
        require(QSettings().value("workspace/inspector_width").toInt() ==
                    normal_mode_inspector_width,
                "A normal-layout Inspector resize was not persisted.");

        const auto normal_preview_geometry = reopened_docks.preview->geometry();
        reopened_docks.inspector_expand->click();
        settleLayout();
        requireInspectorExpandedGeometry(reopened_docks);
        requirePreviewUnchanged(reopened_docks, normal_preview_geometry);
        waitForWidthPersistence();
        require(std::abs(reopened_docks.inspector->width() -
                         normal_mode_inspector_width) <= 20,
                "Inspector expansion changed its width beyond the available dock-area adjustment.");
        require(QSettings().value("workspace/inspector_width").toInt() ==
                    reopened_docks.inspector->width(),
                "Inspector expansion did not persist its effective width.");
        reopened.resizeDocks(
            {reopened_docks.inspector},
            {reopened_docks.inspector->width() + 60}, Qt::Horizontal);
        settleLayout();
        const int latest_inspector_width = reopened_docks.inspector->width();
        waitForWidthPersistence();
        require(QSettings().value("workspace/inspector_width").toInt() ==
                    latest_inspector_width,
                "A later Inspector resize did not replace its saved width.");
        reopened_docks.inspector_expand->click();
        settleLayout();
        require(!reopened_docks.inspector_expand->isChecked() &&
                    std::abs(reopened_docks.inspector->width() - latest_inspector_width) <= 8,
                "Collapsing Inspector did not retain its latest width.");
        reopened_docks.inspector_expand->click();
        settleLayout();
        require(std::abs(reopened_docks.inspector->width() - latest_inspector_width) <= 8,
                "Re-expanding Inspector did not restore its latest width.");

        reopened.resize(960, 640);
        settleLayout();
        waitForWidthPersistence();
        requireInspectorExpandedGeometry(reopened_docks);
        requireMediaPoolNotExpanded(reopened_docks);
        reopened.resize(1920, 1080);
        settleLayout();

        auto* float_button = reopened_docks.media->findChild<QToolButton*>(
            "dockFloatButton");
        auto* close_button = reopened_docks.media->findChild<QToolButton*>(
            "dockCloseButton");
        require(float_button != nullptr && close_button != nullptr,
                "The custom title bar did not retain the native dock controls.");
        float_button->click();
        settleLayout();
        require(reopened_docks.media->isFloating(),
                "The title-bar float control did not float the Media dock.");
        float_button->click();
        settleLayout();
        require(!reopened_docks.media->isFloating(),
                "The title-bar float control did not re-dock the Media dock.");
        close_button->click();
        settleLayout();
        require(reopened_docks.media->isHidden(),
                "The title-bar close control did not close the Media dock.");
        reopened_docks.media->show();
        settleLayout();
        require(reopened.close(), "The reopened editor did not close cleanly.");

        QSettings().clear();
        MainWindow aspect_window;
        aspect_window.setDockOptions(
            aspect_window.dockOptions() & ~QMainWindow::AnimatedDocks);
        aspect_window.showNormal();
        aspect_window.resize(1920, 1080);
        settleLayout();
        verifyPreviewSideDockAspect(aspect_window);
        require(aspect_window.close(), "The Preview aspect test window did not close cleanly.");
        const int saved_side_media_width = QSettings().value(
            "workspace/preview_side_media_pool_width", 0).toInt();
        MainWindow side_reopened;
        side_reopened.showNormal();
        waitForWidthPersistence(300);
        const auto side_reopened_docks = findDocks(side_reopened);
        require(side_reopened.dockWidgetArea(side_reopened_docks.preview) ==
                    Qt::RightDockWidgetArea &&
                    side_reopened.corner(Qt::BottomRightCorner) ==
                    Qt::RightDockWidgetArea && side_reopened_docks.timeline->isVisible(),
                "The right-side Preview layout and visible Timeline must restore after reopening.");
        const QRect reopened_preview_rect(
            side_reopened_docks.preview->mapTo(&side_reopened, QPoint(0, 0)),
            side_reopened_docks.preview->size());
        if (reopened_preview_rect.top() <=
                dockWorkspaceTop(side_reopened) + 16 &&
            reopened_preview_rect.bottom() >=
                dockWorkspaceBottom(side_reopened) - 16) {
            const int restored_side_width = std::max(
                side_reopened_docks.bins->width(),
                side_reopened_docks.media->width());
            const int reopened_initial_target =
                side_reopened.contentsRect().width() / 4;
            require(QSettings().value(
                        "workspace/preview_side_panel_widths_active", false)
                        .toBool() && saved_side_media_width > 0 &&
                        restored_side_width > reopened_initial_target + 20 &&
                        QSettings().value(
                            "workspace/preview_side_media_pool_width", 0).toInt() >
                            reopened_initial_target + 20,
                    "Reopening the outer-edge Preview must restore the custom Media Pool width.");
        }
        require(side_reopened.close(), "The restored side Preview window did not close cleanly.");
        verifyEffectsPreviewSideLayout();
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
