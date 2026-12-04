#include "ui/main_window/main_window.h"
#include "update_ui/update_center.h"
#include <creative_suite/translations/language_preference.h>
#include <creative_suite/translations/translation_runtime.h>
#ifdef Q_OS_WIN
#include <creative_suite/updater/update_service.h>
#endif

#include <creative_suite/app_locator/app_locator.h>
#include <creative_suite/diagnostics/logger.h>

#include <QApplication>
#include <QIcon>
#include <QFileInfo>
#include <QSurfaceFormat>
#include "settings/gpu_composition_preferences.h"

#ifndef CREATIVE_SUITE_APP_VERSION
#define CREATIVE_SUITE_APP_VERSION "0.1.0"
#endif

int main(int argc, char* argv[])
{
    static_cast<void>(creative_suite::diagnostics::Logger::instance()
                         .initialize_default("motion-studio"));
    if (motion::settings::gpuCompositionEnabled()) {
        QSurfaceFormat format;
        format.setRenderableType(QSurfaceFormat::OpenGL);
        format.setVersion(3, 2);
        format.setProfile(QSurfaceFormat::CoreProfile);
        QSurfaceFormat::setDefaultFormat(format);
        QCoreApplication::setAttribute(Qt::AA_ShareOpenGLContexts);
    }
    QApplication application(argc, argv);
    application.setWindowIcon(QIcon(QStringLiteral(":/app-icon/icon.png")));
    QCoreApplication::setOrganizationName(QStringLiteral("Creative Suite"));
    QCoreApplication::setApplicationName(QStringLiteral("Motion Studio"));
    QCoreApplication::setApplicationVersion(QStringLiteral(CREATIVE_SUITE_APP_VERSION));
    creative_suite::translations::TranslationRuntime translations;
    static_cast<void>(translations.installForApplication(
        application, QStringLiteral("motion-editor"),
        QStringLiteral(":/translations/motion-editor/pt_BR.qm"),
        creative_suite::translations::localeForApplicationPreference(
            QStringLiteral("motion-editor"))));
    motion::ui::MainWindow window;
#ifdef Q_OS_WIN
    creative_suite::updater::UpdateCenter updater(
        &window,
        creative_suite::updater::defaultConfig(
            QStringLiteral("motion-editor"), QStringLiteral("Motion Studio"),
            QStringLiteral("creative-suite-motion-editor.exe"),
            QStringLiteral(CREATIVE_SUITE_APP_VERSION)));
#endif
    window.show();
    const auto arguments = application.arguments();
    const auto handoff_option = arguments.indexOf(QStringLiteral("--motion-handoff-request"));
    if (handoff_option >= 0 && handoff_option + 1 < arguments.size()) {
        const auto request_path = QFileInfo(arguments.at(handoff_option + 1)).filesystemFilePath();
        window.openHandoffRequest(request_path);
    } else {
        // The Hub passes the composition to open as the only positional argument.
        const auto positional = creative_suite::app_locator::positionalArguments(
            arguments, {QStringLiteral("--motion-handoff-request")});
        if (!positional.isEmpty())
            window.openCompositionOnStartup(
                QFileInfo(positional.front()).filesystemAbsoluteFilePath());
    }
#ifdef Q_OS_WIN
    creative_suite::updater::markApplicationStartupHealthy(QStringLiteral("motion-editor"));
#endif
    return application.exec();
}
