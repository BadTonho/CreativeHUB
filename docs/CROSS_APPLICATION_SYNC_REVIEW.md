# Cross-Application Sync Review (2026-12-04)

[English](CROSS_APPLICATION_SYNC_REVIEW.md) · [Português (pt-BR)](CROSS_APPLICATION_SYNC_REVIEW.pt-BR.md) · English is authoritative if the versions differ.

**Status:** Analysis record. Reviewed at commit `8b57b14` by reading the code.
Findings S1–S5, the missing boundary coverage, and the documentation drift
were fixed afterwards (2026-12-04); each finding ends with its resolution. The
minor risks remain open. Line references point to `8b57b14` and may drift.

This review covers how the Hub, Video Editor, Image Editor, and Motion Studio
keep linked documents, published outputs, launches, and shared settings in
step. The contracts themselves are described in
[Cross-Application Compatibility](CROSS_APPLICATION_COMPATIBILITY.md) and
[Hub backups](hub/BACKUPS.md).

## Sync paths reviewed

| Path | Mechanism |
| --- | --- |
| Video → Image | Video launches the Image Editor with `--linked-source`, `--linked-document`, `--publish-output`. On Save, the Image Editor writes the `.cimg` and then publishes the PNG atomically (`QSaveFile`). Video polls the PNG every 500 ms (size + modification time) and decodes changes on a worker thread. |
| Video → Motion | Video writes a version-1 `handoff.json` (`libs/motion-handoff`) and launches Motion Studio with `--motion-handoff-request`. On Save, Motion exports to a temporary file and atomically replaces the published render. Video polls the render every 500 ms. |
| Motion → Image | Per-layer `.cimg` sidecar. Motion polls the published PNG every 750 ms and decodes it with `QImageReader`. |
| Hub → editors | The Hub launches an application, optionally with a project path, and backs up and relocates paths in `.cimg`, `.csp`, and `.motion` documents. |
| Shared settings | Language preference in the suite-wide INI namespace `CreativeSuite/LanguagePreferences` (`libs/translations`). |

## What works well

- Publications are atomic: `QSaveFile` for Image PNGs and documents, and a
  temporary render that replaces the last valid one for Motion.
- Concurrent writers are rejected: a lock file plus a SHA-256 baseline in the
  Image Editor, and a lock file plus `document_revision` in Motion Studio.
- Asynchronous refresh results are discarded when the project was replaced
  (`project_generation_`) or when the file changed again during decoding.
- The Hub's maximum backup versions (`project_backup_paths.h`: Image 31,
  Video 45, Motion 18) match each editor's current writer version.

## Findings

### S1. Hub "Open project" does not open the project

The Hub calls `m_launcher.launch(app, {filePath})`
(`apps/hub/src/ui/main_window.cpp:489`), but no editor reads a positional
project argument:

- the Video Editor reads only renderer options (`settings/renderer_startup.cpp`);
- the Image Editor's `QCommandLineParser` defines only the `--linked-*` options;
- Motion Studio reads only `--motion-handoff-request`.

The application starts with no project loaded. The Hub still records the
project in its recent list, because its success check only confirms that the
process started. `test_app_launcher` checks executable discovery, not that the
consumer opens the file.

