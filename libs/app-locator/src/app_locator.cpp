#include "creative_suite/app_locator/app_locator.h"

#include <QDir>
#include <QFileInfo>
#include <QSettings>
#include <QStandardPaths>

namespace creative_suite::app_locator {
namespace {

const QString kExecutableSuffix = QStringLiteral(".exe");

QString withoutExecutableSuffix(const QString& name) {
    return name.endsWith(kExecutableSuffix, Qt::CaseInsensitive)
        ? name.left(name.size() - kExecutableSuffix.size()) : name;
}

bool isRunnableFile(const QFileInfo& info) {
    return info.isFile() && info.isExecutable();
}

QSettings sharedApplicationSettings() {
    return QSettings(QSettings::IniFormat, QSettings::UserScope,
                     QStringLiteral("CreativeSuite"), QStringLiteral("Applications"));
}

QString existingFile(const QString& path) {
    return !path.isEmpty() && QFileInfo(path).isFile() ? QFileInfo(path).absoluteFilePath() : QString{};
}

} // namespace

QStringList executableCandidateNames(const QString& executableName) {
    if (executableName.isEmpty()) return {};
    const QString bare = withoutExecutableSuffix(executableName);
    QStringList names{executableName};
    const auto add = [&names](const QString& name) {
        if (!names.contains(name)) names.append(name);
    };
    add(bare);
    add(bare + kExecutableSuffix);
    add(bare + QStringLiteral(".app/Contents/MacOS/") + bare);
    return names;
}

QString applicationBaseName(const QString& applicationId) {
    return QStringLiteral("creative-suite-") + applicationId;
}

QString applicationDisplayName(const QString& applicationId) {
    if (applicationId == QStringLiteral("hub")) return QStringLiteral("Creative Suite Hub");
    if (applicationId == QStringLiteral("video-editor")) return QStringLiteral("Video Editor");
    if (applicationId == QStringLiteral("image-editor")) return QStringLiteral("Image Editor");
    if (applicationId == QStringLiteral("motion-editor")) return QStringLiteral("Motion Studio");
    return {};
}

QString applicationSettingsKey(const QString& applicationId) {
    QString id = applicationId;
    id.replace(QLatin1Char('-'), QLatin1Char('_'));
    return QStringLiteral("applications/") + id + QStringLiteral("_executable");
}

QStringList siblingSearchDirectories(const QString& applicationId, const QString& applicationDirectory) {
    const QDir app_dir(applicationDirectory);
    QStringList directories{app_dir.absolutePath()};
    const QString display_name = applicationDisplayName(applicationId);
    if (!display_name.isEmpty()) directories.append(app_dir.filePath(QStringLiteral("../") + display_name));
    for (const auto& up : {QStringLiteral(".."), QStringLiteral("../..")}) {
        for (const auto& configuration : {QStringLiteral("Release"), QStringLiteral("Debug")}) {
            directories.append(app_dir.filePath(up + QLatin1Char('/') + applicationId +
                                                QLatin1Char('/') + configuration));
        }
    }
    for (auto& directory : directories) directory = QDir::cleanPath(directory);
    directories.removeDuplicates();
    return directories;
}

QString installationRegistryKey(const QString& applicationId) {
    return QStringLiteral(
        "HKEY_CURRENT_USER\\Software\\Tonho Studios\\Creative Suite\\Installations\\") + applicationId;
}

QString registeredInstallationExecutable(const QString& applicationId, const QString& registryKey) {
#if defined(Q_OS_WIN)
    if (applicationId.isEmpty() || registryKey.isEmpty()) return {};
    const QSettings registration(registryKey, QSettings::NativeFormat);
    const QString install_path = registration.value(QStringLiteral("InstallPath")).toString();
    if (install_path.isEmpty()) return {};
    QString executable = registration.value(QStringLiteral("Executable")).toString();
    if (executable.isEmpty()) executable = applicationBaseName(applicationId) + kExecutableSuffix;
    // The registered name must stay inside the installation folder.
    if (executable.contains(QLatin1Char('/')) || executable.contains(QLatin1Char('\\'))) return {};
    const QFileInfo info(QDir(install_path).filePath(executable));
    return isRunnableFile(info) ? info.absoluteFilePath() : QString{};
#else
    static_cast<void>(applicationId);
    static_cast<void>(registryKey);
    return {};
#endif
}

bool rememberApplicationExecutable(const QString& applicationId, const QString& executablePath) {
    if (applicationId.isEmpty() || executablePath.isEmpty()) return false;
    auto settings = sharedApplicationSettings();
    settings.setValue(applicationSettingsKey(applicationId), executablePath);
    settings.sync();
    return settings.status() == QSettings::NoError;
}

QString findApplicationExecutable(const QString& applicationId,
                                  const QString& applicationDirectory,
                                  const SearchOptions& options) {
    const QString base = applicationBaseName(applicationId);
    const QString key = applicationSettingsKey(applicationId);

    if (const auto own = existingFile(QSettings().value(key).toString()); !own.isEmpty()) return own;
    if (const auto shared = existingFile(sharedApplicationSettings().value(key).toString());
        !shared.isEmpty()) {
        return shared;
    }

    for (const auto& directory : siblingSearchDirectories(applicationId, applicationDirectory)) {
        const QDir dir(directory);
#if defined(Q_OS_WIN)
        const QStringList names{base + kExecutableSuffix};
#else
        // Without the Windows suffix; the bundle layout is only meaningful for the sibling apps.
        const QStringList names{base, base + QStringLiteral(".app/Contents/MacOS/") + base};
#endif
        for (const auto& name : names) {
            const QFileInfo info(dir.filePath(name));
            if (isRunnableFile(info)) return info.absoluteFilePath();
        }
    }

    const QString registry_key = options.installationRegistryKey.isEmpty()
        ? installationRegistryKey(applicationId) : options.installationRegistryKey;
    if (const auto registered = registeredInstallationExecutable(applicationId, registry_key);
        !registered.isEmpty()) {
        return registered;
    }
    return QStandardPaths::findExecutable(base);
}

QStringList positionalArguments(const QStringList& arguments, const QStringList& valueOptions) {
    QStringList positional;
    for (qsizetype i = 1; i < arguments.size(); ++i) {
        const QString& argument = arguments.at(i);
        if (argument.startsWith(QLatin1Char('-'))) {
            if (valueOptions.contains(argument)) ++i;
            continue;
        }
        positional.append(argument);
    }
    return positional;
}

} // namespace creative_suite::app_locator
