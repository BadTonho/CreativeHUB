#pragma once

#include <QString>
#include <QStringList>

namespace creative_suite::app_locator {

// Executable file names a suite application may have on disk, in priority order: the name as given,
// its counterpart with/without a Windows ".exe" suffix, and the macOS bundle layout
// "<name>.app/Contents/MacOS/<name>". The input may carry or omit ".exe"; the result never contains
// duplicates. An empty input yields an empty list.
QStringList executableCandidateNames(const QString& executableName);

// Base executable name of a suite application without a platform suffix, for example
// "creative-suite-image-editor" for the application ID "image-editor". The IDs are `hub`,
// `video-editor`, `image-editor`, and `motion-editor`.
QString applicationBaseName(const QString& applicationId);

// Display name of a suite application, which is also the name of its installation folder
// (`{localappdata}\Programs\Tonho Studios\<display name>` on Windows). Matches the `name` field of
// `packaging/app-versions.json`. Returns an empty string for an unknown ID.
QString applicationDisplayName(const QString& applicationId);

// QSettings key under which a user-chosen executable for a suite application is remembered, for
// example "applications/image_editor_executable" for "image-editor".
QString applicationSettingsKey(const QString& applicationId);

// Directories searched for a sibling application next to `applicationDirectory`, in priority order:
// the directory itself (bundled layout), the installed layout "../<display name>", then the
// canonical development output trees "../<id>/<Configuration>" and "../../<id>/<Configuration>"
// for Release and Debug.
QStringList siblingSearchDirectories(const QString& applicationId, const QString& applicationDirectory);

// Native registry key under which the Windows installer registers an application
// ("HKEY_CURRENT_USER\Software\Tonho Studios\Creative Suite\Installations\<id>"), with the string
// values `InstallPath` and `Executable`.
QString installationRegistryKey(const QString& applicationId);

// Executable registered by the Windows installer for an application: `InstallPath` joined with
// `Executable` (or the default executable name when `Executable` is missing), if that file exists.
// `registryKey` is the native key to read; tests pass a private key. Always empty outside Windows.
QString registeredInstallationExecutable(const QString& applicationId, const QString& registryKey);

// Remembers a user-chosen executable for another suite application in the suite-wide settings
// namespace (INI, user scope, organization "CreativeSuite", application "Applications"), so every
// editor finds it, not only the one that asked. Returns false when the settings could not be written.
bool rememberApplicationExecutable(const QString& applicationId, const QString& executablePath);

struct SearchOptions {
    // Overrides installationRegistryKey(applicationId); used by tests.
    QString installationRegistryKey;
};

// Finds another suite application's executable. Order: the calling application's own QSettings
// override (legacy, per-editor), the suite-wide remembered executable, the sibling search
// directories, the Windows installation registration, then PATH. Remembered paths are used only
// while they are regular files. Returns an absolute path or an empty string; the caller decides how
// to ask the user when nothing is found.
QString findApplicationExecutable(const QString& applicationId,
                                  const QString& applicationDirectory,
                                  const SearchOptions& options = {});

// Positional (non-option) launch arguments, such as the project path the Hub passes as the only
// argument after the executable. `arguments[0]` (the program) is skipped, as is every argument
// starting with '-' and the argument that follows any option listed in `valueOptions` (options
// that take their value as a separate argument, for example "--renderer").
QStringList positionalArguments(const QStringList& arguments, const QStringList& valueOptions);

} // namespace creative_suite::app_locator
