#include <creative_suite/app_locator/app_locator.h>

#include "../../../cmake/test_support/test_check.h"

#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QSettings>
#include <QTemporaryDir>

#include <iostream>

namespace app_locator = creative_suite::app_locator;

namespace {

QString executableFileName(const QString& base) {
#if defined(Q_OS_WIN)
    return base + QStringLiteral(".exe");
#else
    return base;
#endif
}

QString makeExecutable(const QString& directory, const QString& base) {
    QDir().mkpath(directory);
    const QString path = QDir(directory).filePath(executableFileName(base));
    QFile file(path);
    const bool opened = file.open(QIODevice::WriteOnly);
    CS_TEST_CHECK(opened);
    file.write("stub");
    file.close();
    file.setPermissions(file.permissions() | QFileDevice::ExeOwner | QFileDevice::ExeUser);
    return QFileInfo(path).absoluteFilePath();
}

} // namespace

int main(int argc, char* argv[]) {
    QCoreApplication app(argc, argv);
    QCoreApplication::setOrganizationName(QStringLiteral("CreativeSuiteTest"));
    QCoreApplication::setApplicationName(QStringLiteral("app-locator-test"));

    QTemporaryDir root;
    CS_TEST_CHECK(root.isValid());
    QSettings::setDefaultFormat(QSettings::IniFormat);
    QSettings::setPath(QSettings::IniFormat, QSettings::UserScope, QDir(root.path()).filePath("settings"));
    QSettings().clear();

    // Names and keys.
    CS_TEST_CHECK(app_locator::applicationBaseName("image-editor") == "creative-suite-image-editor");
    CS_TEST_CHECK(app_locator::applicationSettingsKey("image-editor") == "applications/image_editor_executable");
    CS_TEST_CHECK(app_locator::applicationSettingsKey("motion-editor") == "applications/motion_editor_executable");
    CS_TEST_CHECK(app_locator::executableCandidateNames(QString()).isEmpty());
    const auto from_exe = app_locator::executableCandidateNames("tool.exe");
    CS_TEST_CHECK(from_exe == (QStringList{"tool.exe", "tool", "tool.app/Contents/MacOS/tool"}));
    const auto from_bare = app_locator::executableCandidateNames("tool");
    CS_TEST_CHECK(from_bare == (QStringList{"tool", "tool.exe", "tool.app/Contents/MacOS/tool"}));

    // Development output tree: build/apps/<id>/Release, as launched from a sibling application.
    const QString apps = QDir(root.path()).filePath("apps");
    const QString video_dir = QDir(apps).filePath("video-editor/Release");
    QDir().mkpath(video_dir);
    CS_TEST_CHECK(app_locator::findApplicationExecutable("image-editor", video_dir).isEmpty() ||
                  !app_locator::findApplicationExecutable("image-editor", video_dir).startsWith(apps));

    const QString image_release = makeExecutable(QDir(apps).filePath("image-editor/Release"),
                                                 "creative-suite-image-editor");
    CS_TEST_CHECK(app_locator::findApplicationExecutable("image-editor", video_dir) == image_release);

    // An executable in the application's own directory wins over the development tree.
    const QString local = makeExecutable(video_dir, "creative-suite-image-editor");
    CS_TEST_CHECK(app_locator::findApplicationExecutable("image-editor", video_dir) == local);

    // A user-chosen executable wins over everything, but only while it still exists.
    const QString chosen = makeExecutable(QDir(root.path()).filePath("chosen"), "custom-image-editor");
    QSettings().setValue(app_locator::applicationSettingsKey("image-editor"), chosen);
    CS_TEST_CHECK(app_locator::findApplicationExecutable("image-editor", video_dir) == chosen);
    QFile::remove(chosen);
    CS_TEST_CHECK(app_locator::findApplicationExecutable("image-editor", video_dir) == local);

    // The Motion Studio ID resolves independently of the Image Editor.
    const QString motion = makeExecutable(QDir(apps).filePath("motion-editor/Debug"),
                                          "creative-suite-motion-editor");
    CS_TEST_CHECK(app_locator::findApplicationExecutable("motion-editor", video_dir) == motion);

    // Installed layout: each application has its own folder named after its display name,
    // "<root>/Tonho Studios/<display name>", so editors find each other as "../<display name>".
    CS_TEST_CHECK(app_locator::applicationDisplayName("video-editor") == "Video Editor");
    CS_TEST_CHECK(app_locator::applicationDisplayName("image-editor") == "Image Editor");
    CS_TEST_CHECK(app_locator::applicationDisplayName("motion-editor") == "Motion Studio");
    CS_TEST_CHECK(app_locator::applicationDisplayName("hub") == "Creative Suite Hub");
    CS_TEST_CHECK(app_locator::applicationDisplayName("unknown").isEmpty());
    const QString installed = QDir(root.path()).filePath("Programs/Tonho Studios");
    const QString installed_video = QDir(installed).filePath("Video Editor");
    QDir().mkpath(installed_video);
    const QString installed_motion = makeExecutable(QDir(installed).filePath("Motion Studio"),
                                                    "creative-suite-motion-editor");
    const QString installed_image = makeExecutable(QDir(installed).filePath("Image Editor"),
                                                   "creative-suite-image-editor");
    CS_TEST_CHECK(app_locator::siblingSearchDirectories("motion-editor", installed_video).value(1) ==
                  QDir::cleanPath(QDir(installed).filePath("Motion Studio")));
    CS_TEST_CHECK(app_locator::findApplicationExecutable("motion-editor", installed_video) ==
                  installed_motion);
    CS_TEST_CHECK(app_locator::findApplicationExecutable("image-editor", installed_motion.section('/', 0, -2)) ==
                  installed_image);

    // A path remembered by one editor is shared with the others through the suite-wide namespace,
    // and it takes precedence over the sibling search only while it still exists.
    const QString shared_choice = makeExecutable(QDir(root.path()).filePath("shared choice"),
                                                 "my-motion-studio");
    CS_TEST_CHECK(app_locator::rememberApplicationExecutable("motion-editor", shared_choice));
    {
        const QSettings shared(QSettings::IniFormat, QSettings::UserScope,
                               QStringLiteral("CreativeSuite"), QStringLiteral("Applications"));
        CS_TEST_CHECK(shared.value(app_locator::applicationSettingsKey("motion-editor")).toString() ==
                      shared_choice);
    }
    QCoreApplication::setApplicationName(QStringLiteral("app-locator-test-other-editor"));
    CS_TEST_CHECK(app_locator::findApplicationExecutable("motion-editor", installed_video) ==
                  shared_choice);
    QFile::remove(shared_choice);
    CS_TEST_CHECK(app_locator::findApplicationExecutable("motion-editor", installed_video) ==
                  installed_motion);
    QCoreApplication::setApplicationName(QStringLiteral("app-locator-test"));
    CS_TEST_CHECK(!app_locator::rememberApplicationExecutable(QString(), shared_choice));

    // The Windows installer registration is used when no sibling layout matches.
    CS_TEST_CHECK(app_locator::installationRegistryKey("image-editor") ==
                  "HKEY_CURRENT_USER\\Software\\Tonho Studios\\Creative Suite\\Installations\\image-editor");
    const QString isolated = QDir(root.path()).filePath("isolated/bin");
    QDir().mkpath(isolated);
#if defined(Q_OS_WIN)
    const QString test_key_parent = QStringLiteral("HKEY_CURRENT_USER\\Software\\CreativeSuiteTest");
    const QString test_key_group = QStringLiteral("AppLocator-") +
        QString::number(QCoreApplication::applicationPid());
    const QString test_key = test_key_parent + QLatin1Char('\\') + test_key_group +
        QStringLiteral("\\image-editor");
    const QString registered_dir = QDir(root.path()).filePath("registered install");
    const QString registered = makeExecutable(registered_dir, "creative-suite-image-editor");
    {
        QSettings registration(test_key, QSettings::NativeFormat);
        registration.setValue(QStringLiteral("InstallPath"), QDir::toNativeSeparators(registered_dir));
        registration.setValue(QStringLiteral("Executable"), QStringLiteral("creative-suite-image-editor.exe"));
        registration.sync();
    }
    CS_TEST_CHECK(app_locator::registeredInstallationExecutable("image-editor", test_key) == registered);
    app_locator::SearchOptions options;
    options.installationRegistryKey = test_key;
    CS_TEST_CHECK(app_locator::findApplicationExecutable("image-editor", isolated, options) == registered);
    {
        // A registered executable name may not escape the installation folder.
        QSettings registration(test_key, QSettings::NativeFormat);
        registration.setValue(QStringLiteral("Executable"), QStringLiteral("..\\creative-suite-image-editor.exe"));
        registration.sync();
    }
    CS_TEST_CHECK(app_locator::registeredInstallationExecutable("image-editor", test_key).isEmpty());
    {
        // A missing Executable value falls back to the default executable name.
        QSettings registration(test_key, QSettings::NativeFormat);
        registration.remove(QStringLiteral("Executable"));
        registration.sync();
    }
    CS_TEST_CHECK(app_locator::registeredInstallationExecutable("image-editor", test_key) == registered);
    QFile::remove(registered);
    CS_TEST_CHECK(app_locator::registeredInstallationExecutable("image-editor", test_key).isEmpty());
    {
        QSettings cleanup(test_key_parent, QSettings::NativeFormat);
        cleanup.remove(test_key_group);
        cleanup.sync();
    }
#else
    CS_TEST_CHECK(app_locator::registeredInstallationExecutable(
        "image-editor", app_locator::installationRegistryKey("image-editor")).isEmpty());
#endif

    // Positional launch arguments: the Hub passes the project path after the executable.
    CS_TEST_CHECK(app_locator::positionalArguments({"app", "D:/projects/a.csp"}, {}) ==
                  (QStringList{"D:/projects/a.csp"}));
    CS_TEST_CHECK(app_locator::positionalArguments({"app"}, {}).isEmpty());
    CS_TEST_CHECK(app_locator::positionalArguments(
                      {"app", "--renderer", "vulkan", "--choose-renderer", "/p/b.csp"},
                      {"--renderer"}) == (QStringList{"/p/b.csp"}));
    CS_TEST_CHECK(app_locator::positionalArguments(
                      {"app", "--renderer=cpu", "/p/c.csp"}, {"--renderer"}) ==
                  (QStringList{"/p/c.csp"}));
    CS_TEST_CHECK(app_locator::positionalArguments(
                      {"app", "--motion-handoff-request", "/tmp/handoff.json"},
                      {"--motion-handoff-request"}).isEmpty());
    CS_TEST_CHECK(app_locator::positionalArguments({"app", "a b.motion", "c.motion"}, {}) ==
                  (QStringList{"a b.motion", "c.motion"}));

    std::cout << "App locator tests passed\n";
    return 0;
}