**Resolution:** each editor opens its positional argument at startup through
its existing Open path (see [Hub project launch](CROSS_APPLICATION_COMPATIBILITY.md#hub-project-launch)).
Covered by `app-locator-test` and `creative-suite-main-editor-startup-project`;
native Hub launch remains a manual check.

### S2. Installed editors cannot find each other on Windows

The installer places each application in its own directory:
`{localappdata}\Programs\Tonho Studios\{AppName}`
(`packaging/windows/creative-suite-app.iss:32`). `app_locator`
(`libs/app-locator/src/app_locator.cpp`) searches only:

1. a remembered QSettings override;
2. the calling application's directory, then `../<id>/{Release,Debug}` and
   `../../<id>/{Release,Debug}`;
3. `PATH`.

It does not read
`HKCU\Software\Tonho Studios\Creative Suite\Installations\<id>\InstallPath`,
which the installer writes and the Hub already uses. In an installed layout,
the first linked edit in the Image Editor or Motion Studio asks the user to
locate the executable. The chosen path is stored under each editor's own
QSettings identity, so the Video Editor and Motion Studio remember it
separately. Neither the remembered path nor the installed layout is covered
by `app_locator_test`.

**Resolution:** `app_locator` also searches `../<display name>` and the Windows
installation registration, and a chosen executable is stored in the suite-wide
namespace `CreativeSuite/Applications` (see [Locating another suite application](CROSS_APPLICATION_COMPATIBILITY.md#locating-another-suite-application)).
Covered by `app-locator-test`; installed-editor checks remain manual.

### S3. Image → Motion → Video changes do not propagate

When the Image Editor publishes, Motion Studio refreshes the affected layer
(`refreshLinkedImagePublications`,
`apps/motion-editor/src/ui/main_window/main_window_image_links.cpp:260`).
`startLinkedPublication()` is called only from `saveComposition()`
(`main_window_documents.cpp:354`). The refresh does not mark the `.motion`
document dirty, so the Video Editor's linked render, used by preview and
export, keeps showing the old image with no indication that it is stale.

**Resolution:** a decoded linked-image publication republishes the saved
composition while it is linked; a handoff reopen also republishes when a
linked image is newer than the render. Covered by
`creative-suite-motion-editor-handoff`.

### S4. A coalesced republication can publish unsaved edits

If Save is used while a linked export is running, `startVideoExport()` returns
early and `linked_publication_pending_` stays set. When the export finishes,
`finishExport()` starts another publication
(`apps/motion-editor/src/ui/main_window/main_window_jobs.cpp:264`). That export
builds its snapshot from the live in-memory document, not from the last saved
revision. Edits made after the second Save are published, which breaks the
documented rule that unsaved changes are not transmitted.

**Resolution:** every linked publication renders `saved_data_`, the last saved
revision, including **Export Video** in a linked composition. Covered by
`creative-suite-motion-editor-handoff`, which fails without the fix.

### S5. "Publication pending" is not persisted

`linked_publication_pending_` exists only in memory. If a linked export fails
or is cancelled and Motion Studio is closed, nothing in `handoff.json` or the
`.motion` document records it. The Video Editor keeps the previous render
indefinitely, and reopening the composition does not retry the publication.

**Resolution:** the pending state is persisted as `<render>.pending`, cleared
only after a successful publication; a handoff reopen republishes while it
exists. Covered by `creative-suite-motion-editor-handoff`.

## Minor risks

- **Change detection uses size + modification time only.** On file systems with
  coarse timestamps (FAT/exFAT 2 s, HFS+ 1 s), two quick saves of the same size
  can go unnoticed.
- **Polling runs on the UI thread.** The Video Editor runs two 500 ms timers at
  all times and calls `file_size` and `last_write_time` for every link
  (`apps/video-editor/src/main_window/main_window_media.cpp:950`). Network drives
  can stall the interface.
- **Inconsistent missing-output handling.** When a linked Image PNG disappears,
  the Video Editor neither logs nor falls back in preview
  (`pollLinkedImageOutputs` skips it silently). A missing Motion render is
  logged and reported.
- **Two decoders read the same published PNG.** The Video Editor uses
  `StillImageDecoder`; Motion Studio uses `QImageReader` with auto-transform.
  Alpha or EXIF orientation could differ between consumers.
- **Fingerprinting cost.** The Image Editor hashes the full `.cimg` with SHA-256
  twice per linked save on the UI thread, which is costly for large documents.
- **No single instance.** Every "Edit" launches a new Image Editor process, even
  when the document is already open. The fingerprint check prevents data loss,
  but the user sees two windows on one document.
- **Different QSettings organizations.** The Hub uses `CreativeSuite`; the
  editors use `Creative Suite`. Only the language preference uses an explicit
  shared namespace.

## Regression coverage at the boundaries

| Boundary | Coverage |
| --- | --- |
| Image → Video refresh, clip-variant isolation, alpha | Covered: `main_window_integration_test` |
| Image Editor stale-writer conflict | Covered: `image_editor_ui_test` |
| Image → Motion refresh and corrupt-publication fallback | Covered: `motion_editor_ui_test` |
| Hub backups for older and current versions | Covered: `hub-backup-format-test` |
| Motion handoff consumer (`openHandoffRequest`, linked publication) | Covered since the fix: `creative-suite-motion-editor-handoff`. Revision conflict remains covered only by the Motion UI suite's same-document save check. |
| Motion render refresh in the Video Editor window (`pollLinkedMotionOutputs`, missing render) | **Partial:** controller level only (`application_media_services_test`) |
| Hub → editor project open | Covered since the fix: `app-locator-test` (argument rule) and `creative-suite-main-editor-startup-project`; Image Editor and Motion Studio wiring is a manual check |
| `app_locator` with the installed layout | Covered since the fix: `app-locator-test` |

## Documentation drift

[Cross-Application Compatibility](CROSS_APPLICATION_COMPATIBILITY.md) no longer
matches the code:

- Its opening section says CSP advances to v31 and native Motion stays at v8;
  the current writers are `.csp` v45 and `.motion` v18.
- Different sections say the Hub accepts "Image v1–30 and rejects v31" and
  "v1–31, rejecting v32". `kMaxBackupImageDocumentVersion` is 31.

**Resolution:** the document now opens with a current-versions table and states
that feature sections record the versions current when each feature landed.

## Remaining work

1. Native checks: Hub **Open project** in each editor, editor-to-editor launch
   from installed applications, and Video Editor refresh after each Motion
   publication (see the Hub and Motion regression indexes).
2. The minor risks above, starting with the inconsistent missing-output
   handling and polling on the UI thread.
3. Video Editor window-level coverage for `pollLinkedMotionOutputs`.

Each fix needs its own regression coverage, changelog entry, and producer and
consumer verification, as required by [AGENTS.md](../AGENTS.md) and the
[regression policy](REGRESSION_POLICY.md).
