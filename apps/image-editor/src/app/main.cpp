#include "image_editor_window.h"
#include "../update_ui/update_center.h"
#include <creative_suite/translations/language_preference.h>
#include <creative_suite/translations/translation_runtime.h>
#include <QCoreApplication>
#ifdef Q_OS_WIN
#include <creative_suite/updater/update_service.h>
#endif

#include <QApplication>
#include <QSurfaceFormat>
#include <QCommandLineOption>
#include <QCommandLineParser>
#include <QFileInfo>
#include <QIcon>
#include <QMessageBox>
#include <QPushButton>

#ifndef CREATIVE_SUITE_APP_VERSION
#define CREATIVE_SUITE_APP_VERSION "0.1.0"
#endif

int main(int argc, char* argv[]) {
    QSurfaceFormat format;
    format.setRenderableType(QSurfaceFormat::OpenGL); format.setVersion(3, 2);
    format.setProfile(QSurfaceFormat::CoreProfile); QSurfaceFormat::setDefaultFormat(format);
    QCoreApplication::setAttribute(Qt::AA_ShareOpenGLContexts);
    QApplication application(argc, argv);
    application.setWindowIcon(QIcon(QStringLiteral(":/app-icon/icon.png")));
    QCoreApplication::setOrganizationName(QStringLiteral("Creative Suite"));
    QCoreApplication::setApplicationName(QStringLiteral("Image Editor"));
    QApplication::setApplicationVersion(QStringLiteral(CREATIVE_SUITE_APP_VERSION));
    creative_suite::translations::TranslationRuntime translations;
    static_cast<void>(translations.installForApplication(
        application, QStringLiteral("image-editor"),
        QStringLiteral(":/translations/image-editor/pt_BR.qm"),
        creative_suite::translations::localeForApplicationPreference(
            QStringLiteral("image-editor"))));

    QCommandLineParser parser;
    parser.addHelpOption();
    const QCommandLineOption linked_source(
        QStringLiteral("linked-source"),
        QCoreApplication::translate("ImageEditorUI", "Source image for a new linked document."),
        QStringLiteral("path"));
    const QCommandLineOption linked_document(
        QStringLiteral("linked-document"),
        QCoreApplication::translate("ImageEditorUI", "Editable linked .cimg document path."),
        QStringLiteral("path"));
    const QCommandLineOption publish_output(
        QStringLiteral("publish-output"),
        QCoreApplication::translate("ImageEditorUI", "PNG path published after saving the linked document."),
        QStringLiteral("path"));
    parser.addOption(linked_source);
    parser.addOption(linked_document);
    parser.addOption(publish_output);
    parser.addPositionalArgument(
        QStringLiteral("file"),
        QCoreApplication::translate("ImageEditorUI", "Image Editor document (.cimg) or image to open."),
        QStringLiteral("[file]"));
    parser.process(application);

    const bool linked_mode = parser.isSet(linked_source) ||
        parser.isSet(linked_document) || parser.isSet(publish_output);
    if (linked_mode && (!parser.isSet(linked_source) ||
                        !parser.isSet(linked_document) ||
                        !parser.isSet(publish_output))) {
        const QString cause = QStringLiteral(
            "Linked mode requires --linked-source, --linked-document, and --publish-output.");
        image_editor::ImageEditorLogger{}.logError(
            QStringLiteral("parse_linked_arguments"), cause,
            parser.value(linked_document));
        QMessageBox launch_error(
            QMessageBox::Critical,
            QCoreApplication::translate("ImageEditorUI", "Image Editor launch error"),
            QCoreApplication::translate(
                "ImageEditorUI",
                "Linked mode requires --linked-source, --linked-document, and --publish-output."),
            QMessageBox::NoButton);
        auto* ok = launch_error.addButton(QMessageBox::Ok);
        ok->setText(QCoreApplication::translate("ImageEditorUI", "OK"));
        launch_error.exec();
        return 2;
    }

    image_editor::ImageEditorWindow window;
#ifdef Q_OS_WIN
    creative_suite::updater::UpdateCenter updater(
        &window,
        creative_suite::updater::defaultConfig(
            QStringLiteral("image-editor"), QStringLiteral("Image Editor"),
            QStringLiteral("creative-suite-image-editor.exe"),
            QStringLiteral(CREATIVE_SUITE_APP_VERSION)));
#endif
    if (linked_mode && !window.openLinkedImage(
            parser.value(linked_source),
            parser.value(linked_document),
            parser.value(publish_output))) {
        return 2;
    }
    // The Hub passes the document to open as the only positional argument. Linked mode owns its
    // document, so a positional file is ignored there. Open failures are reported by the window.
    const QStringList positional = parser.positionalArguments();
    if (!linked_mode && !positional.isEmpty()) {
        const QFileInfo file(positional.front());
        const QString path = file.absoluteFilePath();
        if (file.suffix().compare(QStringLiteral("cimg"), Qt::CaseInsensitive) == 0)
            static_cast<void>(window.openDocumentPath(path));
        else
            static_cast<void>(window.openImagePath(path));
    }
    window.show();
#ifdef Q_OS_WIN
    creative_suite::updater::markApplicationStartupHealthy(QStringLiteral("image-editor"));
#endif
    return application.exec();
}
