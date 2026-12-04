# Regression Testing

## Color correction graph, Curves, Power Windows, tracking and CSP v40

| Behavior | Verification |
| --- | --- |
| Color Effects catalog filtering, shared drag MIME, compatible-clip gating, disconnected node creation/selection at the drop point, right-side upper panel placement/resizing, Effects-only toggle, menu action suppression, dock restoration and Undo/Redo | `creative-suite-main-editor-effects-panel`, `creative-suite-main-editor-color-workspace`, `creative-suite-main-editor-color-graph`, `creative-suite-main-editor-color-workspace-integration` |
| Lazy Color page, shared Viewer, clip strip, graph canvas, four scope modes and empty state, Edit dock restoration | `creative-suite-main-editor-color-workspace-integration`, `creative-suite-main-editor-color-workspace`, `creative-suite-main-editor-workspace-page-switch` |
| Graph connection validity, cycle rejection, branch weights/mixing, layout, node add/remove and effect state/parameter edits | `creative-suite-main-editor-color-graph`, `creative-suite-main-editor-color-workspace`, `creative-suite-main-editor-timeline-command-service`, `creative-suite-main-editor-color-workspace-integration` |
| Graph edits in shared Undo/Redo, clip duplication/split and project reopen | `creative-suite-main-editor-adjustment`, `creative-suite-main-editor-project`, Edit controller, `creative-suite-main-editor-color-workspace-integration` |
| Rect/Ellipse windows, ordered Add/Subtract/Intersect, reordering, softness, inversion, Curves qualifier combination, correction mix and alpha preservation | `creative-suite-main-editor-color-graph`, `creative-suite-main-editor-timeline`, `creative-suite-main-editor-timeline-command-service` |
| Power Window graph rejection by the linear GPU effect-stack path and matching CPU graph evaluation in Preview | `creative-suite-main-editor-color-graph`, `creative-suite-main-editor-playback-worker-errors` |
| Viewer context-menu creation, drag geometry, selected-window Inspector controls, tracking menu directions, progress, Escape cancellation, concurrent-edit cancellation and stale-result rejection | `creative-suite-main-editor-color-workspace` |
| Synthetic translation, uniform scale and rotation tracking in both directions, confidence loss and cancellation | `creative-suite-main-editor-power-window-tracker` |
| Power Window geometry keyframe rebase through split and trim, including saved graph versions and adjustment duplication | `creative-suite-main-editor-timeline`, `creative-suite-main-editor-timeline-command-service` |
| Copy/apply complete graphs between clips; preserve target versions; save/apply/rename/remove named versions; reject empty/duplicate names; undo and redo each action | `creative-suite-main-editor-color-workspace`, `creative-suite-main-editor-timeline-command-service`, `creative-suite-main-editor-project` |
| Split and duplicate propagate a clip's named versions; copied grade application transfers graph data without source versions | `creative-suite-main-editor-timeline-command-service`, `creative-suite-main-editor-adjustment` |
| Primary Grade neutral output, parameter limits, Log tonal response, alpha, and shared CPU/OpenGL/Vulkan math | `creative-suite-effects-primary-grade`, `creative-suite-composition-opengl-color`, `creative-suite-composition-vulkan-color`, `creative-suite-main-editor-color-graph`, `creative-suite-main-editor-gpu-color` and `creative-suite-main-editor-vulkan-color` CPU/GPU PlaybackWorker Preview, adjustment composition and lossless export, plus the broader composition and GPU Timeline suites |
| Wheels/Bars parameter synchronization, Log controls, one shared history batch per drag, and Color/Edit values | `creative-suite-main-editor-color-workspace`, `creative-suite-main-editor-color-workspace-integration`, `creative-suite-main-editor-timeline-command-service` |
| Nine Curves families, point limits and editing batches, wrapped hue qualifier, matte preview, alpha and CPU/OpenGL/Vulkan parity for unrefined Curves | `creative-suite-effects`, `creative-suite-main-editor-color-graph`, `creative-suite-main-editor-color-workspace`, `creative-suite-composition-opengl-color`, `creative-suite-composition-vulkan-color`, `creative-suite-main-editor-gpu-color`, `creative-suite-main-editor-vulkan-color` |
| Scope GPU readback status, FIFO order, bounded staging and collection errors; stale GPU frames are rejected by request identity | `creative-suite-composition-opengl-color`, `creative-suite-composition-vulkan-color`, `creative-suite-main-editor-color-workspace-integration` |
| CPU/GPU full-canvas still capture, stale revision/no-frame handling, source clip/frame provenance, Gallery rename/remove | `creative-suite-main-editor-playback-worker-errors`, `creative-suite-main-editor-color-workspace`, MainWindow integration |
| Vulkan ApplyMask and MaskedBlend use the same Rec. 709 RGB coverage and exact alpha rounding as the shared CPU compositor | `creative-suite-composition-vulkan`, `creative-suite-composition`, `creative-suite-composition-opengl` |
| Gallery reference selection, stale async replies, unavailable/removal reset, Off/Split-screen/Wipe state, page re-entry, and clip/playhead/history/project invariance | `creative-suite-main-editor-color-workspace`, `creative-suite-main-editor-color-workspace-integration` |
| Saved-grade Compare Version selection and mode behavior, exclusive Gallery/version references, re-entry and clearing after clip/project/version changes, graph/playhead/dirty/history invariance, synchronized temporary alternate composition, stale and failed responses | `creative-suite-main-editor-color-workspace`, `creative-suite-main-editor-color-workspace-integration`, `creative-suite-main-editor-playback-worker-errors`, `creative-suite-main-editor-preview`, `creative-suite-main-editor-opengl-preview`, `creative-suite-composition-vulkan` |
| Synthetic comparison pixels: CPU/OpenGL/Vulkan Off identity, left/right split, aspect fit, wipe at 0/50/100%, and draggable divider; Vulkan presentation API modes and endpoints | `creative-suite-main-editor-preview`, `creative-suite-main-editor-opengl-preview`, `creative-suite-composition-vulkan` |
| CSP v40 Power Window save/reopen and v39 migration; v41 audio-mix migration; v42 rejection; autosave/recovery and Hub backup/restoration | `creative-suite-main-editor-project`, `creative-suite-main-editor-autosave`, `hub-backup-format-test`, `hub-backup-manager-test` |
| Qualifier refinement limits, 3x3 denoise, clean levels, In/Out, Gaussian edges, exact alpha, cancellation, CPU/OpenGL/Vulkan parity within one RGB level, and bounded OpenGL resource refusal with a valid CPU reference path | `creative-suite-effects-video-curves`, `creative-suite-main-editor-color-graph`, `creative-suite-composition-opengl-color`, `creative-suite-composition-vulkan-color`, `creative-suite-main-editor-color-workspace` |
| Selected Curves input after upstream nodes, disabled-node inspection, linear GPU-prefix selection, and stale preview rejection after a Viewer frame change | `creative-suite-main-editor-color-graph`, `creative-suite-main-editor-color-workspace`, `creative-suite-main-editor-playback-worker-errors`, `creative-suite-composition-opengl-color`, `creative-suite-composition-vulkan-color` |

Windows Release verification on 2026-10-24 for GPU matte refinement and
selected-Curves input preview: `creative-suite-effects-video-curves`,
`creative-suite-composition-opengl-color`, `creative-suite-composition-vulkan-color`,
`creative-suite-main-editor-color-graph`,
`creative-suite-main-editor-color-workspace`,
`creative-suite-main-editor-color-workspace-integration`, and
`creative-suite-main-editor-playback-worker-errors` passed. OpenGL and Vulkan
tests cover each matte filter, combined order, cancellation, alpha and one-level
RGB parity; OpenGL also exercises bounded-memory refusal while the CPU effects
gate covers the reference processing path.
`creative-suite-composition` failed at its unchanged assertion
“Transparent composition preserves source-mask coverage.” The failure is in the
CPU masked-composition path, which this change does not modify. The separate
broad `creative-suite-composition-opengl` test also has a previously observed
transparent track-matte blend discrepancy (pixel 2, green: CPU 79, GPU 75),
outside Curves behavior. No manual visual check was performed.

The automated checks cover the model, pixel paths, persistence and backup
contracts. Manual Release check: open a project with a visible frame and create a
Primary Grade node. Confirm neutral wheels leave the frame unchanged. Drag each
wheel once, press Undo once, and confirm all three channel values return as one
edit; press Redo and verify the grade. Switch to Bars, edit the same channel
value there, and confirm the Wheels presentation and Edit Inspector show that
value too. Drag one Bars channel slider and confirm Undo/Redo changes the drag
as a single history step. Switch to Log, adjust Shadows, Midtones, Highlights,
and shared Offset, then switch back and confirm the values remain on the node.
Change one channel in the Edit Inspector and confirm Color shows the same value.
Switch among RGB Waveform, RGB Parade, Vectorscope, and RGB Histogram; inspect
the 0–100% grid and separate R/G/B regions where applicable while scrubbing, and
confirm the scopes track the current corrected frame without the Preview border
or letterbox. Select a gap or a clip without a decoded frame and confirm the
empty state. Right-click a node in the Color canvas, add Curves, and confirm the
new node is inserted after it. Add and drag a point on each curve family, remove
an interior point with right-click, and confirm one Undo/Redo reverses a whole
drag. Enable the qualifier, set Hue minimum to 350 and maximum to 12, adjust
saturation/luminance ranges and softness. Adjust Denoise, Clean Black, Clean
White, In/Out, and Blur; switch between Matte and Highlight and confirm only the
Inspector preview changes while the Viewer remains unchanged. Use a clip whose
graph has a correction before Curves; confirm the matte reflects the corrected
upstream image. Disable the selected Curves node and confirm its Inspector
preview still inspects the incoming image. Scrub to another frame, switch clips,
and quickly select another Curves node; confirm a delayed preview never replaces
the current selection. Save/reopen the project and confirm all
curve points and qualifier settings remain. Open a project with two visual clips, use the Color clip context
menu to Copy Grade on one clip and Apply Grade on the other, then confirm one
Undo restores the target's prior graph and Redo reapplies the copied graph.
On the Grade Versions panel, save the current graph, rename the snapshot, apply
it after changing the current graph, and remove it; confirm each operation is
one shared Undo/Redo step. Save/reopen and restore a Hub backup with Gallery
stills and a named grade version. Confirm a v36 project opens with no saved
versions. Confirm a v37 project opens without Curves and a future v43 project is
refused by the Hub. This manual visual check is documented and remains pending; it is not
run as part of the current implementation pass.

Manual Effects check: select a compatible visual clip in Color and confirm the
top-right Effects button is visible. Open it and confirm the catalog appears to
the right of the node canvas, within the upper Viewer/canvas row. Drag the
divider to resize the panel and confirm the Viewer and node canvas remain
usable. Confirm the View menu does not expose an action that opens an empty
Effects dock in Color. Drag Grayscale, Brightness, Contrast, Saturation, and
Primary Grade separately onto free canvas space, then onto an existing node
and a cable; each drop should create a selected, disconnected node at the
pointer position. Connect a node through its ports, edit its parameters, and
verify the Viewer updates. Undo and Redo the graph edit, then save and reopen
the project and confirm the graph and connection persist. Close Effects and
leave Color; confirm the catalog returns to its dock and the prior dock layout
is restored. Confirm the Effects button continues to open the dock group in Edit
and Fusion. This manual interaction check remains pending until performed in
the native UI.

Manual Power Window check: open a project with a visible video clip, select a
correction node in Color, and right-click the Viewer to create a rectangle and
an ellipse. Drag each outline to move it, resize from a corner, and rotate from
its rotation handle. Select each window in the Inspector, change softness and
inversion, set the second window to Subtract or Intersect, then reorder the
list and verify the rendered correction follows the new order. Start Track
Forward and Track Backward separately; confirm the progress dialog stays
responsive, Escape cancels, confidence loss reports the stop frame, and no keys
are written after that point. Edit the grade during a track and confirm the
request is cancelled without overwriting the edit. Undo once to remove a
completed tracking run and Redo to restore it. Switch to Edit and back to Color
and confirm the clip's grade and windows remain. This native visual and
interaction check is pending.

Windows Release verification on 2026-10-25: all 12 focused Power Window,
Color workspace, playback-worker, CSP v40 migration, split/trim, autosave,
translation, and Hub backup tests passed. Power Window graphs use the shared
CPU evaluator for Preview/export. Native visual interaction and cross-platform
runtime acceptance remain pending.

Windows Release verification on 2026-10-23: the focused Primary Grade CPU,
OpenGL and Vulkan tests, Color UI and dedicated MainWindow Color integration,
GPU Preview/export, CSP persistence and autosave, Hub backup format and manager,
playback-worker graph evaluation, Adjustment composition, Blur/Fusion
interchange, translations, Timeline command history, and Motion Preview/GPU
consumer tests passed. The Hub backup-manager test passed when run with writable
Qt test application data. Across the focused run and isolated reruns, 19 of 20
selected test entries passed. The broader
`creative-suite-main-editor-main-window` test still fails at its operating-system
Timeline drop assertion after the Color-focused checks; no Color rendering or
scope assertion failed. Native visual interaction was not run and remains
pending as described above.

## Standalone D3D11VA / Vulkan / NVENC input prototype

**Automated coverage present:** `creative-suite-vulkan-decoded-pipeline`, registered
in [prototype CMake](../../../prototypes/vulkan-nvenc/CMakeLists.txt), runs the
real decoder/import/composition/output fixture in
[decoded_pipeline.inc](../../../prototypes/vulkan-nvenc/decoded_pipeline.inc).
See [the contract](../gpu/VULKAN_DECODE_PROTOTYPE.md). Normal application input
selection is unchanged; no editor input integration is accepted by these tests.

| Behavior | Verification |
| --- | --- |
| Hardware NV12 admission, adapter matching, ordinary Vulkan refusal, rejected format | Decoder/output LUID comparison and independent bridge check; existing prototype wrong-LUID creation test; decoded self-test rejects ordinary creation and BGRA/rejected input |
| Colors, channels, visible/padded dimensions and array slices | Twelve H.264/HEVC matrix/range combinations, independent tagged patch checks, RGB tolerance 2/exact alpha against CPU and a 322x182 padded source |
| Two imports, FIFO/stale tickets, source lifetime after decoder destruction | Direct input bridge test submits two retained sources, refuses a third/out-of-order ticket, collects after decoder teardown and reuses/discards slots |
| Reset/device change, bounded capacity and faults | Backward seeks explicitly re-prepare a changed decoder device; 1 MiB test session verifies Busy and reduction to one; injected submit-after-conversion/collect failures retire safely |
| Full pipeline, cancellation and destination safety | All four input/output combinations with both NVENC output codecs, HEVC input end to end, CPU/native composition parity, decoded mean RGB tolerance 12, dimensions/count/PTS, cancellation and encoder-failure sentinels |
| OpenGL consumer preservation | Required GPU video-pipeline test retains tagged conversion, decode/Fusion/export and recovery coverage; shared OpenGL and Motion native tests exercise the extracted converter |
| No input/output downloads in measured native cases | Release decoded benchmark asserts zero decoded downloads/output readbacks/explicit encoder upload; source-overlay uploads and GPU copies remain counted |

The [Windows record](../performance/VULKAN_DECODE_PIPELINE_WINDOWS_2026-10-17.md)
separates native acceptance from unavailable 4K runs, transfer/counter boundaries,
decoder memory and portable builds. Unsupported-host skips do not count as native
acceptance. Actual driver removal/watchdog expiry, human editing, editor input
integration, other adapters/drivers and Linux/macOS interoperability remain pending.
Windows Release verification on 2026-10-17: **31/31 scoped CTest entries passed
without skips**, 14 required native executions passed with synchronization
validation and no VUID/Sync hazards, and the expected native 4K refusal preserved
an existing destination with no partial output. The disabled Vulkan/media shared
build passed. The report retains the separate acceptance/performance boundaries.

## Integrated Vulkan native NVENC export

**Automated coverage present:** existing registered render-export tests cover
parameter policy (effective rates/bitrates), recoverable Busy versus technical
failure and compatible RGBA behavior. The new
`creative-suite-main-editor-vulkan-native-export` and
`creative-suite-main-editor-vulkan-native-retirement` entries are registered in
[UI tests](../../../apps/video-editor/tests/ui/CMakeLists.txt); their shared
[fixture](../../../apps/video-editor/tests/ui/vulkan_native_export_test.inc)
exercises the real offline renderer on its worker. Unsupported-host skips are
not native acceptance. See [the contract](../gpu/VULKAN_NATIVE_EXPORT.md).

| Behavior | Verification |
| --- | --- |
| Qualified/custom-equivalent tuples, unqualified 320x180, incompatible codec/backend, forced RGBA, rejected format | Registered export policy/native tests; required native `--qualify-native` checks all 60 preset tuples with H.264/HEVC, decoded dimensions/colors and packet PTS |
| Opaque reservation lifetime, concurrent leases, budget saturation, one-flight reduction and no premature pool reuse | Shared Vulkan tests; native export tests reserve 180/250 MiB and verify reduction or nontechnical recovery; prototype retains FIFO/ticket and source lifetime coverage |
| Ordered native/readback/CPU FIFO, faults in submit/collect, callbacks and preserved outputs | Native export fault seams check exact frame positions and decoded temporal markers; native cancellation/encoder failure retain sentinel bytes |
| Whole-frame CPU recovery into a bounded destination, same encoder/codec, audio and Fusion | Native export faults verify counted uploads and unencoded-frame replay; masked/rotated/ordered-effect Fusion compares CPU/native pixels with existing RGB/alpha tolerances, then lossy decode; trimmed embedded audio RMS and timestamps are verified |
| Unconfirmed retirement prevents CPU reuse and pool/device destruction | Isolated native-retirement entry checks reservation retention, failed reinitialization, aborted export, preserved destination and app error code; retained resources intentionally live until that process exits |
| Two Viewers while native export runs, revisions, resize/grayscale, transitions and close | Vulkan preview test `--require-gpu --native-bridge`; native queue destruction with processing pending is in the export test |

Windows Release evidence (2026-10-16): **29/29 scoped CTest entries passed without
skips**, the required native matrix passed all 60 tuples, and synchronization
validation reported no VUID/Sync hazards. Both export-only and concurrent-Viewer
comparisons use 30 warm-up frames, 180 samples and three trials at 1080p/1440p/4K.
[The result record](../performance/VULKAN_NATIVE_EXPORT_WINDOWS_2026-10-16.md)
retains every trial, parameter controls, diagnostics and the 4K Viewer-tail limits.
The shared library also builds with Vulkan/media disabled.

Manual acceptance still pending: representative human editing with real projects,
additional drivers/adapters, actual device removal/watchdog expiry and native
Linux/macOS. A simulated unconfirmed retirement does not prove an induced driver
hang. Native decoder-surface import remains planned, not implemented.

## Separate Vulkan / NVENC prototype

**Automated coverage present:** [prototype self-test](../../../prototypes/vulkan-nvenc/main.cpp)
registered as `creative-suite-vulkan-nvenc-prototype` in
[its optional CMake target](../../../prototypes/vulkan-nvenc/CMakeLists.txt).
The option is OFF by default; a skipped unsupported-host test does not establish
native acceptance. The [Windows report](../performance/VULKAN_NVENC_PROTOTYPE_WINDOWS_2026-10-16.md)
records required-hardware execution and reproducible comparison commands.

| Behavior | Verification |
| --- | --- |
| Explicit opt-in, unmatched LUID, unavailable/rejected format, invalid reservation limits | Self-test: ordinary device refuses the bridge, impossible adapter identity fails creation, controlled format rejection, zero/excess/exhausted budgets |
| Two simultaneous frames, saturation, FIFO, invalid/stale tickets, reuse, one-slot capacity | Self-test submits retained source/destinations, rejects a third and out-of-order collection, retires/reuses tickets, reduces to one under a known-byte limit |
| Cancellation and shutdown with consumers pending | Cancel submission/collection, collect after cancelled wait, discard and destroy while pending; injected export cancellation/failure preserves an existing destination |
| BGRA channels, orientation, alpha, transforms, opacity, ordered effects | Explicit unmeasured native readbacks against CPU using existing RGB tolerance 2 and exact alpha; composition plus encoder checks use generated fixtures |
| Real H.264 and HEVC NVENC output | Decode/dimension/count/marker checks, packet PTS in 1/30 units and existing lossy mean RGB tolerance 12; codec errors remain fatal |
| No full CPU output transfer in measured native mode, bounded reservations | Benchmark asserts zero pipeline readback/explicit encoder upload, excludes oracle downloads, accounts source uploads and both GPU copies, enforces combined known bytes <= 256 MiB |

Run the required native self-test with `CREATIVE_SUITE_VULKAN_VALIDATION=1`,
`VK_LAYER_VALIDATE_SYNC=1` and `--require-native` on Windows/NVIDIA. Re-run shared
Vulkan/OpenGL, media encoder, Video timeline/preview/export, Motion composition/
texture/export, Image canvas and interchange consumers after changes to this
shared boundary. Also build `creative-suite-composition-opengl` with
`ENABLE_VULKAN_RENDERER=OFF` and `BUILD_VIDEO_MEDIA_LIBRARY=OFF`. Keep performance
runs separate from validation layers and concurrent builds/tests.

Windows Release verification (2026-10-16): 27/27 scoped CTest entries and eight
required native executions passed without skips; synchronization validation
reported no VUID/Sync hazards. Both available NVENC codecs passed the prototype
self-test. The Vulkan/media-disabled shared build passed. See the report for
limits, all benchmark trials, executable paths and modification times.

At the prototype stage, editor selection/recovery and audio were not covered;
the integrated section above now has separate evidence. Human real-project
editing and direct decoder-surface imports remain separate pending work. Other Windows adapters/drivers and Linux/macOS
interop acceptance remain pending. This prototype does not expose a UI control.

## Fusion Gaussian Blur

| Behavior | Automated verification |
| --- | --- |
| A `.csp` passed as the positional launch argument (Hub **Open project**) opens at startup instead of the unsaved-project recovery offer; `--renderer <value>` is not mistaken for a project | `tests/application/main_window_integration_test.cpp --startup-project-only` (`creative-suite-main-editor-startup-project`) and `app-locator-test`; wiring in `apps/video-editor/src/main.cpp`. Native Hub-to-editor launch is in the [Hub development launch checklist](../../hub/validation/REGRESSION_TESTING.md#manual-development-launch-checklist). |
| Executables chosen in **Locate Image Editor** / **Locate Motion Studio** are remembered suite-wide; installed editors are found without asking | `app-locator-test`; native check is step 8 of the [Hub Windows checklist](../../hub/validation/REGRESSION_TESTING.md#manual-windows-checklist) |
| Startup loads the per-app selected downloaded/bundled Qt catalog before the editor window; General Settings persists System language, English, or pt-BR for next launch | `tests/ui/translation_catalog_test.cpp` (`creative-suite-main-editor-translation-catalog`), `tests/settings/settings_dialog_test.cpp` (`creative-suite-main-editor-settings-dialog`), and `creative-suite-translations`; startup integration is in `apps/video-editor/src/main.cpp`, with bundled resource in `resources/translations.qrc`. |
| Visible Edit, Fusion, Render, Settings, dialogs, menus, tooltips, queue states, and accessible labels use pt-BR | `languages/video-editor/pt_BR.ts` / `.qm`; the build compares the tracked `.qm` to its `.ts`. Native visual review of Edit, Fusion, Render, dialogs and tooltips remains **pending**; follow [translation acceptance](../../TRANSLATIONS_AND_LANGUAGE_PACKS.md#regression-and-acceptance). |
| Radius/alpha/padding/border reference, executor and cancellation | `creative-suite-effects` |
| Effects/Favorites/Functions availability, search/Add/Enter/MIME, selection and typed cable insertion/refusal | `creative-suite-main-editor-effects-panel`, `creative-suite-main-editor-shortcut-manager`, `creative-suite-main-editor-fusion-workspace`, `creative-suite-blur-interchange` |
| Ordered Color/Blur stages, masks, text/media profiles, source windows, GPU/CPU recovery, history, duplication, cuts/trims/FPS, v1–v3/v31/v8 and recovery | `creative-suite-blur-interchange`, `creative-suite-composition-interchange`, `creative-suite-mask-interchange` |
| Complete Preview/export frames before encoding, existing graphs and direct/GPU export | `creative-suite-main-editor-fusion-composition`, `creative-suite-main-editor-gpu-timeline`, `creative-suite-main-editor-render-export`, `creative-suite-main-editor-gpu-export` |
| Real-reader CSP v39 backup/restoration with Color Curves, qualifier, graph versions, expanded Primary Grade and Log values, Gallery sidecar, Blur and external Inputs; future v43/Motion v19 | `hub-backup-format-test`, `hub-backup-manager-test` |

See [Gaussian Blur](../features/GAUSSIAN_BLUR.md) for reproducible pending manual
checks. Windows automation does not establish macOS/Linux or driver acceptance.

[Shape-mask interchange](../../COMPOSITION_INTERCHANGE.md) adds editable shared
Rectangle/Ellipse masks on sources, effects and Transform. Coverage and scalar
curve slicing are shared; the mask delivery introduced Motion v8 and CSP v31 (current writers are listed in [Cross-Application Compatibility](../../CROSS_APPLICATION_COMPATIBILITY.md#current-document-versions).
Automated coverage: `creative-suite-mask-interchange`, shared composition/
OpenGL, native Motion preview/export/history/persistence, and Hub backup gates.
Native UI and platform acceptance remain separately pending.

[Composition interchange](../../COMPOSITION_INTERCHANGE.md): automated coverage is registered as `creative-suite-composition-interchange` in application tests (both editors required). Native menu, font and platform acceptance checks are documented there and remain pending until recorded.

## Functions icon cards

**Automated coverage present:** `tests/settings/shortcut_manager_test.cpp`
(`creative-suite-main-editor-shortcut-manager`, registered in
[settings tests](../../../apps/video-editor/tests/settings/CMakeLists.txt)) checks
icons for every catalog entry at normal/high density, card row sizing, spacing,
full-name tooltips and distinct normal/hover/focus-selection rendering in light
and dark palettes. Existing Functions lifecycle/search/keyboard/drag regressions
and MainWindow activation/drop/history integration remain part of the gate.

Windows Debug verification (2026-10-14): the shortcut/Functions and MainWindow
CTest entries passed. Edit, Fusion and compact-window offscreen snapshots were
visually inspected, using an installed font for the headless Windows preview.
The canonical `build/apps/video-editor/Debug/creative-suite-video-editor.exe`
was rebuilt and verified at 2026-10-14 16:04:05 UTC. This does not establish native
display/driver or macOS/Linux acceptance.

For reproducible offscreen snapshots, run the Debug shortcut-manager test binary
with `--functions-preview-dir <output-directory> [font-file]` and
`QT_QPA_PLATFORM=offscreen`. An installed font can be supplied explicitly when
the headless font database has no system fonts; the font is never copied into
the project.
It writes Edit, Fusion and compact-window PNGs without changing user settings.
Native manual check (pending): open Functions in Edit/Fusion, hover/select cards,
resize and scroll, check icon/text alignment and elided-name tooltips, and use
arrow keys, Enter, double click and drag. Repeat at native display scaling and
in dark/light themes; native macOS/Linux acceptance remains pending. No project
format, application version or rendering-engine change is involved.


## Audio workspace

| Behavior | Verification |
| --- | --- |
| Bus creation/rename/removal, route/send references, gain and pan limits, bus deletion rerouting, snapshot restore, and Master settings | `tests/timeline/timeline_model_test.cpp` (`creative-suite-main-editor-timeline`) |
| Track/bus/Master commands, Undo/Redo for bus deletion and routing, grouped fader/pan drags, and invalid references | `tests/timeline/timeline_command_service_test.cpp` (`creative-suite-main-editor-timeline-command-service`) |
| Synthetic PCM track and clip EQ response, compression and block state, bypass, clip-before-track chain order, envelope/fade interaction, sends, routes, pan, solo/mute precedence, meters, and Preview/export parity | `tests/playback/timeline_audio_mix_test.cpp` (`creative-suite-main-editor-timeline-audio-mix`) |
| Offline export applies stereo balance, saved bus routes, pre-fader/post-fader send behavior, effects and Master gain | `tests/ui/render_export_test.cpp` (`creative-suite-main-editor-render-export`) |
| CSP v43 clip/track save/open, v1-v42 defaults, invalid references/parameters and v44 rejection | `tests/project/project_file_test.cpp` (`creative-suite-main-editor-project`) |
| Hub snapshot/restore retains v43 clip and track effect data and future v44 is rejected | `apps/hub/tests/test_backup_formats.cpp` (`hub-backup-format-test`) and `test_backup_manager.cpp` (`hub-backup-manager-test`) |
| Audio navigation, editable Timeline, track/bus controls, track effects editor, temporary solo, meters, save/reopen and Edit layout restoration; Edit Inspector clip effects editor | `tests/application/main_window_integration_test.cpp` (`creative-suite-main-editor-audio-workspace` and `creative-suite-main-editor-main-window`) |
| Linked clip effect mirroring, split/duplicate, Copy/Paste Attributes, dirty state and Undo/Redo | `tests/timeline/timeline_command_service_test.cpp` (`creative-suite-main-editor-timeline-command-service`) and `tests/ui/edit_workspace_controller_test.cpp` (`creative-suite-main-editor-edit-workspace-controller`) |
| Live Windows device playback, meter movement and Preview/audio synchronization | Manual check below; pending device validation |
| Bundled pt-BR labels and shortcut descriptions | `creative-suite-video-editor-translation-catalog` build target and `creative-suite-main-editor-translation-catalog` test; native visual review remains pending |

Windows Debug verification (2026-10-25): all seven selected CTest entries passed,
covering the MainWindow Inspector, project persistence, audio mix, timeline
commands, Edit controller and Hub backup format. The Hub backup manager and
format tests also passed together, and a final MainWindow plus translation
catalog run passed 2/2. The canonical Debug Video Editor and Hub targets built
successfully. The directly runnable Video Editor output is
`build/apps/video-editor/Debug/creative-suite-video-editor.exe` (15,837,696
bytes; modified 2026-10-25 21:02:33 UTC-03:00); Hub is
`build/apps/hub/Debug/creative-suite-hub.exe` (2,661,888 bytes; modified
2026-10-25 20:59:52 UTC-03:00). Native device playback and visual acceptance
remain pending.

Manual check: open a project with two Audio tracks and video. Switch Edit to
Audio and confirm the audio-only Timeline and prior Edit dock layout. In Edit,
select a video clip with linked audio, open the Inspector Audio tab, add and
enable an EQ, change its high shelf, add a compressor, and audition the clip.
Save and reopen, then export; verify both linked clips retain the same ordered
chain and Preview/export use the same result. Split or duplicate the clip and
copy/paste its Audio Effects attribute to another compatible clip; verify each
operation is undoable. Open a track's Effects editor, add and enable an EQ, change its high shelf, add a
compressor, reorder the chain, and compare Preview during playback. Save,
reopen, and export; verify the order/parameters persist and Preview matches
export for the saved effects chain. Create
two buses, rename one, route a track to a bus, add a send to the other bus, and
exercise pre-fader and post-fader modes. Drag track, bus, and Master faders
and pans, plus send faders; each gesture should undo and redo as one step. Check mute and
multiple solo behavior during Preview, including that mute wins. Save and
reopen; verify bus names, routes, send levels/taps, pan, gain, and mute. Export
with solo enabled and disabled; both exports should use the full saved mix.
Play and check track, bus, and Master meters. Pause, seek, remove a bus and undo
its reroute, switch projects, and confirm stale levels/solo state clear. Repeat
on macOS and Linux when native runtime environments are available.

## Functions workspace catalog

| Behavior | Automated coverage |
| --- | --- |
| Complete catalog, workspace/query updates, unchanged Shift+Space lifecycle, per-item Add/drag rules, actual MIME, Add/Enter/double click, failure/cancel/success dismissal and Render unavailability | `tests/settings/shortcut_manager_test.cpp` (`creative-suite-main-editor-shortcut-manager`) |
| Fusion activation creates graph nodes rather than clip effects; Text/mask selection; Edit filters; Functions Background MIME reaching graph/Timeline with transparent/white defaults; document dirty state and Undo/Redo | `tests/application/main_window_integration_test.cpp` (`creative-suite-main-editor-main-window`) |
| Selected clip filter reports success/failure without history mutation on refusal | `tests/ui/edit_workspace_controller_test.cpp` (`creative-suite-main-editor-edit-workspace-controller`) |

Registrations: [settings/Functions](../../../apps/video-editor/tests/settings/CMakeLists.txt),
[application](../../../apps/video-editor/tests/application/CMakeLists.txt) and
[UI](../../../apps/video-editor/tests/ui/CMakeLists.txt). Existing Effects, Fusion
workspace, Timeline widget, composition, Background and Adjustment regressions
protect the shared catalog and destinations. **Automated coverage present; native
Windows interaction and macOS/Linux graphical acceptance pending.**

Windows Debug verification (2026-10-14): all 10 affected CTest entries passed,
including the final MainWindow and shortcut/Functions reruns. Video Editor and
required test targets compiled successfully. The canonical executable was
verified at `build/apps/video-editor/Debug/creative-suite-video-editor.exe`,
modified 2026-10-14 15:47:41 UTC. That delivery used CSP v30; application version metadata,
Hub and other application executables are unchanged. Native graphical/platform
acceptance remains pending as described below.

Native manual check: open Functions with Shift+Space in Edit, search every
generator/Text/transition, confirm the drag hint and disabled Add, and drag to a
free compatible track/cut. Refuse a collision and confirm the picker stays open;
accept a drop and confirm it closes. Verify Gain is unavailable. In Fusion,
search and add every core/generator/mask/effect node using Add, Enter from search
and list, double click and drag. Confirm Inspector selection, image-cable filter
insertion, mask-cable refusal, correct Background defaults and one-step graph
Undo/Redo without changing the clip effect stack. Clear selection and verify
search remains usable while Fusion Add/drag are disabled. Check query filtering
after workspace changes, Cancel/Escape/outside clicks, successful versus refused
actions, and unchanged normal Space playback. No schema migration is involved.


## Workspace Effects catalog

| Behavior | Automated coverage |
| --- | --- |
| Edit/Fusion/Render availability, category fallback, parent/All filters, favorite persistence and context-safe MIME/activation | `tests/effects/effects_panel_test.cpp` (`creative-suite-main-editor-effects-panel`) |
| Catalog node drops, positions, defaults, disconnected creation, Inspector selection, unavailable selection, removed Add Node controls and retained Grid | `tests/ui/fusion_workspace_test.cpp` (`creative-suite-main-editor-fusion-workspace`) |
| Workspace routing, list/Favorites double-click creation, real document dirty state, Undo/Redo and selection availability without restoring stale cached clip indexes | `tests/application/main_window_integration_test.cpp` (`creative-suite-main-editor-main-window`) |
| Refused Fusion-only/unknown timeline MIME; retained Edit effect/text/transition drops | `tests/timeline/timeline_widget_test.cpp` (`creative-suite-main-editor-timeline-widget`) |
| Text/Input and mask Inspector after catalog creation; existing evaluation, history and persistence | `creative-suite-main-editor-fusion-composition`, `creative-suite-main-editor-fusion-mask`, `creative-suite-main-editor-background-generator` |

Registrations: [effects](../../../apps/video-editor/tests/effects/CMakeLists.txt),
[UI](../../../apps/video-editor/tests/ui/CMakeLists.txt),
[application](../../../apps/video-editor/tests/application/CMakeLists.txt),
[timeline](../../../apps/video-editor/tests/timeline/CMakeLists.txt), and
[rendering](../../../apps/video-editor/tests/rendering/CMakeLists.txt).

**Automated coverage present.** Windows Debug verification (2026-10-14):
all 11 focused CTest entries passed (catalog, MainWindow, project, generators,
masks, composition, graph, command history, timeline widget and workspace
switching). The canonical `build/apps/video-editor/Debug/creative-suite-video-editor.exe`
was rebuilt and verified at 2026-10-14 15:34:49 UTC. The window regression also
protects cleared session selection from stale index-cache restoration. No CSP
schema, application version, Hub or other application changes were required.

Native graphical check (pending): select a video/image/composition and enter
Fusion. Confirm the Node Editor shows Grid with no Add Node selector/button;
check the category mapping in [Effects](../architecture/EFFECTS.md#workspace-catalog).
Drag every new entry to the graph, then double-click list and favorite entries;
confirm selection, free placement, editing and one-step Undo/Redo. Filter drops
split image cables and refuse mask cables; other node drops stay disconnected.
Switch Edit/Fusion with Masks selected, check All fallback and hidden favorites
returning without loss. Remove selection and confirm creation is disabled.
Confirm white Background clips in Edit and transparent Background nodes in
Fusion. Native Windows interaction and macOS/Linux graphical acceptance remain
pending separately from automated offscreen checks.


## Background Generator verification

| Behavior | Automated gate |
| --- | --- |
| Video/Generators hierarchy, parent/All filtering, stable generator MIME, Favorites persistence/removal/drag | `creative-suite-main-editor-effects-panel` (`tests/effects/effects_panel_test.cpp`) |
| White source-free insertion, duration, rejection, one history entry, names through duplicate/split/trim/FPS, v29 persistence/open/autosave and v27/v28 compatibility | `creative-suite-main-editor-background-generator` (`tests/rendering/background_generator_test.cpp`) |
| Edit/Fusion RGBA synchronization, multiple-node selection, node removal, ordinary video/image graphs, canceled dialogs and real video/audio/collision drops | `creative-suite-main-editor-background-generator` |
| Dirty state, color Undo to saved baseline and cancellation in the real application | `creative-suite-main-editor-main-window` |
| Pre-encoding Preview/export parity for the white preset and colored/transparent backgrounds over lower tracks | `creative-suite-main-editor-fusion-composition` |
| Named compositions, graph masks/generators/inputs and signed offsets across backup/restoration; future CSP v44 rejection | `hub-backup-format-test`, `hub-backup-manager-test` |

The generator drag test sends actual Qt drag/drop events directly, without
showing the standalone TimelineWidget. In this Windows/offscreen fixture,
showing that widget at 24 FPS / 100× zoom crashed in Qt track-header text drawing
before any generator insertion. This is a pending graphical check, not a skipped
model/drop assertion; the existing Timeline/application suites remain painting
regression gates, with native graphical acceptance pending below. No production
painting behavior was changed to accommodate this fixture.

Windows Debug evidence (2026-10-14): all 25 selected affected tests passed,
including the Background generator, real-window dirty state, existing Timeline
painting regressions, full pre-encoding Preview/export parity, native GPU and
both Hub backup gates. No tests were skipped. The separate standalone painting
limitation above remains pending and is not counted as validated by this gate.
Video Editor and Hub compiled in their canonical Debug directories. The direct
Video Editor executable is
`build/apps/video-editor/Debug/creative-suite-video-editor.exe`,
modified at 2026-10-14 10:33:55 UTC−03:00 (13:33:55 UTC), 10,220,544 bytes.
Hub Debug was modified at 10:14:20 UTC−03:00, 2,305,024 bytes. No installers,
application version changes, commits or pushes are part of this delivery.

Reproducible native check (pending): open Video > Generators, drag Background to
a free video track and confirm white output and the Background label. Favorite
it, restart and drag it from Favorites. In Edit choose RGBA, cancel and then
accept; verify dirty state and Undo/Redo. Add another Background in Fusion,
change both from Edit and Fusion, remove the chosen node and verify Inspector
selection. Save/reopen, recover and restore a Hub backup; compare a transparent
background over another track in Preview/export. Confirm that ordinary Fusion
Composition and the Fusion catalog Background node remain transparent. Native graphical,
macOS/Linux and font/driver acceptance remain separate from automated coverage.

## Fusion masks verification

| Behavior | Automated gate |
| --- | --- |
| Typed ports, replacement/fanout, property bounds, rotated rectangle/ellipse coverage, inversion, softness, zero/large/off-canvas geometry, bounded cache and cancellation | `creative-suite-main-editor-fusion-mask` |
| Generator/Input/Output alpha, masked Transform/Color/Effect and Merge, transparent-edge blending, mask VIEW, and rejection of empty RGBA/GPU graph results | `creative-suite-main-editor-fusion-mask`, `creative-suite-main-editor-fusion-composition`, `creative-suite-composition`, `creative-suite-composition-opengl` |
| Inspector creation/apply/keyframe/remove, transient VIEW, independent duplication/history, Bezier split/trim continuity for ordinary clips/compositions, FPS, v28 save/open/autosave and v27/29 rejection | `creative-suite-main-editor-fusion-mask` |
| Animated masks in complete Preview/export RGBA frames before encoding; existing transitions, adjustments, internal video offsets, text and cancellation | `creative-suite-main-editor-fusion-composition` |
| Native GPU mask receiver and VIEW parity; bounded mask graph CPU recovery; existing direct presentation, device recovery and no-mask graphs | `creative-suite-main-editor-gpu-timeline`, `creative-suite-composition-opengl` |
| Hub relocation/restoration with mask curves/connections, generators and external Input paths; legacy versions and future-version rejection | `hub-backup-format-test`, `hub-backup-manager-test` |

Windows Debug evidence (2026-10-14): the 33 selected registered tests passed,
including native mask CPU/GPU and pre-encoding Preview/export parity, with no
skips. Video Editor and Hub compiled in their canonical Debug output directories.
The final Video Editor executable is
`build/apps/video-editor/Debug/creative-suite-video-editor.exe`,
modified at 2026-10-14 00:41:57 UTC−03:00 (03:41:57 UTC), 10,145,792 bytes.
Hub Debug was modified at 00:25:49 UTC−03:00, 2,305,024 bytes. No installers,
application version changes, commits or pushes are part of this delivery.

Shared composition consumers remain covered by Motion preview/GPU/export and
Image interactive/GPU raster tests. Existing graph, project, Inspector,
Timeline, playback, recovery and adjustment suites remain regression gates.

Native graphical acceptance is pending: in a video/image and an independent
composition graph, add both masks; connect/reconnect their gold outputs to Mask
inputs, refuse an Image-to-Mask cable, animate the five geometry fields, inspect
VIEW and then return to Output. Confirm Undo/Redo and saved dirty state after
creation/settings/connections/removal, and compare playback/export with a
transparent title, differently sized media, a Merge and an adjustment above.
Repeat split, left/right trim, FPS conversion and independent duplication.
Viewer geometry cannot be dragged. Native macOS/Linux, font/driver variation
and representative small/medium/heavy performance acceptance remain pending.

## Fusion Composition verification

The registered `creative-suite-main-editor-fusion-composition` test in
`tests/rendering/fusion_composition_test.cpp` covers source-free creation,
Background/Text/transparent Output, static text controls and font fallback,
proportional input fitting and straight-alpha Merge. It exercises insertion,
rejection of audio/collisions, Inspector and Functions effects, attribute paste,
duplication by value, movement/reordering, curves through split/trim, FPS
conversion, history, generated duration, persistence/open and autosave. Real Qt
drops and the Fusion workspace operate without a primary media selection.

Worker/export fixtures compare complete RGBA frames before encoding for solid
Background, Text, input-video offsets (including negative time and EOF), a
transparent composition below an adjustment and overlapping visual transitions.
Node Viewer and canceled export are included. The GPU Timeline regression adds
Background/Text/Merge parity through the native graph backend and requires that
GPU work actually occurred. The main-window test checks insertion/effects dirty
state, save and undo to the saved baseline. `hub-backup-format-test` preserves
generator data, graph input paths and signed offsets through relocated restore;
`hub-backup-manager-test` rejects future CSP v44. Existing graph, timeline, playback,
project, autosave, Inspector, adjustment and export gates remain relevant.

CSP v27 also round-trips optional cubic Bezier easing for clip/node curves;
legacy versions retain their previous interpolation-reading behavior. Generator
properties remain static, while existing Transform/Brightness animations apply.

Reproducible native check (pending, separate from implementation): drag Fusion
Composition from Effects > Video, enter Fusion, set a Background color/alpha,
add Text, change its font/size and Apply Text, connect through Merge to Output,
and select VIEW on each node. Return to Edit, change clip opacity and animate
Transform; split/trim an input video and verify no restart. Add a transition and
an upper Adjustment Clip, export, save/reopen and restore a Hub backup. Record
OS/GPU/driver/font details. Native UI, accelerated encoder and macOS/Linux
acceptance remain separate from automated coverage.


The [Windows/NVIDIA pipeline](../gpu/GPU_PIPELINE.md) adds native codec verification
(`creative-suite-hardware-video-pipeline-tests --require-hardware`), ordered clip
effect parity in the shared OpenGL test, and transparent Fusion graph parity in
`creative-suite-main-editor-gpu-timeline`. Acceptance requires actual native
backend execution; skipped runtime/context tests never qualify a device. The
pipeline contract records integration and manual acceptance gates.

On the NVIDIA reference device also run
`build/apps/video-editor/tests/rendering/Release/creative-suite-main-editor-gpu-video-pipeline-tests.exe`
with `QT_QPA_PLATFORM=windows`. This explicit target fails for missing hardware;
it verifies native conversion/retention, NVENC D3D11 input, application preview,
effects/Fusion, three-track export, audio stream publication, cancellation,
destination preservation, and fresh retry. Its pre-encoding parity readbacks are
verification operations; production transfer counters are asserted separately.

This document defines detailed regression coverage for the Video Editor.
The required policy for every current and future application is in
[`../REGRESSION_POLICY.md`](../../REGRESSION_POLICY.md). Every implemented rule
should have either an automated test or a documented manual validation step
before the related change is considered complete.

### Windows Debug result, 2026-10-14

The Video Editor and Hub canonical Debug applications and affected test targets
built successfully. All 25 selected CTest entries passed in the final state:
24 passed in the broad run; Fusion workspace passed after correcting a test
that accessed the erased last Brightness curve. That removal implementation is
unchanged from the previous commit. The final expanded Fusion Composition test
also passed (7.64 seconds), including legacy-node gating and signed time limits.
The native GPU Timeline gate passed with Background/Text/Merge parity and no
skip; preview/export RGBA comparisons use the software FFV1 export fixture.
This does not establish hardware encoder or native UI/platform acceptance.

Verified runnable application outputs (America/Sao_Paulo, UTC-03:00):

- `build/apps/video-editor/Debug/creative-suite-video-editor.exe`, modified
  2026-10-13 23:57:13, 10,049,024 bytes.
- `build/apps/hub/Debug/creative-suite-hub.exe`, modified
  2026-10-13 23:45:40, 2,305,024 bytes.

Application versions remain unchanged. No installers, commits or pushes were
created. Documentation links and `git diff --check` were checked separately.

## Adjustment Clip verification

`tests/rendering/adjustment_clip_test.cpp`, registered in
`tests/rendering/CMakeLists.txt` as `creative-suite-main-editor-adjustment`,
exercises the following observable contracts:

| Behavior | Verification |
| --- | --- |
| Creation, selection and controls | Actual Qt drop events create five seconds on video tracks; collisions, audio tracks, transition drops and read-only Timeline are rejected. The real Edit workspace enables all transform/keyframe controls, Functions' existing effect insertion and Duplicate Adjustment Clip. |
| Editing and history | Stable identities; movement, track reordering, trim/extension, split, duplication, deletion, attribute paste, undo/redo and FPS conversion. Source timing remains zero; partial linear/Bezier curves retain sampled values through split and trim. |
| Composed pixels | Synthetic sources, strength 0/50/100%, black exposed transform areas, higher layers, stacked adjustments, no lower content, disabled neutral stacks and cancellation. Worker checks include cuts, lower transitions, text, Fusion and linked Motion publication sampling. |
| Preview/export parity and routing | Borrowed RGBA export frames are compared byte-for-byte with PlaybackWorker output before encoding; FFV1 decoded output is checked with RGB tolerance 6 for the existing RGBA/YUV conversions. Stacked transformed adjustments, a cut, Fusion and an upper layer repeat pre-encoding parity. Deterministic GPU adapters prove ordinary frames resume GPU after adjusted CPU frames without warnings or GPU failure. |
| Optional GPU Adjustment stages | `creative-suite-main-editor-gpu-timeline` and `creative-suite-main-editor-vulkan-timeline` compare CPU/GPU zero, partial and full strength, ordered filters, transforms, exposed black areas and stacked adjustments; they cover cancellation, rotation support/refusal and one-target resource pressure. Preview compares a transitioning lower composite and upper text with CPU while asserting direct GPU texture delivery, then holds bounded output leases until the Adjustment path returns the same frame through CPU fallback. Offline FFV1 export exercises the selected backend and compares every prepared frame with the CPU Adjustment reference. Unsupported operations retain the CPU fallback. |
| Persistence and diagnostics | v26 save/reopen and autosave, no source/text fields, rejection of adjustment in v25 and invalid media fields. Source preparation failure is logged before worker feedback. Hub producer/consumer restoration is in `hub-backup-format-test`. |

Relevant existing gates remain Timeline/model/command-service/trim/geometry/UI,
project/autosave, playback worker/controller/frame navigation, effects panel,
Edit controller, main window, transform/text composition, render export and
Hub backup format/manager. The Adjustment test runs Qt offscreen with audio
output disabled; native GPU tests and human acceptance remain separate.

Manual check (pending native graphical acceptance):

1. Launch `build/apps/video-editor/Debug/creative-suite-video-editor.exe`.
   Put distinct source clips across a cut on a lower video track; include a
   transition, text and a Fusion or linked publication on lower tracks.
2. Open Effects > Video and drag Adjustment Clip to a free upper video lane.
   Expect a violet five-second block without thumbnail/waveform. Select it;
   Preview shows the composed Timeline, and the Inspector enables effects,
   position, scale, rotation, opacity and their keyframe controls.
3. Add Grayscale/Brightness with Effects drag and Shift+Space Functions. Change
   strength to 0%, 50% and 100%; compare original, mixed and adjusted results.
   Keyframe every transform property, move/trim/extend/split, duplicate through
   Edit, copy/paste attributes, delete, Undo and Redo. No jump should occur at
   an animated split. Audio placement, same-track collision and transition
   endpoints must be refused without an error entry.
4. Add another adjustment and an upper ordinary clip; reorder video tracks.
   Verify bottom-to-top application and preservation of content above each
   adjustment. Seek gaps and the first/last adjusted frame. Repeat Full, Half
   and Quarter quality with GPU composition enabled; GPU resumes on ordinary
   frames without a warning. Repeat export with an accelerated encoder.
5. Save/reopen and recover an autosave; backup/restore in the Debug Hub and
   reopen the relocated snapshot. Effects/curves and lower media must persist,
   and no missing-media message may identify the adjustment.

Record build, OS, GPU/driver and codec details with each outcome. macOS/Linux
native execution, hardware encoder routing and prolonged decoded-media playback
are pending until separately recorded. Synthetic CPU measurements below do not
establish native playback or release acceptance.

### Windows Debug measurements, 2026-10-13

The canonical Video Editor and Hub Debug targets built successfully. The scoped
gate finished with all 27 relevant tests passing and no skips: 26 existing
Timeline, project, playback, UI, export, shared media, Motion consumer and Hub
backup tests passed in the broad run; the final Adjustment test passed after
its drop fixture was moved from the clip boundary to its center. MainWindow
coverage also verifies adjustment insertion/effects dirty the real document,
save clears the flag and undo returns to that saved state. Native OpenGL
timeline regression passed on Windows; adjustment routing itself uses
deterministic adapters and does not claim hardware encoder acceptance.

Verified runnable outputs (local time, UTC-03:00):

- `build/apps/video-editor/Debug/creative-suite-video-editor.exe`, modified
  2026-10-13 14:45:16, 9,959,424 bytes.
- `build/apps/hub/Debug/creative-suite-hub.exe`, modified
  2026-10-13 14:08:41, 2,305,024 bytes; the final build confirmed it was current.

No application version metadata, installers or remote submissions were changed.

Host: AMD Ryzen 5 3600 (6 cores / 12 logical processors), Qt 6.7.2, MSVC
Debug. Run the adjustment test with `--benchmark small`, `medium`, or `heavy`.
Each separate process renders 12 sequential frames and 12 nonsequential seeks
through PlaybackWorker, using shared synthetic still pixels, neutral transforms
and half-strength Grayscale adjustments. Full/Half/Quarter use the normal
1920x1080 project canvas. Times include worker composition and bounded cache
handling; they exclude file decoding, timed playback, audio and presentation.

| Workload | Clips / active sources / adjustments | Output | Sequential ms/frame | Seek ms/frame | Peak working set MiB | Sampled peak private MiB |
| --- | --- | --- | ---: | ---: | ---: | ---: |
| Small | 10 / 2 / 1 | 480x270 | 31.44 | 33.10 | 27.32 | 28.00 |
| Medium | 100 / 4 / 2 | 960x540 | 267.66 | 262.29 | 35.44 | 34.18 |
| Heavy | 1000 / 8 / 3 | 1920x1080 | 1560.33 | 1536.50 | 70.59 | 71.44 |

Windows process peak working set and private bytes sampled every 100 ms include
Qt, source storage and frame caches. These Debug CPU results show that medium
and heavy stacks need lower Preview quality or further measured optimization
for interactive playback. They do not establish Release performance or a
long-session memory ceiling. Native graphical interaction, real decoded-media
playback, hardware encoding and macOS/Linux execution remain pending.


## 2026-10-12 audit gaps

The [Video Editor audit](AUDIT_2026-10-12.md) records ten reproduced functional
defects in recovery, audio, linked assets, media metadata, and export. The
initial selected 60-test gate, strict native hardware checks, and five MainWindow
integration repeats passed, but did not exercise those failing scenarios.
The report identifies the missing regression cases and repair priorities.
F01 now has automated coverage in `tests/project/autosave_manager_test.cpp`
for newer corrupt writes, missing main files, valid newer saves, identical
documents, and recovery-discovery diagnostics.
Its fresh scoped build/deployment gate remained incomplete because the local
Qt deployment helper could not query `qtpaths`; existing executable results
must not be treated as clean-build acceptance. A subsequent native scoped
build succeeded outside the restricted process environment; the deployment
failure did not require a repository build-configuration change. All ten findings
now have fixes and permanent regression coverage.
F02 is covered by `verifyRecoveryDurability` in the MainWindow integration
test: snapshots survive restoration, session destruction, and failed saves;
successful Save/Save As and explicit Discard release the recovered set.
Save/Discard while selecting another Restore preserves the selected snapshot
until that restoration completes.
F03 is covered by `testAudioBlockSizeAndResamplerDrain` in
`tests/playback/audio_playback_test.cpp`: complete PCM equality across output
limits, contiguous indices, mono/stereo resampling, EOF drain, cancellation
with buffered PCM, and reset.
F04 is covered by `testSeekPcmContent` in the same target: actual PCM from WAV
and AAC at 48 kHz/44.1 kHz matches sequential decoding after forward/backward
seeks, including codec priming near zero and continuation with buffered PCM.
F05 is covered by `validateSharedImageExport` and `validatePublishedImage` in
the render-export test: publication precedence/fallback, shared Fusion inputs,
offline originals, and a real Image Editor masked PNG producer. Also run the
Image Editor core/mask gate when validating this producer/consumer boundary.
F06 is covered by `validateMotionPublicationExport`: publication selection,
original source-in/audio retention, differing publication/project/export rates,
missing-publication fallback, and audio-disabled export with an offline original.
Run `creative-suite-motion-editor-export` to verify the producer's export
contract with this consumer gate.
F07 is covered by the Timeline Motion-link split/trim checks,
`validateMotionSplitContinuity` (history and Preview/Fusion/export), project
v25 round-trip/v24 migration, and `hub-backup-format-test` preserving the
publication position while relocating the document references.
F08 is covered by tagged lossless YUV fixtures in the video-playback test:
independent RGB equations verify BT.601/default, BT.709, and BT.2020 NCL at
full/limited range after sequential and random decoding. The strict GPU video
pipeline gate repeats tagged H.264/HEVC fixtures, requiring native import and
CPU/download/GPU parity. The playback test links Qt Gui because the existing
performance observer references the composition boundary's Qt image types.
Run Motion Studio preview/export consumer tests for shared-decoder changes.
F09 is covered by MP4 display matrices in video-playback: all quarter-turns and
horizontal reflection combinations verify oriented probe geometry, every RGBA
pixel, thumbnail decoding, seeking, and reset. An affine 45-degree case verifies
bounds, transparent uncovered pixels, and patch positions; singular/perspective
matrices must fail at both probe and decode boundaries with logged errors.
`validateOrientedVideoExport` verifies portrait export
and corner positions. The strict H.264/HEVC gate checks D3D11 decode with explicit
oriented RGBA delivery and counted downloads; ordinary native parity stays active.
F10 is covered by `validateOfflineAudioDisabledExport`: offline audio-only clips
do not block silent video export, output contains no audio, the full Timeline
duration and black tail remain, and enabling audio fails with a logged source
path while preserving the previous destination. This case failed before the fix.

Fresh verification also found a missing Qt Gui dependency in the standalone
preview-performance-metrics test target. Build
`creative-suite-main-editor-preview-performance-metrics-tests` and run
`creative-suite-main-editor-preview-performance-metrics` to protect compilation
and the existing concurrent timing/counter contract. The initial fresh build
failed at the composition boundary's `QImage` include before this dependency fix.

Final repair verification (2026-10-13): the canonical Windows Release build
and Qt deployment completed. The scoped CTest gate passed 66/66 entries in
86.67 seconds, with no failures or skips, covering the editor, affected shared
modules, Image Editor core/masks, Motion Studio preview/export, and Hub backup
format/manager consumers. The explicit hardware-required media check and native
H.264/HEVC Video Editor pipeline checks passed after this build. The directly
launched output is `build/apps/video-editor/Release/creative-suite-video-editor.exe`,
modified 2026-10-13 12:13:47 UTC (2,783,232 bytes). See the audit for per-finding
commits and retained logs. Physical display/audio, representative real projects,
native macOS/Linux, and packaged-runtime acceptance remain pending.

## Local gate

From the repository root, run:

```powershell
cmake --build build --config Release --parallel 4
ctest --test-dir build -C Release --output-on-failure
git diff --check
```

The CTest suite is the required automated gate. A failed test blocks the
change until the cause is understood and fixed or the expected behavior is
updated intentionally.

The audio playback, system memory, and performance usage executable tests use
the always-active `CS_TEST_CHECK` helper in `cmake/test_support/test_check.h`.
Release's `NDEBUG` does not remove their checks or skip checked operations.
The repository's `creative-suite-test-checks` probe is compiled with `NDEBUG`
in every configuration and verifies evaluation and deliberate failure detection
with a source location and condition in the diagnostic.

The GitHub Actions workflow runs the same build and CTest gate on Windows,
macOS, and Linux. Local results only validate the operating system on which
they were run; cross-platform support is validated when all matrix jobs pass.

## MSVC Debug diagnostics and local coverage measurement

The following measurement was collected on Windows 11 on 2026-10-01 in the
separate, Git-ignored `build/coverage-msvc/` build after adding focused tests
for the previously uncovered exception and OpenGL preview behavior. It records
one local run; it is not a CI result or a coverage threshold.

MSVC test executables install test-only handlers for `_RTC` runtime checks and
CRT reports. Debug runtime checks remain enabled. A reported error is written
to standard error with its module and source location when available, then the
test process exits with a failure code. The
`creative-suite-msvc-runtime-diagnostics` CTest probe exercises both an RTC
error and a CRT assertion, checks their module and source details, and verifies
that each child process fails without opening a modal runtime dialog. The
shared test runner limits each process to 120 seconds, saves stdout and stderr
under `build/coverage-msvc/ctest-logs/`, and enables `QT_DEBUG_PLUGINS=1` in
Debug builds.

The Debug deployment also uses the configuration-matched Qt offscreen plugin.
The Image Editor format test was supplied with Qt Image Formats 6.7.2/MSVC2019
WebP and TIFF plugins in the ignored local test deployment; regular application
packaging remains pending. The test encoded and decoded PNG, JPEG, BMP, WebP,
and TIFF during this run.

The CodeCoverage.Console collector included project sources under `apps/` and
`libs/`, excluding test sources, generated files, Qt, FFmpeg, and vcpkg
dependencies. The detailed `.coverage` report, Cobertura conversion, collector
log, and CTest JUnit result are kept in `build/coverage-msvc/`.

| Configuration | CTest result | Notes |
| --- | --- | --- |
| Debug with coverage | 61 passed, 0 failed, 0 skipped | Includes the runtime diagnostics probe, Image Editor five-format test, and OpenGL preview integration test; OpenGL context creation and rendering passed. |
| Release regression | 60 passed, 0 failed, 0 skipped | Includes the OpenGL preview integration test; the Debug-only diagnostics probe is not registered in Release. |
| Repeated Debug checks | 10 runs each passed for `creative-suite-main-editor-main-window`, `creative-suite-main-editor-playback-controller`, and `creative-suite-motion-editor-ui` | These were the UI/playback cases investigated for intermittent failures. |
| Repeated Release check | 10 runs passed for `creative-suite-main-editor-playback-controller` | Rechecked the playback activation fixture in Release. |

The Cobertura report records **57,414 of 162,089 lines (35.42%)** and **6,952
of 17,441 methods with hits (39.86%)** across 190 source files. Every included
source file had at least one covered line; many individual lines and methods
remain uncovered. The local report is at
`build/coverage-msvc/coverage.cobertura.xml` (ignored by Git). The reported
executable lines in `video_encoder.h` and `motion_video_export.h` all have hits.
The OpenGL surface has hits on 188 of 245 reported executable lines; the
remaining zero-hit lines in `opengl_preview_surface.cpp` are 54,
77, 79, 81, 84, 98–99, 102–103, 107–108, 112–117, 122–123, 162–163, 169–170,
177, 179, 184, 186, 189, 191, 200, 202, 239, 253, 261, 266–270, 330–331, 348,
387–391, 418–422, and 427–431 in this report. These include additional setup,
error-handling, and cleanup paths; the full report identifies each line and
hit count.

These source metrics help find unexercised code; they do not establish that all
user-visible behaviors work. Keep the feature-to-test indexes and manual
validation requirements below current. The OpenGL integration test ran with a
valid context on the reference PC; repeat visual checks on other supported
hardware and drivers. No percentage target is set from this measurement.

## Automated coverage

| Area | Test coverage |
| --- | --- |
| Windows updates | `libs/updater/tests/release_catalog_test.cpp` (`updater-catalog-test`), `update_service_test.cpp` (`updater-service-test`), and `update_runtime_test.cpp` (`updater-runtime-test`) cover catalog validation, versions, invalid hashes, network failures, download resume/cancellation, pending schema-1 recovery, independent editor waits, self-update shutdown, and per-app launch failures. | Run the Windows update checklist in [WINDOWS_UPDATES.md](../../WINDOWS_UPDATES.md): update only Video Editor, reuse the selected directory, preserve user data, and verify rollback. **Pending packaged-installer validation.** |
| Structured logging | File creation, required fields, escaping, rotation, retention limit |
| Media probing and decoding | `tests/media/video_decoder_test.cpp` (`creative-suite-main-editor-video-decoder-errors`) covers missing files, invalid inputs, reference metadata, frame dimensions, generated WAV metadata and audio-only import, content-based image recognition with absent/wrong extensions, runtime-readable image formats, WebP/TIFF FFmpeg fallback when their decoder is available and Qt lacks a plugin, single-frame GIF, multi-frame rejection without an error log, RGBA transparency, and 150-frame defaults. `tests/application/main_window_integration_test.cpp` (`creative-suite-main-editor-main-window`) checks the generated Open Media patterns against runtime Qt formats and available WebP/TIFF decoders. |
| Playback session | Sequential frames, forward catch-up and random seeks without intermediate RGBA materialization, cancellation, reset, bounded frame-cache reuse, cache-hit preservation of an aligned decoder position and seek-free sequential continuation, rejected-seek sequential fallback, optimized random seeking, EOF, segment limits |
| Playback worker | Media activation, generation handling, seek coalescing, absolute-deadline pacing with fractional frame rates, 24/30/60 fps source sampling on a fixed 30 fps Timeline with trimmed source in-points, source-rate changes without changing the composed clock, latest-frame mailbox behavior, controlled intermediate-frame skipping, sequential decode through an eight-source-frame gap and direct seeking for larger composed-playback gaps, one-second-ahead background decoder preroll for the next video Cross Dissolve, stale-preroll cancellation after composition replacement, cached first-frame reuse and sequential continuation, normal decode fallback when preroll is late, playback completion, separated layer decode/composition, composition decoder-session reuse across media activation and playback of consecutive activated clips, final composition-cache reuse and invalidation, Full/Half/Quarter composition dimensions and same-frame cache invalidation on quality changes, text-raster and static-text alpha-geometry cache reuse, animated text-geometry fallback, static-image frame reuse without FFmpeg/audio sessions, composition playback without a selected Media Browser source, global monitoring-volume updates, errors, and no-op seeks without a selected source |
| Timeline audio mixer | Deterministic shared sample-span planning and PCM accumulation for overlapping embedded and independent audio on multiple tracks, including visually covered clips; externalized video audio is mixed once from its Audio companion and does not fall back to the embedded stream when that companion is muted; Timeline/source rates, microsecond audio source offsets and exact segment ends, nonzero trims, clip/track gains and mutes, silence in gaps, equal-power Audio Crossfade ramps per sample combined with envelope and mute state, and the embedded-video-audio hard cut at a visual Cross Dissolve; runs without an audio device |
| Playback controller | Monotonic Timeline clock using the persisted rational project rate (30/1 FPS for new projects); mixed source-rate mapping and trimmed source in-point seek; continuous playhead during delayed media activation; current-position seek before playback resumes; stale-frame rejection; pending activation cancellation on Pause, Stop, and seek; preview-quality forwarding and paused-frame recomposition without changing playhead or dirty state; and clean project dirty state |
| Playback transition plan | Moving outgoing and incoming Cross Dissolve frames before the original cut; incoming local frame D at the cut and continued playback afterward; linear blend at the first, middle, and final overlap frames; Fade to Black on both sides of the unchanged cut; one-frame durations; inactive and invalid transitions; unaffected layers on other tracks |
| Frame-step navigation | Worker steps within a clip; forward/backward activation at contiguous junctions, one-frame clips, gaps and Timeline limits, media overlaps and cross-track priority, transitions, and missing or invalid active clip locations |
| Timeline model | 24/30/60 FPS sources on a 30 FPS Timeline; Timeline/source duration separation; audio source timing without a source FPS; generated video-audio companions with clamped duration, nonzero source in-points, compatible-track reuse and new-lane placement under overlap, unlink state, mixed-rate and audio split/trim, source bounds, typed tracks and ordering, gaps, ordinary audio same-track overlap rejection, adjacent independent Audio Crossfades with duration edits/ripple/removal, rejection of linked or incompatible endpoints and unrelated overlaps, cross-track overlap, movement, rolling and individual edge trims, one-sided media overlap and top-clip priority, still-image/text extension, delete, metadata, canonical multi-track snapshots, history, Undo, and Redo |
| Project timebase migration | Version 11 rational-rate serialization and validation; versions 1–10 load; online legacy rate inference and 30/1 fallback; transition continuity after converted durations; deferred offline migration on project open and in-session Media Pool restore; one-time conversion and Undo/Redo history; no dirty-state change from opening alone; save/reopen stability |
| Cross Dissolve project migration | Version 11 legacy Cross Dissolves become moving overlaps; the incoming clip and later clips on the affected track shift left by D; Fade to Black remains unchanged; chained transitions remain valid; version 12 save/reopen preserves migrated positions and transitions |
| Timeline edge-trim command | Rolling and individual trim outcomes for video, image, and text, edited-clip identity after reordering, local playback frame and preserved global playhead, no-change and invalid requests, and Undo/Redo snapshot compatibility |
| Timeline edge-trim gesture | Pending transition selection versus valid shared-cut drag, rolling and individual previews, final release boundary, retained preview after an invalid pointer boundary, no-op and invalid requests, legacy trim range, signal order and single commit, and cancellation on track replacement or clearing |
| Workspace footer selectors | `tests/application/main_window_integration_test.cpp` and `tests/timeline/timeline_end_buttons_test.cpp`; Edit, icon-free Fusion, and Render order, compact 22 px button height, exclusive state, tooltips, and accessible names; 26 px status-bar height; removal from the top toolbar; exact footer centering at 1100 px and 1400 px window widths; left playback status and right memory indicator; visibility in Edit, Fusion, and Render |
| Workspace navigation shortcuts | `tests/application/main_window_integration_test.cpp`, `tests/settings/settings_dialog_test.cpp`, and `tests/settings/shortcut_manager_test.cpp`; Alt+1/2/3 defaults and Application scope; actual switching among Edit, Fusion, and Render; Render Timeline lock; conflict rejection; customized binding and tooltip update; reset to default; Settings editor visibility, persistence and clearing through the shared Shortcut Manager |
| Workspace page transition | `tests/ui/workspace_page_transition_test.cpp` (`creative-suite-main-editor-workspace-page-transition`) covers the content surface below the fixed menu bar moving as one block in both directions, destination activation between phases, fixed window/menu geometry, cleanup and cancellation, plus legacy whole-window movement, off-screen activation, original geometry and maximized-state restoration; `tests/ui/workspace_page_switch_test.cpp` (`creative-suite-main-editor-workspace-page-switch`) covers both styles through the shared workspace controller, selector-row inclusion, fixed menu/window in content mode, navigation, and latest-request queueing |
| Workspace page switching | Edit startup state with Render Settings hidden; movable Preview dock and `View > Preview` restoration action; Fusion Viewer title, Node Editor, and Inspector; Render settings, shared Preview, and queue columns; responsive horizontal/vertical layout switching at 1100 px; constrained Settings fields with accessible Browse action and no horizontal scrolling; fixed Add to Queue footer outside the Settings scroll area; wheel scrolling over closed selectors and numeric controls without changing their values; runtime FFmpeg output discovery; project-derived defaults; prepared-job snapshots; WorkspaceHost-driven Fusion activation and deactivation; controller-coordinated Edit → Fusion → Render transitions; exclusive selectors and Timeline/Node Editor titles; replacement of the Timeline with the Node Editor in the lower dock; shared Timeline identity; Preview transfer into the central Render area and restoration to the Preview dock, preserving its visibility and floating/tabified arrangement; temporary resizable 480 px full-height Render Settings dock on the left; Preview and Queue remain horizontal central columns; read-only Timeline remains in the bottom dock under those columns, starting to the right of Settings; responsive compact Preview/Queue layout when narrow; restoration of the pre-Render dock positions, sizes, visibility, and lower corners when leaving, including when Timeline was previously hidden; hidden Timeline controls and blocked Timeline input in Render; project dirty-state preservation when preparing jobs; background Render queue continuing from captured snapshots after switching to Edit and Fusion; Cancel remaining available only on the Render page; active-queue cancellation on accepted application close with no final destination published; preservation of mixed prior dock visibility across repeated Render selection and exit, including a previously hidden Preview or Timeline; prepare-for-close restoration; and MainWindow close/reopen dock-layout persistence including the Preview dock. Manual Release check: in a wide window, verify Settings fills the left side to the footer, starts near 480 px, and can be resized; confirm Preview and Queue stay side by side in the center and Timeline remains below them starting to the right of Settings. Repeat in a narrow window and confirm Preview and Queue become a compact vertical layout without horizontal scrolling. Resize Settings, switch to Edit and Fusion, then return and verify their original dock geometry is restored; repeat with Timeline hidden before entering Render. Confirm Render timeline input stays read-only and the application footer remains visible. Edit and Fusion must not show an empty central column between Media Pool and Preview. **Automated coverage present; Release manual check documented and pending.**
| Media Pool and Inspector full-height layouts | `tests/ui/media_pool_dock_layout_test.cpp` (`creative-suite-main-editor-media-pool-dock-layout`) covers reusable title-bar actions, checked state, independent Media Pool and Inspector width settings, resizing and latest-width persistence through toggles and reopening, all four expansion combinations and toggle orders, native dock animations enabled during Inspector-only expansion, collapsing Media Pool from the combined layout and reopening Inspector-only, migration of saved v9 Inspector-only dock trees, default-layout restoration, Timeline spanning Media Pool and Preview with no empty area below Media, Media Pool geometry immediately after Inspector expansion and again after Qt layout stabilization, full-height side columns at tall and short window sizes, Preview geometry across toggles, Timeline placement and visibility, and native title-bar float/re-dock and close controls. Manual Release check: in tall and short windows, drag each dock divider in normal and expanded layouts; verify adjusted widths survive toggles and reopening; exercise Media Pool-only, Inspector-only, both, and neither in both toggle orders; confirm Inspector-only leaves Bins and Media in their normal geometry after the layout settles, Inspector-only places Timeline below both Media and Preview with no empty lower-left column; Preview size is preserved within divider rounding and its horizontal position can shift by at most six logical pixels when the redundant outer separator is removed; Preview may resize naturally when dragging the Inspector divider; verify Timeline placement, dock dragging, floating, re-docking, and closing; switch to Effects and back. **Automated coverage present; manual check documented and pending.** |
| Named panel layouts | `tests/ui/workspace_layout_gallery_test.cpp` (`creative-suite-main-editor-workspace-layout-gallery`) covers both gallery entries, three built-in choices, save/apply/update/rename/delete, duplicate and invalid names, corrupt-state refusal, floating/tabbed/hidden docks, expansion settings, Edit/Fusion availability, Render exclusion, and reopening the last arrangement. Manual Windows Release check: open the gallery from the toolbar and View menu; confirm thumbnails reflect the visible panel arrangement, including Preview at an outer edge; save, update, rename, and delete a layout; verify confirmation prompts, panel positions after applying, and the unchanged project dirty marker. Repeat after reopening and after moving the application to another monitor. **Automated coverage present; native visual and monitor check documented and pending.** |
| Fusion preview lifecycle | `tests/ui/fusion_workspace_test.cpp` (`creative-suite-main-editor-fusion-workspace`); `tests/ui/workspace_page_switch_test.cpp` (`creative-suite-main-editor-workspace-page-switch`); `tests/application/main_window_integration_test.cpp` (`creative-suite-main-editor-main-window`); `tests/playback/playback_controller_test.cpp` (`creative-suite-main-editor-playback-controller`) | WorkspaceHost forwards Fusion entry and exit; Fusion requests a pause, current-node target, and selected-clip activation at local frame zero on entry; switching preview nodes does not alter Inspector selection or graph history; losing a clip clears the target; removing the selected preview node falls back to Output; leaving Fusion clears the target and returns to normal Timeline composition; save/reopen and graph Undo/Redo continue through the existing project/history services. Manual Release check: Edit → Fusion → Edit, inspect several node previews during playback, then confirm the normal multi-track Viewer returns. **Automated coverage present; manual check documented and pending.** |
| Edit Preview side docking and aspect layout | `tests/ui/media_pool_dock_layout_test.cpp` (`creative-suite-main-editor-media-pool-dock-layout`) covers outermost left/right columns versus internal splits in the same Qt dock areas, lower-corner ownership and persistence only for external columns, side geometry relative to the application edge and Timeline, 9:16 and 16:9 canvas proportions, horizontal centering, resize response at 1920x1080 and 1280x900, placeholder geometry, Edit-only relaxed Preview minimum size, other-dock visibility, and Fusion constraints. `tests/ui/workspace_page_switch_test.cpp` (`creative-suite-main-editor-workspace-page-switch`) covers transfer of the shared Preview into Render and restoration. Manual Windows Release check: drag Preview to each outer side edge and between existing docks on both sides. Only outer-edge drops should extend to the footer; Timeline and other docks stay visible. Resize with 9:16 and 16:9 projects, restart and verify the outer-edge layout persists. Confirm Fusion and Render remain visually unchanged. **Automated layout coverage present; native drag geometry and restart behavior documented for manual validation, pending.** |
| Preview side-dock panel widths | `tests/ui/media_pool_dock_layout_test.cpp` (`creative-suite-main-editor-media-pool-dock-layout`) covers the active Media Pool and Effects groups at both outer edges, the 25% initial width, free divider resizing above and below that width, persistence through window resize and reopening, internal split behavior, and restoration of normal widths when leaving the outer-edge layout. Manual Windows Release check: drag Preview to each outer edge with Media Pool and Effects active; resize the window and panel dividers; move Preview inside, float it, and close it; verify the pre-side widths return and custom side widths reapply after restart. **Automated coverage present; native dragging, panel minimum-width behavior, and restart validation are pending.** |
| Fusion node workspace | `tests/ui/fusion_workspace_test.cpp` (`creative-suite-main-editor-fusion-workspace`); `tests/timeline/timeline_command_service_test.cpp`; `tests/timeline/node_graph_test.cpp` | Numeric Inspector fields hide increment/decrement buttons while remaining editable and show three decimal places; Up/Down use the configured step, Shift+Up/Down use 0.001, Alt+Up/Down use 0.100, Ctrl+Up/Down use 1.000, modifier combinations use the configured step, and values stay within bounds; Transform/effect controls preserve keyframe buttons; adding, moving, and removing nodes; connected wires and hit targets follow either endpoint during node movement; provisional cables follow the pointer during connection and rewire drags; straight and curved cable geometry; grid-routed orthogonal cables avoid node bounds; context menu options and globally persisted preferences; node movement and catalog/effect insertion snapping to grid spacing while hidden grid remains functional; connecting by dragging an output port to an input; rewiring and disconnecting by dragging the cable or input port to empty canvas; dragging existing video effects from Effects and Functions onto blank canvas or a cable; cable splitting, effect Inspector state/parameters, Text node creation and rejection of Edit-only generators/transitions/audio effects, effect evaluation and bypass, alpha preservation and chained/repeated effects; Transform and Brightness diamonds, clip-local Inspector values, seeded/updated/removed keys, playback pause, graph Undo/Redo; disconnected-input transparency; compatible connections; visible cycle rejection; selected-clip mutation; dirty state; and playback invalidation. Grid coverage verifies Lines/Dots rendering, visibility, live spacing and intensity changes, setting restoration and invalid-value normalization, and no graph edit from the controls. Manual Release check: adjust the grid in Fusion and confirm the pattern stays behind nodes and cables while nodes remain selectable and draggable. Move both endpoints of a connected wire and confirm its visible stroke and clickable area stay attached throughout; drag a new connection and a rewire and confirm each dashed preview follows the cursor. Cancel a new connection on empty canvas and confirm it disappears without changing the graph, then complete a rewire and confirm the solid cable remains aligned. Right-click the empty canvas and switch between Straight and Curved; toggle Snap to grid and verify both preferences persist after restart. With snap enabled, move existing nodes and create or drop catalog nodes with the grid visible and hidden; confirm nodes align by their top-left corner and each completed move remains one Undo/Redo edit. Connect and rewire across an intervening node in both styles and confirm paths stay grid-aligned, avoid node bodies, and previews update during the drag. **Automated coverage present; manual check documented and pending.** |
| Render queue model | Default-off per-job GPU settings and independent snapshots/tooltips; runtime container/encoder compatibility filtering; stable job IDs and status/progress/error roles; project-document snapshot isolation; append, remove, and reorder behavior; retry reset; structure locking during execution; invalid operation rejection; and a new session starting with an empty queue |
| Offline Render export | CPU default and per-job experimental GPU composition at configured output dimensions, independent of Playback Preview Quality; persisted Timeline-to-source mapping followed by Timeline-to-output FPS conversion, including a 24 fps Timeline at 60 fps output with a trimmed 30 fps video source; moving outgoing and incoming Cross Dissolve frames with the incoming clip continuing from local frame D; embedded video audio hard-cut at a visual transition; independent audio crossfade matching the Preview mixer with gain, mute, and envelope; black gaps and black frames through an independent audio tail; text clips and transform keyframes; output file reopen and stream validation; embedded and independent audio mixing with clip/track gain and mute; linked video audio companion export at the same RMS as embedded-only playback to catch double mixing; mixed-source audio-disabled output; monotonic progress; cancellation and failure preserving an existing destination and cleaning temporary files; ordered queue continuation after failure; cancellation leaving later jobs unstarted; and no change to the project snapshot. The current Windows development Release encoder, muxer, and image-reader inventory is documented in [MEDIA_CAPABILITIES_WINDOWS_RELEASE.md](MEDIA_CAPABILITIES_WINDOWS_RELEASE.md); package export compatibility and licensing checks remain release gates. |
| Edit workspace controller | Shared-session clip selection and playhead state; typed playback, media-drop, and seek requests; track creation, renaming, reordering, and removal; media and text insertion, automatic Audio N track creation/reuse and Undo/Redo; clip movement, nudge, split, trim, delete, and clear; Audio Crossfade add/update/remove commands with ripple and Undo/Redo; Inspector transition type and duration commands; command-result, committed-edit, and history signals; rejected and no-op edits; occupied positions; offline or unregistered media; and unchanged project state for rejected commands |
| Functions window shortcut | Offscreen Shift+Space registration, WindowShortcut context, non-modal floating workspace catalog, search/list/Add/Cancel controls, per-item activation/drag rules and shared Effects MIME, disabled Add without a compatible selection, applying through Add and Enter, remaining open during drag deactivation, staying open after a canceled/rejected drag, closing after an accepted node drop, opening and toggling while focused, inside/outside click behavior, close and destruction through Escape/title bar/deactivation, fresh recreation without duplicates, and regular Space playback shortcut preservation |
| Timeline interaction | Selection without playhead jumps, row-local clip hit testing, gap deselection for Timeline and Media Browser items, no-op drags from empty rows, optional move-to-start selection preference, seek-on-release, configurable clip movement, checked-by-default Magnetic Snap with eight-pixel tolerance, clip-edge and Timeline-boundary snapping, aligned snap guides, enable/disable behavior, semitransparent internal-move ghosts with dimmed source clips, red occupied-destination ghosts, media-drop ghosts using optional duration metadata, audio/video drop target compatibility and same-Audio-track overlap rejection, linked Audio context-menu action and stable clip-ID request, one-frame fallback metadata, cancellation cleanup, no pre-release model signal, Blade and Volume tools, volume-point insertion and drag values, mutually exclusive tools, non-audio clip exclusion, edge-hover resize cursor and reset behavior, live left/right edge extension previews and trim-on-release, distinct rolling-center and one-sided shared-cut handles while preserving junction selection on click, smooth upper-ruler playhead scrubbing, global-to-local seek conversion, stable one-hour horizontal scale, long-content expansion, frozen track-header overlay during horizontal scrolling, vertical header alignment during vertical scrolling, timecode ruler, adaptive 1/2/5 frame guides with approximately eight-pixel spacing, discrete timeline zoom through 51,200%, frame-level guides confined to the upper ruler, Ctrl + wheel behavior, Shift + wheel row-height adjustment in Together mode and pointer-targeted independent mode, equal-delta behavior, per-group 30-180-pixel limits and clamping, vertical scrolling, coordinate anchoring, and viewport-width updates |
| System memory indicator | Deterministic byte-to-MB conversion, rounding, process-memory formatting, zero/invalid handling, and `RAM: N/A` fallback |
| System memory details | Offscreen non-modal dialog, System Memory and Video Editor sections, click-to-open behavior, Working Set, Private Usage, GB/MB formatting, and per-metric `N/A` handling |
| Transform Inspector | `tests/application/main_window_integration_test.cpp` and `tests/ui/fusion_workspace_test.cpp`: decimal numeric fields hide increment/decrement buttons, remain editable, and show three decimal places; Up/Down use the configured step, Shift+Up/Down use 0.001, Alt+Up/Down use 0.100, Ctrl+Up/Down use 1.000, modifier combinations use the configured step, and values honor their bounds; arrow adjustments synchronize the slider and refresh preview immediately; double-clicking a property name resets its associated value to its model default while double-clicking the numeric field does not; Edit reset updates preview and slider as one Undo/Redo edit; Fusion reset changes only the requested property, preserves other unapplied controls, and updates only the current keyframe; Edit and Fusion keyframe buttons render the shared outlined/filled vector diamond instead of text and retain their checkable state |
| Inspector audio controls | Manual checklist: select a video-audio companion, confirm Clip and Track volume/mute controls are enabled, edit gain or mute, and verify only that source changes and the values survive save/reopen. Automated command and mixer coverage is indexed under Timeline model, Timeline commands, and Timeline audio mixer. |
| Settings dialog | Modal shell, General, Autosave, Timeline, and Shortcuts tabs; workspace animation enabled by default, Workspace content default and Entire application window alternative, invalid-style fallback, immediate style and duration persistence, duration bounds/step, disabled transition controls, and restoration after reopening; empty and populated autosave snapshot table, refresh/restore/delete/open-folder requests, Close action, independent component construction, editable shortcut preferences, key-sequence capture and immediate application, explicit Clear, visible overlapping-scope conflict feedback with the prior value retained, populated-scope headings and availability descriptions, omission of empty scope headings, configured values while inactive, and immediate individual Reset |
| Preview performance metrics | Deterministic counter/timing aggregation, bounded p95/p99 timing histograms, decoded/stale-frame counters, playback delivery-rate derivation, failure counters, cache state, workload context, process-resource sampling, reset behavior, disabled behavior, Settings persistence and signal propagation, compositor setup/raster/fast-copy timings, pixel-identical per-pixel RGBA copy for opaque transformed layers in axis-aligned and alpha-coverage paths, opaque-destination blend fast path against the scalar reference, bounded delivery trace IDs through worker/mailbox/controller/Preview, coalesced/dropped/incomplete classification, and offscreen CPU paint instrumentation |
| Shortcut manager | QAction registration and application, QSettings persistence using existing IDs and the `shortcuts` group, configured sequence retained separately from active QAction bindings, empty assignments, exact duplicate blocking only for overlapping scopes, Application/Shared/Edit/Fusion/Render activation, workspace-switch restoration, invalid stored-overlap repair, individual reset, Reset All, and existing Copy/Delete text-editor routing |
| Shared visual effects | Default-enabled instances, enabled and disabled ordered/repeated stacks, disabled filters leaving pixels unchanged, neutral and bounded parameters, grayscale, alpha and stride preservation, invalid identifiers and values, malformed frames |
| Project persistence | Version 19 landscape/portrait canvas round-trip and invalid-canvas rejection; versions 1–18 open as 16:9 while v11–v18 retain their saved rational frame rate; version 18 visual effect enabled-state and parameter round-trip; version 17 effect stacks migrate with every instance enabled; versions 1–16 load without effect stacks and incompatible Audio stacks are rejected; missing/non-boolean version 18 enabled states are rejected; Version 16 Audio Crossfade round-trip and timing/type validation; versions 1–15 load without inferred Audio Crossfades; version 15 Audio clip volume-envelope round-trip, bounds/order validation, and rejection on visual clips; version 14 loads with a flat 100% envelope; version 14 linked video/Audio companion IDs, externalized and pending state, and typed Audio track/clip round-trip; version 13 projects request companion migration; versions 1–12 legacy tracks default to Video; incompatible track/clip and invalid-link combinations rejected; version 12 Cross Dissolve overlap round-trip; version 11 rational Timeline-rate and source-duration round-trip; invalid rational rates; persisted stable track/clip IDs; canonical multi-track video/image/text kind round-trip; Cross-Dissolve transition geometry, individual-edge media-overlap round-trip, and text-overlap rejection; version 24 Motion link profile/path round-trip and version 23 compatibility while retaining Image Editor links; version 23 separate Video/Audio row-height round-trip and validation, version 22 shared-height migration into both groups, timeline zoom persistence; version 1–13 migration with legacy flat clips converted to `timeline_tracks`; duplicate/zero ID rejection; invalid input; offline media; transactional open |
| Linked video-audio migration and editing | `tests/application/application_media_services_test.cpp` covers online v13 video migration, audio-less video, clean v14 save/reopen without duplicate companions, and deferred offline migration after media restoration; `tests/timeline/timeline_command_service_test.cpp` covers paired move, split, gain/mute, unlink, independent editing, paired deletion, and Undo/Redo |
| Inspector panel scrolling | `tests/application/main_window_integration_test.cpp` and `tests/ui/fusion_workspace_test.cpp`; Edit Inspector, Audio, and Effects tabs plus Fusion Inspector use vertical scroll areas with on-demand scrollbars, wheel scrolling, and access to content after forcing a short viewport; controls remain descendants of their original panels. Manual Release check: reduce and enlarge the Edit and Fusion Inspector docks, scroll to the final controls, and confirm the bar appears only when needed. **Automated coverage present; manual check documented and pending.** |
| MainWindow integration | Offscreen New Project choices, defaults, create/cancel behavior, vertical canvas and 60 fps propagation into Project and Render, Project Settings current-value loading, standard and existing nonstandard rate choices, apply/cancel, immediate Render defaults, dirty state and one-step Undo/Redo; landscape/30 fps defaults and clean state; multi-track project open, preservation of tracks, clips, and stable IDs, clean dirty state immediately after opening, selection initialized by ID, equality using only the canonical loaded document, save/reopen round-trip, stale pending activation rejection, EditWorkspace-built Inspector/Audio/Effects tabs and control placement, global Effects-tab persistence without project dirty state or selection-driven tab changes, registered Copy Attributes/Paste Attributes actions with Ctrl+C/Ctrl+Shift+V and customizable shortcuts, Paste Attributes dialog compatibility/default selection and missing-target state, normal Ctrl+C in text fields, FusionWorkspace-built panels shared with WorkspaceHost, one shared Preview/Timeline/EditorSession, initial Preview dock size and placement, Render page hidden outside Render, Preview dock and View action, Preview visibility after reopening, restoration of its complete dock state when leaving Render or closing from Render, repair of a collapsed version 8 Preview layout, unchanged selection/playback/history/dirty state across workspace changes, Application/Shared/Edit shortcut activation on initial open and after Edit/Fusion/Render switches, preservation of configured inactive bindings, workspace-specific menu and toolbar visibility for Application/Shared/Edit plus Fusion/Render fixtures, empty menu and separator pruning, unchanged QAction enablement after visibility refresh, workspace-only layout behavior, and controlled MainWindow construction and shutdown |
| Project validation | Out-of-range JSON integers, overflowing timeline ranges, and overflowing media-source ranges are rejected before reaching editing code |
| Autosave and recovery | `tests/project/autosave_manager_test.cpp` and `tests/application/main_window_integration_test.cpp`: retention, Unicode paths, recovery filtering against valid main files, older snapshots after newer corrupt writes, missing main files, identical-document suppression, actionable logs, restored-copy durability across failed saves/session destruction, Save/Save As cleanup, and Save/Discard during another Restore |
| Media Browser model | Canonical duplicates, bins, rename, offline and restore behavior |
| Media Browser UI | Media Pool grouping with independent Bins and Media docks, native workspace layout persistence, list/block modes, global mode and icon-scale persistence, bounded 50%-150% icon resizing, seven-character media and folder labels, full-name inline editing, cached thumbnail retention, technical-information role, and preserved selection/drag metadata |
| Media Browser bin organization | Contextual bin creation, media-to-bin drops, bin subtree reparenting, empty-bin preservation, invalid destination rejection, and project bin synchronization |
| Effects UI and Color graph | Color catalog filtering and shared drag MIME are covered by `effects_panel_test.cpp`; compatible-clip gating and graph behavior by `color_workspace_test.cpp` and `color_graph_test.cpp`; the Color panel's right-side upper placement, resizing handle, Effects-only toggle, menu suppression, restoration of the shared dock, and Timeline Undo/Redo by `main_window_integration_test.cpp`. Edit catalog behavior, Color graph editing, mixer weights, shared Preview and export remain covered by Color graph/workspace, Edit controller, playback, export and MainWindow tests |
| Clip attribute copy/paste | `tests/ui/edit_workspace_controller_test.cpp` covers complete in-memory attribute snapshots, effects including clearing with an empty source stack, transform/keyframes, clip audio gain/mute, text content/style, compatibility rejection, no dirty/history change on copy, and a single undoable paste; `tests/timeline/timeline_command_service_test.cpp` covers atomic group application, linked audio pairs, standalone audio destinations, local keyframe offsets, endpoint clipping for shorter clips, unchanged frame positions and held values for longer clips, rejection without partial mutation; `tests/application/main_window_integration_test.cpp` covers Ctrl+C/Ctrl+Shift+V registration, shortcut customization, text-field copy behavior, modal category defaults/disabled groups, no-target guidance, Apply, and Undo/Redo |
| Multi-clip Paste Attributes | `tests/timeline/timeline_widget_test.cpp` covers Ctrl+click toggling, selection order/primary behavior, normal-click collapse and gap clearing; `tests/timeline/timeline_command_service_test.cpp` covers atomic multi-destination paste, per-target compatibility skipping, linked video/audio routing, stale-target rejection without partial changes, and one-step Undo/Redo; `tests/application/main_window_integration_test.cpp` checks category compatible counts and mixed-selection defaults |
| Preview | CPU fallback, valid and invalid frames, resize, grayscale, clean shutdown |

## Behavior-to-test source map

The table above describes assertions; this index links each behavior group to
the test source that protects it. Video Editor test targets are registered by
[`apps/video-editor/tests/CMakeLists.txt`](../../../apps/video-editor/tests/CMakeLists.txt)
and its subdirectories; shared-library tests are registered in
[`libs/tests/CMakeLists.txt`](../../../libs/tests/CMakeLists.txt) and
[`libs/media/tests/CMakeLists.txt`](../../../libs/media/tests/CMakeLists.txt).

| Behavior group | Automated evidence | Manual evidence and open validation |
| --- | --- | --- |
| Hub snapshot references and restoration across versions 1–24 | `apps/hub/tests/test_backup_formats.cpp` (`hub-backup-format-test`), registered in `apps/hub/tests/CMakeLists.txt`; actual Video persistence producer and consumer | Automated coverage present for media, clip sources, Fusion inputs, Image/Motion links, and opening vault/relocated snapshots. Native UI and macOS/Linux checks remain pending in [Hub backups](../../hub/BACKUPS.md). |
| MSVC Debug test diagnostics | Root `CMakeLists.txt` (`creative-suite-msvc-runtime-diagnostics`); `cmake/test_support/msvc_runtime_diagnostics.cpp`, `msvc_runtime_diagnostics_probe.cpp`, and `verify_msvc_runtime_diagnostics.cmake` | The Windows-only Debug probe validates RTC and CRT failure details and nonzero exits without a modal dialog. The local 2026-10-01 run passed; Release does not register this Debug-specific probe. |
| Shared animation, composition bounds, media assets, encoding, and shortcuts | `libs/tests/animation_test.cpp`, `composition_test.cpp`, `shortcuts_test.cpp`; `libs/media/tests/media_assets_test.cpp`, `video_encoder_test.cpp` | Composition tests cover extreme finite off-screen positions without unsafe coordinate conversion. Encoder exception message and error-code access are asserted; the [roadmap](../ROADMAP.md) tracks cross-platform runtime, codec availability, and packaged dependency checks. |
| Logging and system metrics | `tests/logging/logger_test.cpp`; `tests/system/system_memory_usage_test.cpp`, `system_memory_details_dialog_test.cpp`, `performance_usage_test.cpp` | The manual checklist documents checking the app log folder and platform resource values; runtime and platform results remain pending. |
| Media import, probing, decode, and Media Pool | `tests/media/video_decoder_test.cpp` (`creative-suite-main-editor-video-decoder-errors`), `media_library_test.cpp`; `tests/application/application_media_services_test.cpp`; `tests/ui/media_browser_list_widget_test.cpp`, `media_browser_bin_tree_widget_test.cpp`; `tests/application/main_window_integration_test.cpp` (`creative-suite-main-editor-main-window`) | Automated coverage checks image content despite absent/wrong extensions, dynamic Open Media patterns, static GIF acceptance, multi-frame rejection without an error entry, and WebP/TIFF fallback when the matching FFmpeg decoder is available without a Qt reader. External-drop tests dispatch through the actual Media Browser list and bin-tree viewports, preserve ordered local paths with spaces and Unicode, reject folders and remote URLs, route imports to the selected or dropped-on bin, and keep internal drags unchanged. Windows Explorer file-drop acceptance for video, audio, image, and bin drops was confirmed on 2026-10-07. The maintainer confirmed static-image import, Preview, and save/reopen against the rebuilt Windows Release executable on 2026-10-07; the one-frame and multi-frame edge cases have automated coverage. See the [manual checklist](#manual-ui-validation). |
| Project data, validation, migration, autosave, and recovery | `tests/project/project_file_test.cpp`, `autosave_manager_test.cpp`; `tests/application/main_window_integration_test.cpp` | The owner reports repeatedly migrating the same long-lived `.csp` project as persisted-format versions advance. Save/reopen and invalid-project preservation worked; reopening through recovery after forgetting to save has restored the project every time it was needed. Representative project-size and detailed failure workflows remain pending. |
| Project canvas and frame rate | `tests/project/project_file_test.cpp`; `tests/timeline/timeline_command_service_test.cpp`; `tests/application/main_window_integration_test.cpp`; `tests/playback/playback_worker_test.cpp`; `tests/rendering/text_compositor_test.cpp` | Create each supported canvas/rate combination; change settings on an existing project; confirm converted clip/keyframe/envelope/transition/playhead times, linked audio alignment, rejection without partial changes, and one-step Undo/Redo. Cancel both dialogs without disturbing the active document; save/reopen v22 and confirm animated Fusion node curves, portrait framing, text placement, and Project-resolution/initial-FPS defaults in Preview and Render. Open v1–v21 projects and confirm 16:9 migration with v11–v18 rates preserved; v20/v21 graph tests confirm node-animation fields are ignored while static graph data remains readable. |
| Timeline model, commands, geometry, gestures, and widgets | `tests/timeline/timeline_model_test.cpp`, `timeline_command_service_test.cpp` (`creative-suite-main-editor-timeline-command-service`), `timeline_geometry_test.cpp`, `timeline_interaction_controller_test.cpp`, `timeline_trim_gesture_test.cpp`, `timeline_widget_test.cpp` (`creative-suite-main-editor-timeline-widget`), `timeline_end_buttons_test.cpp`; `tests/ui/edit_workspace_controller_test.cpp` (`creative-suite-main-editor-edit-workspace-controller`); `tests/settings/settings_dialog_test.cpp` (`creative-suite-main-editor-settings-dialog`); `tests/application/main_window_integration_test.cpp` | Automated coverage exercises fixed 50/50 default pane allocation, Video bottom and Audio top alignment at the divider, independent Video/Audio scrolling and wheel routing, separate Video/Audio row-height changes that preserve boundary anchors when possible, Together-mode shared deltas with unequal saved heights, independent pointer-targeted changes including an empty group, mode-switch synchronization, per-group clamping, model-order reflow at the 30-pixel minimum, compact header clipping between rows, and continued equal Video/Audio movement by the divider after reflow; it also covers divider movement from the left, center, and right, unchanged row heights and relative positions, resize cursor and grip rendering, 20/80 split bounds, scrolled-row selection and typed empty-group drops. Command coverage checks first-track creation, incompatible-drop rollback, linked audio companions, and one-step Undo/Redo; controller coverage checks same-group reordering and group boundaries; settings coverage checks the default, persistence, invalid-value fallback, and bounds for the shared divider ratio. External file-drop tests dispatch through the production scroll viewport and Timeline event filter, capture local URLs, target group or track and frame, and verify ordered import and placement. Context-menu tests cover Open in Fusion for video and image clips, preserve Image Editor and Unlink Audio actions, exclude Fusion from linked audio companions, and verify stable clip IDs. Automated Ripple Delete coverage checks video, audio, and text tracks, linked companions, collision stops, blocker preservation, transitions, Undo/Redo, shortcut customization, text-field cut routing, and the unchanged Delete gap behavior. Manual validation in Edit and read-only Render, including few tracks, many tracks, an empty group, compact rows, linked divider movement after resizing, grip visibility, independent scrolling, and persisted divider restoration, is documented below and remains pending.
| Playback, seeking, frame stepping, transitions, and audio | `tests/playback/video_playback_test.cpp`, `playback_worker_test.cpp`, `playback_controller_test.cpp`, `playback_deadline_scheduler_test.cpp`, `frame_step_navigation_test.cpp`, `timeline_audio_mix_test.cpp`, `audio_playback_test.cpp`, `audio_waveform_test.cpp` | Waveform extraction covers mono/stereo source metadata, distinct left/right peaks, combined Mono peaks, opposite-phase content, cancellation, invalid media, cache reuse, signature invalidation, and the 64 MiB limit. Mixer tests verify per-sample linear envelope gain alongside static clip/track gain and mute. Timeline widget coverage checks waveform and curve rendering, audio-only clips, and excludes visual clips. Driver/audio-device behavior and the approved reference workload remain in the broader manual matrix. |
| Rendering, transforms, text, and preview metrics | `tests/rendering/transform_compositor_test.cpp`, `text_compositor_test.cpp`, `preview_performance_metrics_test.cpp`; `tests/ui/preview_widget_test.cpp`, `opengl_preview_test.cpp` (`creative-suite-main-editor-opengl-preview`) | The native OpenGL integration test checks framebuffer output and CPU fallback on a valid context; it skips only if the platform cannot create a valid context. Real-driver visual and platform checks remain manual. |
| Experimental GPU timeline composition | `libs/tests/opengl_composition_test.cpp` (`creative-suite-composition-opengl`); `tests/rendering/gpu_timeline_composition_test.cpp` (`creative-suite-main-editor-gpu-timeline`); worker/controller/settings/metrics/main-window tests | Automated coverage present: native CPU/GPU parity with exact alpha/geometry and RGB tolerance 2, worker lifecycle, limits/cancel/failure/fallback/retry, settings persistence/live toggle/cache, transitions/keyframes/text/quality/playback and masked PNG producer/refresh. Stage 2 adds direct/RGBA parity, cross-thread lease returns, pool/retiring budget, Busy retries, direct cache/recovery, texture orientation/grayscale/resize and zero final-frame transfers. Windows native results and remaining human/platform checks: [GPU_COMPOSITION_RESULTS.md](../gpu/GPU_COMPOSITION_RESULTS.md). Unavailable contexts skip; skips do not approve drivers. |
| Experimental GPU offline export | `tests/ui/render_export_test.cpp` (`creative-suite-main-editor-render-export`, `creative-suite-main-editor-gpu-export`); `render_queue_model_test.cpp`; `tests/application/main_window_integration_test.cpp`; `libs/tests/opengl_composition_test.cpp` | Per-job default/snapshots/tooltips/nonmodal warning, CPU/GPU mixed queue, retry, injected limits/failures/malformed results/callback faults, cancellation/close and previous-output preservation; native pre-encoding CPU/GPU parity at 1080p/1440p/UHD/portrait 4K with exact alpha/geometry and RGB tolerance 2; RGBA/direct lookup coverage; decoded lossless output, text/keyframes/transitions/rates/trims/audio and masked linked PNG republication. Available native contexts must compose on GPU; unavailable-context skips do not approve drivers. [GPU_EXPORT_RESULTS.md](../gpu/GPU_EXPORT_RESULTS.md) records builds, tests, repeated measurements and pending human/platform acceptance. |
| GPU decoding, effects, composition, and encoding | Experimental Windows/NVIDIA decode, ordered GPU effects/Fusion, and NVENC paths have implementation and automated/native integration evidence. | The implementation remains experimental; broader hardware, driver, platform, and human acceptance is pending. See the [GPU pipeline contract and evidence](../gpu/GPU_PIPELINE.md) and [acceleration plan](../gpu/GPU_ACCELERATION_PLAN.md). |
| Effects, workspace, settings, shortcuts, and main-window flows | `libs/tests/effects_test.cpp`; `tests/effects/effects_panel_test.cpp`; `tests/settings/settings_dialog_test.cpp`, `shortcut_manager_test.cpp`; `tests/timeline/timeline_widget_test.cpp`, `timeline_command_service_test.cpp`; `tests/playback/playback_worker_test.cpp`; `tests/ui/render_export_test.cpp`; `tests/ui/workspace_page_switch_test.cpp`, `edit_workspace_controller_test.cpp`; `tests/application/main_window_integration_test.cpp`; `tests/project/project_file_test.cpp` | `EditWorkspaceActions` owns Edit-only Timeline commands, handlers, shortcut registration, and availability; the integration test checks action ownership, menu scopes, existing Delete/Ripple/Split/Copy/Paste and nudge assignments, text-field routing, Timeline preference persistence, and command disable/restore during project loading. `MainWindow` mounts these actions and forwards global loading/playback state. The [manual UI checklist](#manual-ui-validation) documents the Release-build interaction checks; cross-platform release checks remain open in the [roadmap](../ROADMAP.md). |
| Timeline dock minimum sizing | `tests/ui/timeline_dock_resize_test.cpp` (`creative-suite-main-editor-timeline-dock-resize`), registered in `tests/ui/CMakeLists.txt`, exercises the real MainWindow dock and separator mouse events. | Automated coverage checks resizing to approximately half the former compact minimum, keeping playback controls inside the dock while permitting clipped track content, maximum-height rows and scrolling after re-expansion, horizontal scrolling at the smaller minimum, no empty center column, side-dock show/float/redock transitions, Edit/Fusion/Render switches, and compact layout restoration after reopening. Manual Release check: drag the separator above the entire Timeline down to approximately 128 logical pixels on Windows; confirm track content can disappear while controls remain accessible, then expand and check both groups, scrolling, row-height preferences, and project state. Hide or float the other docks and repeat; restore them and confirm no blank central column remains. **Automated coverage present; manual check documented, pending (P2).** |
| Render queue and export | `tests/ui/render_queue_model_test.cpp`, `render_export_test.cpp`, `workspace_page_switch_test.cpp`; `tests/application/main_window_integration_test.cpp`; `libs/media/tests/video_encoder_test.cpp` | `RenderWorkspace` owns queue commands and continues rendering immutable job snapshots when the active workspace changes; the integration test waits for queued jobs to finish after switching Render → Edit → Fusion. Accepted application close routes cancellation through the workspace and verifies the canceled destination is not published. Existing queue/export coverage checks cancel, worker completion, output preservation, cleanup, retry, and project independence. See the manual UI checklist for switching workspaces, returning to Cancel, and closing during a queue. Manual encoder/profile, audio, rendered-appearance, and Explorer-style acceptance remains pending. |
| Image Editor linked media | `tests/project/project_file_test.cpp`, `tests/application/application_media_services_test.cpp`, `tests/application/main_window_integration_test.cpp`, `tests/timeline/timeline_widget_test.cpp`; producer-side checks in `apps/image-editor/tests/image_editor_ui_test.cpp`, `image_editor_mask_ui_test.cpp`, and `image_editor_raster_ui_test.cpp`; the main-window consumer generates a real PNG from a linked raster image and layer mask plus linear exposure adjustment in `.cimg` v22 via the Image Editor core when both apps are enabled and asserts retained alpha after refresh. The `.csp` contract is unchanged. | Full two-app validation is listed in [`docs/image-editor/validation/MANUAL_VALIDATION.md`](../../image-editor/validation/MANUAL_VALIDATION.md); acceptance of remaining linked-image scenarios is pending. |
| Motion Studio linked compositions | `tests/project/project_file_test.cpp` covers `.csp` v24 Media Pool and Timeline links plus v23 compatibility; `tests/timeline/timeline_model_test.cpp` covers retaining source, position, duration, and original audio state when linking; `tests/application/application_media_services_test.cpp` and `tests/media/media_library_test.cpp` cover a new linked Media Pool item and refreshed video presentation. Motion producer-side `.motion` source-in mapping, preview/export, migration, and versioned handoff-request cases are in `apps/motion-editor/tests/composition_document_test.cpp`, `preview_renderer_test.cpp`, `motion_video_export_test.cpp`, and `motion_document_store_test.cpp`. | Manual two-app validation remains required: create links from a video clip and from image/video Media Pool items, save multiple Motion revisions, confirm only the linked output refreshes, reopen the `.csp`, test publication cancel/failure and missing document/render recovery, test concurrent Motion writers, and confirm Save As becomes independent. See [Motion linked-composition manual check](#motion-studio-linked-composition-manual-check). |

| Timeline track header context menu | `tests/timeline/timeline_widget_test.cpp`; `tests/ui/edit_workspace_controller_test.cpp` | Fixed-header Video/Audio requests survive horizontal and independent vertical scrolling without changing selection; clicks outside the header do not request the menu. Target-ID controller checks cover rename, same-group reorder and boundaries, removing an empty track, and blocking an occupied track without history changes. Manual menu order, cancellation, Edit-menu retention, and clip/transition context menus are listed in the Timeline UI checklist below. |

### Current coverage gaps and pending validation

- **P0 — critical paths mapped:** project persistence, migration, rejection of
  invalid data, autosave, and recovery have automated evidence and documented
  manual workflows. The owner reports repeatedly migrating the same long-lived
  `.csp` project as persisted-format versions advance and confirmed that the
  requested save/reopen, autosave-recovery, and invalid-project preservation
  checks worked on the Windows 11 reference PC (Ryzen 5 3600, 32 GB RAM,
  GTX 1660 Super 6 GB). Migration across the persisted-format versions in use
  is treated as passed. The owner also reports that reopening unsaved work
  through recovery after forgetting to save has restored the project every
  time it was needed. Representative project-size and detailed failure-case
  acceptance remains pending.
  This source-level inventory does not prove the tests pass or exhaustively
  review every assertion.
- **P1 — pending validation:** complete offline-media and export workflows.
  Windows Explorer file-drop acceptance passed on 2026-10-07. Image Editor
  linked handoff remains behind its standalone and cross-application
  acceptance gates.
- **P2 — pending validation:** confirm compact Timeline dock resizing by hand
  in the owner's running Release build (native Windows automated resize and
  visual inspection passed on 2026-10-09); record Windows release checks and complete
  macOS/Linux, graphics-driver, audio-device, and reference-PC performance
  results as access to those environments allows.
- **Planned, not implemented:** the approved YouTube export preset and later
  advanced editing features remain roadmap work, not current regression gaps.

## Windows updater manual check

The Video Editor must advertise and update only its own installation. Use a
disposable Windows profile and the generated setup executable. Confirm that
the release notes, progress, cancel, and retry controls behave as documented;
the setup waits for the editor to close, reuses its selected install directory,
and leaves projects, preferences, and recovery snapshots intact. Then exercise
an interrupted download, a failed setup, and restoration from the Hub. Record
the result in the task or release validation record. This check is pending until
the installer can be generated with Inno Setup.

## Manual UI validation

Color comparison manual check (pending): in the Release Video Editor, open a
project with a captured Gallery still, a saved grade version, and a visible
Color Viewer frame. Select the still and confirm the Viewer stays unchanged
until a comparison mode is chosen. Check Off, Split-screen (reference left,
current frame right, both preserving aspect ratio), and Wipe at the center,
both endpoints, by dragging the divider, and with the accessible slider. Select
a saved grade version and press Compare Version: confirm the current graph is
not applied or modified, the saved graph is on the reference side, Off starts
Split-screen, and an active Wipe mode and divider position are preserved.
Switch between Gallery and saved-grade references and confirm only one source
is active. Switch to Edit and back to Color; confirm a valid comparison returns.
Select an unavailable still, remove the active still, change clips/projects,
and remove the active saved version; confirm the grade reference clears when
required and comparison returns Off. Check that comparison does not dirty the
project or change the clip, playhead, scopes, or Undo/Redo state. This interface
check remains pending; automated coverage is listed above.

Inspector expansion regression evidence (2026-10-11, Windows, Qt 6.7.2,
Video Editor 0.1.0 Release): the earlier dock-geometry checks passed but missed
the empty full-height layout area below Media. The updated test reproduced that
failure by requiring Timeline to span both Media Pool and Preview and checking
that no unused area separates Media from Timeline. After rebuilding the nested
left-area dock tree, `creative-suite-main-editor-media-pool-dock-layout` passed
on both offscreen and native Windows platforms. Coverage also checks independent
toggles, unchanged Bins/Media geometry, reopening, rebuilding a saved v9
Inspector-only layout from before the fix, and restoring the default layout.
Inspection of native rendered-window captures confirmed Timeline occupies the
lower-left space while only Inspector reaches the right-side workspace bottom.
The Timeline dock resize, workspace page switch, and MainWindow integration
tests also passed offscreen. Human dock-divider checks and Linux/macOS execution
remain pending. Optional test captures are enabled by setting
`CREATIVE_SUITE_LAYOUT_TEST_CAPTURE_DIR` to a directory under `build/`; the test
saves normal, immediate, settled, reopened, and migrated Inspector layouts.

Panel layout gallery evidence (2026-10-21, Windows, Video Editor 0.1.0
development Release): the workspace layout gallery test passed with both native
Windows and offscreen Qt platforms. Native captures of the editor and the empty
and populated gallery were inspected: the Layouts button appeared at the
toolbar's right edge, and the dark dialog showed three distinct built-in diagrams,
the saved panel map, and its Update/Rename/Delete controls without clipped
cards. The main-window and Media Pool dock layout tests passed offscreen.
Interactive confirmation prompts and moving floating panels between monitors
remain pending manual acceptance.

Timeline dock evidence (2026-10-09, Windows 11, Video Editor 0.1.0 Release):
`creative-suite-main-editor-timeline-dock-resize` passed with the native Windows
platform as well as the offscreen platform. Synthetic separator mouse events
reduced the full dock from 460 to 128 logical pixels on Windows, approximately
half the former 254-pixel compact minimum; the outer viewport retained 24 pixels.
Rendered-window inspection confirmed the toolbar remained visible, track groups
were hidden, and the ruler was partially clipped without an empty central column.
The strengthened regression failed before the change (238-pixel offscreen
minimum) and passed afterward. The test also checks that re-expansion reveals
the track viewports and scrolling, preserves row-height preferences, supports
dock relocation and workspace switching, and restores the compact layout after
reopening. Human pointer-drag acceptance and macOS/Linux native validation
remain pending.

The five focused Timeline/widget/workspace/controller tests passed. The broader
`creative-suite-main-editor-main-window` test remains pending: it intermittently
exits with `0xc0000409` while constructing the legacy Preview-layout fixture,
also reproduced with the previous central-dock arrangement. It must be resolved
before release acceptance. The full repository attempt passed 61/100 tests;
35 failures were missing test executables, three were unchanged Image Editor
test failures, and one was this main-window failure. Unrelated applications
were not rebuilt for this application-local fix.

Automated tests do not replace visual validation. The following must be checked
in the running Video Editor after UI or integration changes:

- application startup and clean shutdown;
- on Windows, confirm the temporary Video Editor icon appears for the Release
  executable in Explorer and for the running window/taskbar;
- while a project is being prepared, confirm File, Edit, View, and Help remain
  available, project-changing commands are disabled, and the progress dialog
  does not block the rest of the application;
- Help > System: confirm the dialog shows application version `Beta 0.1.0` and the full
  path of the executable currently running; after a Release build, confirm the
  path points to the intended updated binary rather than an older installed
  copy;
- Settings action: confirm the menu-bar action immediately left of `Help`
  opens a modal dialog with `General`, `Autosave`, `Timeline`, and `Shortcuts` tabs, closes
  without changing project dirty state, and leaves the existing Edit menu
  preferences available;
- Settings persistence: in the Release application, change the GPU preview
  toggle and workspace transition style, close and reopen Settings, then restart
  the application and confirm both values remain selected. Changes apply
  immediately; no separate Save action is needed;
- Settings > General: confirm preview performance metrics are disabled by
  default, can be enabled immediately, persist globally after reopening the
  editor, write aggregated numeric `preview/performance_metrics` samples about
  once per second while Preview is active, and stop logging when disabled;
  confirm this preference does not modify project dirty state, `.csp` data, or
  Undo/Redo;
- Settings > General workspace transitions: confirm animation starts enabled
  at 250 ms with `Workspace content` selected; choose `Entire application
  window`, disable animation, and reopen Settings to confirm style, toggle, and
  duration persist. In the Release editor, switch Edit → Fusion → Render and
  back in content mode; confirm the window and File/Edit/View/Settings/Help menu
  bar stay fixed while the Media Pool/Effects toolbar, docks, global footer,
  page selectors, and all workspace content slide together below it. Confirm no controls above
  the menu bar or project dirty state changes. Select whole-window mode and
  repeat; confirm the native frame, navigation, toolbars, and docks move
  off-screen and return from the opposite side at the original position, with
  the desktop visible. Repeat with the window normal and maximized and verify
  maximized state is restored. Turn animation off and confirm both styles switch
  immediately. Rapidly request several destinations and confirm the last
  request runs after the current transition, without duplicate page activation
  or project dirty-state changes;
- Settings > Shortcuts: edit a shortcut, confirm it applies immediately and
  persists after reopening the editor, clear a shortcut to disable it, confirm
  duplicate combinations are rejected and the previous value is restored, and
  validate both individual `Reset` and confirmed `Reset All`. Confirm the list
  is grouped by populated scope and each group explains where its commands work;
  Fusion and Render headings stay hidden until those scopes have commands;
- shortcut scopes: assign the same sequence to Edit, Fusion, and Render
  commands, switch between the three workspaces, and confirm only the active
  workspace's command responds while the Application command remains available.
  Confirm Shared commands work in Edit and Fusion, are inactive in Render, and
  cannot reuse a sequence assigned to Edit or Fusion. Return to each workspace
  and confirm customized bindings are restored without changing the project or
  Undo/Redo state;
- workspace navigation shortcuts: press Alt+1, Alt+2, and Alt+3 from each of
  Edit, Fusion, and Render and confirm they select the matching footer page,
  including while Render keeps the Timeline read-only. In `Settings > Shortcuts`,
  change, clear, and restore each Application-scoped binding; confirm selector
  tooltips track the binding and that transitions still reach the latest
  requested destination when page changes are requested during an animation;
- workspace menus and toolbar: confirm File, View, Settings, and Help remain
  available in Edit, Fusion, and Render; shared Undo/Redo and the Media Pool and
  Effects toolbar controls appear in Edit and Fusion; Edit-only commands appear
  only in Edit; and the Edit menu is hidden in Render. Confirm View's Media Pool
  and Effects submenus disappear in Render while View retains its application
  commands. Separators and menus without applicable commands should be hidden.
  Switch screens and confirm command enablement, selection, playhead,
  playback, project contents, Undo/Redo, and dirty state are unchanged;
- Edit command ownership in the Release build: in Edit, exercise Delete,
  Ripple Delete, Split, Copy/Paste Attributes, track commands, Blade Tool,
  Ctrl+Left/Ctrl+Right, and both Timeline preferences. Confirm the commands
  disappear outside Edit, keyboard assignments return when Edit is selected,
  Copy/Delete/Shift+Delete route to editable text fields when focused, and
  project loading disables and restores the applicable actions;
- text focus in Edit: select a Timeline clip and place the focus in an editable
  field inside the window. Press Ctrl+C, Delete, and Shift+Delete; confirm they
  copy, delete, and cut the field text normally without removing the Timeline
  clip. Return focus to the Timeline and confirm the Edit commands act on clips;
- dock resizing, floating, re-docking, and restoration; in Edit and Fusion,
  confirm there is no empty central column between Media Pool and Preview,
  then drag Preview to another dock area, tabify it, float it, and close it.
  Confirm `View > Preview` reopens it. Save and restart with a custom tab or
  floating arrangement and confirm it restores. Enter Render with Preview
  visible and hidden, then return to Edit or Fusion and confirm the same Preview
  widget returns to its prior dock location, floating state, and visibility;
- Timeline: drag the upper dock separator downward and confirm the entire
  dock can shrink well below its former minimum (approximately 128 logical
  pixels with the default Windows font/style; DPI and platform metrics may
  vary); confirm playback controls remain visible while the ruler and track
  groups can be clipped or hidden, including with the horizontal scrollbar
  shown; expand it again and confirm both track groups return;
  close/reopen the editor and confirm the compact dock height is restored;
  confirm the dock shows only its official Timeline title, without
  a duplicate internal title or the former Click to select interaction hint,
  while the playback controls remain available; confirm the
  dock remains resizable when it is the only non-floating dock and a central
  resize area appears above it; confirm the dock can be resized below the
  preferred Video and Audio row heights without reserving a visible viewport
  for either group, and confirm vertical scrolling reaches taller rows and
  additional tracks after expanding the dock; confirm changing the dock
  height does not change saved row-height preferences or project state; confirm the
  application footer keeps playback status at the left, workspace selectors
  centered, and memory usage at the right in Edit, Fusion, and Render;
  confirm Previous Frame, Play/Pause, and Next Frame show only media icons,
  update the Play/Pause icon correctly, and retain working tooltips; confirm
  the mouse Selection Tool icon is checked initially, the Blade Tool is an
  icon-only mutually exclusive mode, and both accessible names and tooltips
  remain available; confirm no Add Text button is shown; confirm the center of
  the application footer shows the active `Edit` button, icon-free Fusion
  button with no text or icon, and labeled `Render` button in the centered
  application footer rather than the top toolbar;
- Timeline construction (F1): confirm the control row, scrolling viewport,
  and fixed track headers retain their layout. Check the saved monitor
  volume at startup and confirm its label, slider, and percentage are grouped at
  the far right of the control row, after zoom and separated from playback and
  Timeline tools. Confirm the zoom slider has a white handle and no adjacent
  plus/minus buttons, and that its percentage indicator follows zoom changes;
  check the initial Snap state and Selection/Blade switching. Confirm the five
  track-management buttons are absent from the control row and the same commands
  remain in `Edit`. Right-click Video and Audio headers and verify the menu order
  is Add Video Track, Rename Track, Track Up, Track Down, Remove Track. Cancel
  the menu and confirm selection, project dirty state, and Undo/Redo history are
  unchanged. On different active tracks, rename, move, and remove the track
  whose header was clicked; verify movement stops at each group's boundaries,
  an empty track is removed, and an occupied track remains. Repeat after
  horizontal scrolling and after scrolling each Video/Audio group to rows
  outside the visible area. Confirm right-click menus on clips and transitions
  still work. Switch Edit/Fusion and back; check global footer status updates
  and playback buttons and shortcuts. The widget and controller tests cover
  coordinate conversion and target semantics; manual editor validation remains
  pending;
- independent Timeline panes: load a project with one or two Video and Audio
  tracks and confirm the default 50/50 split leaves each track row at its
  configured height, Video's last row meets the divider from above, and Audio's
  first row starts directly below it. Unused pane height should stay at the
  outer edges. Increase and reduce row height; confirm Video grows upward,
  Audio grows downward, and the gap between the groups does not grow. Load a
  project with many Video and Audio tracks.
  Scroll Video to its first and last rows and confirm Audio stays still; repeat
  for Audio. Use the wheel over each pane, click and edit clips after scrolling,
  and confirm the corresponding fixed headers move with those rows. Confirm the
  horizontal scrollbar, ruler, zoom, and playhead remain shared. After
  scrolling the groups to different positions, drag the divider near its left,
  middle, and right edges; confirm both track lists move by the same vertical
  distance while the pane sizes change, individual track row heights stay
  constant, and any relative offset is preserved, including when one group has
  no overflow. Restart the editor and
  confirm its ratio is restored for another
  project. Empty each group in turn and drop compatible and incompatible media;
  verify only compatible media creates a track, one Undo removes both track and
  clip, Redo restores them, and video audio companions remain linked. Repeat
  navigation with the shared Timeline visible in Render and confirm clip edits
  remain blocked. Automated coverage is in the Timeline widget, command,
  controller, and settings tests; this Edit/Render visual check is pending;
- Playback across clip boundaries: play adjacent clips with different source
  in-points and confirm the Timeline playhead advances continuously while each
  next clip opens. Confirm the preview switches to the current Timeline position
  instead of restarting at source frame zero; if opening takes longer than one
  frame, older preview frames may be skipped. Pause, Stop, seek, and edit during
  a pending activation and confirm stale frames do not reappear and the project
  dirty state changes only for the actual edit;
- Playback FPS separation: keep the project Timeline at 30/1 FPS and play
  adjacent 24, 30, and 60 FPS sources with nonzero source in-points. Confirm the
  Timeline playhead cadence and audio clock remain at 30 FPS through each cut,
  while the Preview follows the matching source frames. Check Preview metrics
  for `timeline_fps_numerator=30`, `timeline_fps_denominator=1`, and
  `target_fps=30`; the media metadata continues to report each source's own
  `source_fps`. Also check standalone media playback: `target_fps` follows the
  source rate and Timeline FPS is reported as `0/0`;
- New and reset Timeline defaults: start the editor and confirm an empty
  `Video 1` row followed by an empty `Audio 1` row. Use File > New Project and
  confirm both rows remain with no clips and a clean project state. Save and
  reopen, then confirm both lanes persist. Open an existing project that stores
  only video tracks and confirm its saved track layout is preserved;
- Project canvas and frame rate: start the editor and confirm its empty project
  is 16:9 (1920×1080) at 30 fps. Use File > New Project, confirm the defaults,
  then create a 9:16 project at 60 fps. Place video and text on the Timeline and
  confirm their Preview framing uses 1080×1920. In Render, choose Project and
  confirm the resolution is 1080×1920 and the initial output rate is 60 fps;
  export a short clip and confirm its dimensions. Save and reopen the project.
  Open New Project again and cancel; confirm the active document and its dirty
  state remain unchanged. Open a v18 project and confirm it stays 16:9 while
  retaining its saved Timeline rate. On a project with video, text, linked
  audio, keyframes, and a transition, use File > Project Settings to change the
  canvas and FPS. Confirm the current choices are shown, elapsed Timeline time
  is preserved, Preview and Project-resolution Render update, and Undo/Redo
  restores and reapplies the complete settings change. Save and reopen the
  result, then try a rate conversion that would collapse a one-frame clip and
  confirm the project remains unchanged. Cancel Project Settings and confirm
  no state changes;
- Timeline timebase and migration: create a new project and confirm its
  Timeline rate is 30/1 FPS. Place 24, 30, and 60 FPS videos on the Timeline,
  including a nonzero source in-point; play and export the same section at
  multiple output rates, then compare the visible source moments and audio
  synchronization. Split and trim each rate and confirm Timeline durations,
  source ranges, and media bounds remain consistent. Open a pre-v11 project
  with online video and confirm its rate comes from the first online video in
  Timeline order and does not change after reconnecting offline media. Confirm
  converted clips preserve playback speed and transition continuity, opening
  alone does not add the dirty marker, and saving/reopening keeps the converted
  positions and durations stable. Also open a legacy project with no online
  video and confirm it uses 30/1 FPS. For a pending offline clip, restore its
  media from the Media Pool without reopening the project; confirm the saved
  Timeline rate remains fixed, the clip and following transition junction are
  converted once, Undo/Redo restores and reapplies the conversion, and the
  project dirty marker reflects the restoration;
- Workspace pages: confirm startup selects Edit; click the icon-free Fusion
  button and confirm the existing Preview is labeled `Viewer`, the bottom dock
  title changes to `Node Editor`, the Timeline is hidden, and the Inspector
  shows the selected node controls while Bins and Media remain available. Add
  Transform and Color nodes, drag output ports to connect them in sequence,
  change their parameters,
  and confirm the selected clip's Preview updates. Add a Media Pool image Input
  and Merge it over the selected clip; confirm transparent pixels reveal the
  background. Move a node, remove a node, then Undo and Redo the graph edits;
  confirm the node layout, connections, parameters, and project dirty marker
  follow history. Select Render and confirm Settings occupies the resizable
  left dock to the application footer, while the same live project Preview and
  render queue remain side by side in the central area. Confirm the read-only
  Timeline stays in the bottom dock, below Preview and Queue, beginning to the
  right of Settings. Confirm the Preview follows the current playhead and
  playback. At central widths of at least 1100 px, resize Preview and Queue and
  verify Preview starts wider than Queue. Shrink the window below 1100 px and
  confirm only Preview and Queue stack vertically while Settings stays in its
  left dock and Timeline remains below the central area. Verify Settings controls
  fit without horizontal scrolling and the Browse button remains visible; long
  codec names should be available from the selector and its tooltip. Widen the
  window again and confirm the horizontal layout returns without losing queue
  jobs or settings. Confirm **Add to Queue** remains fixed below the Settings
  scroll area, is the only add action, and adds a job when the configuration is
  valid. With Settings scrolled to the top, hover each closed selector and
  numeric field and use the mouse wheel; confirm the Settings panel scrolls but
  the selected options and numbers do not change. Confirm clicking a selector
  option, using the keyboard, and editing numeric fields still work. Confirm output
  formats and encoders come from the active
  FFmpeg build and incompatible codec/container combinations are absent. Check
  project-size resolution and the persisted project Timeline rate (30 fps for
  new projects), custom dimensions, and Low, Standard, High, and Custom
  bitrate behavior. Add two jobs with different output settings, change the
  project or form, and confirm the earlier job retains its snapshot. Reorder
  and remove jobs, confirm preparing a job does not dirty the project, and
  confirm the queue starts empty in a new application session. Add two jobs and
  use **Start Queue**: confirm rows show progress and finish as Completed, the
  output files open and play, and the project remains clean. While the queue is
  running, confirm Add, Remove, and Move controls are disabled while Settings
  remain editable and do not alter queued snapshots. Switch to Edit or Fusion
  and confirm the queue continues from its captured snapshots and the Timeline
  becomes interactive. Return to Render and confirm Cancel is available there;
  cancel a long job and confirm its previous destination stays intact, the
  active row becomes Canceled, and later rows remain Prepared. Try adding jobs
  with the same destination and confirm the queue is rejected; add jobs targeting
  existing files and confirm a single grouped replacement prompt appears.
  Retry and confirm canceled and failed jobs run again while completed jobs are
  skipped. Close the application with a queue active and confirm it cancels the
  current job without publishing a partial destination; reopen the application
  and confirm the session queue starts empty.
  Cause one job to fail with offline media and confirm the failure is logged
  with useful job and media context, later jobs still run, and the failed row
  can be retried. In Render, confirm only the Render Settings dock occupies
  the left side, starts at about 480 px wide, can be resized, and extends to
  the application status bar. Preview and Queue must remain horizontal columns
  in the central area, with the Timeline in the bottom dock below them and
  beginning to the right of Settings. Repeat in a narrow window; confirm the
  Settings dock yields space to the central area and Preview and Queue switch
  to their compact layout. Resize the Settings dock, then try selecting a
  clip, seeking on the ruler, editing or dragging a clip, dropping media or an
  effect, opening a context menu, and changing zoom or track height; confirm
  none changes the project, playhead, selection, history, dirty state, or
  playback. Confirm the horizontal and vertical scrollbars still navigate the
  project. Return to Fusion and Edit and confirm the previous dock positions,
  sizes, visibility, and lower-corner assignments are restored and the
  Timeline controls and interactions return. Repeat with the Timeline dock
  hidden before entering Render; it must be shown below Preview and Queue,
  then hidden again on exit. Close the application from Render and reopen it
  to confirm it starts in Edit with the
  previous dock layout. Resize the bottom Timeline dock in Edit and Fusion.
  Click all selectors and confirm
  selection, playhead, playback, Timeline contents, Undo/Redo, and project
  dirty state remain unchanged by workspace switching. In Fusion, graph edits
  must update dirty state and support Undo/Redo;
- Functions window: press Shift + Space with focus in the Timeline, Media
  Browser, and Preview, in both Edit and Fusion, and confirm the non-modal
  `Functions` workspace catalog opens centered over the editor and receives focus.
  Search for visual filters and confirm the list updates. In Edit, verify the
  catalog does not create correction nodes and that searching remains available
  without a selected clip. Select a video or image clip, open Color, and create
  corrections and a parallel branch there. In Fusion verify Add/Enter/double
  click create graph nodes. Verify Edit generators/Text/transitions
  show their drag-only hint and remain available for dragging without selection.
  Confirm Cancel closes the
  picker without editing, while outside clicks still reach their target and
  close Functions. Verify Escape, the title-bar close button, and Shift + Space
  while focused all close it. Space alone still controls playback. Opening,
  searching, or canceling must not change project dirty state, Timeline
  selection, playhead, playback, or Undo/Redo. Change the shortcut in
  `Settings > Shortcuts`, verify the new assignment applies, then reset it to
  Shift + Space;
- Timeline selection and empty-row behavior: select a clip, click an empty
  content area, and confirm both the Timeline clip and Media Browser item are
  deselected; press and drag from that empty area and confirm no clip moves,
  no ghost appears, and no project or Undo/Redo state changes; when clips on
  different rows overlap in time, confirm clicking each row selects only the
  clip in that row, while starting a drag on an actual clip still moves it;
- Timeline monitor volume: confirm the `Volume` slider and percentage indicator
  are visible, start at 100%, accept 0%-200%, restore the global `QSettings`
  value after reopening the editor, and apply changes while playback continues
  without changing the project dirty state, clip/track gains, `.csp` data, or
  the operating-system volume; test 0%, 50%, 100%, 150%, and 200% with media
  that has audio, media without audio, and static images;
- Timeline track height, maximum row height, vertical scrolling, stable
  one-hour horizontal scale, horizontal scrolling for longer content, zoom
  controls from 25% through 51,200%, progressively denser adaptive frame guides
  in the upper ruler, one guide per frame at frame-level density, no per-frame
  text over clips, and no vertical grid lines crossing clip content,
  clips filling the track row vertically without top or bottom margins,
  Ctrl + wheel playhead anchoring, button playhead anchoring, timecode labels in
  `HH:MM:SS.mmm`, and the fixed upper-left global playhead readout while
  horizontally scrolling; confirm its rational-rate value advances through
  adjacent clips, updates during playback, seek, and transient scrub, and stays
  meaningful in gaps and with no active clip; click-and-drag
  playhead scrubbing on the upper time ruler, live playhead movement after a
  seek even when an intermediate frame is skipped, empty gaps without overlays,
  no Media Browser selection while scrubbing, selecting a clip without moving
  the playhead, playback playhead movement while a bin or different Media
  Browser item is selected, and the optional Edit > Move Playhead to Selected Clip Start
  preference, visual order, and release of any active Timeline mouse grab when
  clips are deleted or the track model is refreshed; drag a clip between rows
  and within the same row to confirm that the source is dimmed, the ghost
  follows the cursor, an occupied target is red, and no project change occurs
  before release; cancel the gesture and confirm the ghost disappears; drag a
  media item from both Media Browser modes and confirm that its duration-sized
  ghost follows the cursor, invalid areas show a red marker, folders remain
  rejected, and the existing drop creates exactly one clip only on release;
  confirm the checked-by-default Magnetic Snap button, place clip edges side
  by side within and beyond the eight-pixel tolerance, move between tracks,
  verify the guide line and Timeline-boundary snapping, then disable the tool
  and confirm the raw cursor frame is preserved; confirm Text drops keep their
  cursor marker and transition drops highlight a contiguous cut within the
  current hit area; confirm the snap toggle does not dirty the project;
- Media Browser list/block toggles, restoration of the last global mode and icon
  scale, slider adjustment from 50% to 150% in 10% steps, default 100% sizing,
  cached thumbnails, seven-character labels with ellipses, no technical second
  line, full-name inline editing, hover over the information icon for the
  complete technical tooltip, selection, clicking bins without
  losing the selected path or expanded branches, bins, context actions,
  folder items shown alongside media, folder icons, inline renaming with
  double-click and F2, automatic New Bin naming without dialogs through the
  context menu, protection of
  All Media/Unsorted, and preventing folder items from producing media drag data,
  native drag previews showing the cached media thumbnail or folder icon with
  the compact name, pressing and moving a media item with the left mouse button
  starts the native drag preview in both list and block modes, and rejecting
  folder previews at the Timeline,
  the `Media Pool` text button below the menu bar next to the `Effects` group
  button, switching between the Media Pool and Effects groups, the `Media Pool`
  submenu with independent `Bins` and `Media` actions, moving, resizing,
  floating, closing, re-docking, and tabifying each dock,
  restoring both docks through `View > Media Pool`, restoration of the
  complete workspace layout after restarting the editor, and `View > Restore
  Default Layout` without marking the project dirty,
  offline media, right-click New Bin in the media area and bin tree, creation
  of child bins, dragging media to bins, dragging bins into bins, preservation
  of empty sub-bins, rejection of All Media/blank/self/descendant/collision
  drops, project dirty state, persistence after save/reopen, drag-and-drop
  through the scrollable Timeline viewport in both list and block modes,
  horizontal-scroll coordinate conversion, rejection of the track header and
  ruler, and creation of exactly one clip; confirm that invalid inline names
  restore the previous
  label and report a concise status message, and confirm that no Add to
  Timeline or New Bin buttons, redundant status row, or excessive top/bottom
  spacing is shown while media drag-and-drop remains available; confirm that
  branch lines make nested bins visually distinguishable at one or more levels;
- Effects workspace: confirm that `Toolbox` and `Favorites` appear as a
  vertical pair in the left column, with `Favorites` below `Toolbox`, and that
  `Effects` is beside them while `Bins` and `Media` are hidden; confirm all
  three effects docks can be moved, resized, floated, closed, re-docked, and
  tabified independently; confirm `Favorites` starts empty and receives no
  effects automatically; drag the visible separators to resize the column and
  the Effects list, confirm the 20 px Toolbox/Favorites and 30 px Effects
  minimums, and verify the chosen sizes return after restarting;
  confirm the three docks are individually available in
  `View > Effects`; click `Media Pool` to return to `Bins` above `Media`, and
  confirm the toolbar actions synchronize their checked state; select every
  Toolbox category and confirm the Effects list shows only the implemented
  entries (`Grayscale`, `Brightness`, `Contrast`, `Saturation`, `Gain`,
  `Cross Dissolve`, `Fade to Black`, and `Text`), including four draggable
  video filters plus draggable Text and transition tools; drag each visual
  filter onto video and image clips and confirm drops on audio, text, gaps, and
  track headers are rejected; select a clip and open Functions with Shift +
  Space, search for a filter, and apply with both Add and Enter; add repeated
  filters, adjust parameters to their minimum and maximum values, reorder and
  remove stack entries, and verify Undo/Redo after each operation; use a PNG
  with transparent pixels and confirm its alpha remains intact; compare Preview
  with an export of the same stack and confirm filter order and appearance
  match; toggle a filter off and on, confirm its row dims/restores and that its
  parameters remain editable while disabled; save and reopen a version 18
  project and confirm effect IDs, order, enabled states, and parameter values
  persist; open a version 17 project and confirm every existing filter starts
  enabled, then open a version 16 project and confirm it starts with no visual
  filter stack; drag Text to multiple tracks
  and frames, confirm it creates a five-second text clip at the drop position,
  rejects overlap, and participates in Undo/Redo and project dirty state; drag
  Cross Dissolve and Fade to Black onto contiguous clip cuts on multiple
  tracks, confirm the target cut is highlighted and the transition appears
  only on release; verify Cross Dissolve shows both clips moving during the D
  frames before the cut and shifts the incoming and later clips left by D,
  while Fade to Black keeps their positions; seek and play before, during, and
  after both transitions; verify outgoing audio continues during the visual
  overlap and incoming audio starts at the original cut from its source position
  at local frame D; change the Cross Dissolve duration and confirm the
  ripple updates atomically; verify Undo/Redo restores positions and transition
  state and project dirty state updates; confirm drops away from valid cuts are
  rejected; confirm
  Gain remains non-draggable and does not change the Preview, Timeline,
  project dirty state, or Undo/Redo; close and reopen the editor to
  confirm layout version 9 restores the saved arrangement, a collapsed version
  8 Preview layout is repaired beside Inspector, and a legacy version 7 layout
  is upgraded with Preview in its default area; use
  `View > Restore Default Layout` to restore the Media Pool default;
- first launch: confirm the Video Editor opens maximized with Media Pool on the
  left, Inspector on the right, Preview in the center, and Timeline across the
  bottom; switch repeatedly among Edit, Fusion, and Render using both
  transition styles and confirm the top toolbar, menu bar, and dock boundaries
  remain separate and usable after each animation; resize or rearrange the
  docks, close the editor, and confirm the window geometry and complete dock
  and toolbar arrangement are restored without changing project dirty state;
- playback controls, keyboard shortcuts, seeking, trimming, Blade Tool, and
  clip movement; clear both the Media Browser and Timeline item selections,
  place the playhead over a valid clip, and confirm Play resolves that clip
  and starts playback; also confirm that playback crosses a text-to-video
  boundary without an out-of-range-frame error, and that `Project opened.`,
  `Loading timeline clip...`, and other transient status messages appear beside
  the frame in one compact footer line without a separate global status row;
- use Previous Frame and Next Frame buttons and their existing keyboard
  shortcuts within video, image, and text clips and at contiguous junctions
  in both directions; check the Preview, playhead, active clip, gap and Timeline
  limit messages, and transitions on different tracks without changing project
  dirty state or history;
- hover over both edges of a clip and confirm the horizontal resize cursor
  appears in the edge hit area, returns to the default cursor inside the clip,
  and disappears outside its edge or when the pointer leaves the Timeline;
  split a video, drag the 8-pixel strip centered on the shared cut, and confirm
  the preview moves both sides while preserving the cut; then drag each
  8-pixel side handle and confirm only that clip changes, the neighbor stays
  fixed, and extending into it creates an overlap whose edited edge remains
  marked in the preview while the later-starting clip stays visible above;
  play through the overlap and confirm audio switches to the
  visible clip, then switches back if the underlying clip continues; verify
  one-frame minimums, source limits, transition selection on a simple click,
  and Undo/Redo for both gesture modes; save and reopen the overlapping
  project; also extend an outer edge into a gap and confirm video source limits,
  still-image frame holding, and text duration extension; repeat with the
  playhead inside and outside the edited clip, confirming the selected clip,
  playhead, Preview frame, and one Undo/Redo entry after each valid release;
- for edge-gesture validation, release the mouse at a different frame from its
  last drag event and confirm the final frame is used; click a shared cut
  without moving and confirm it selects the transition without editing;
  repeat these checks with video, still-image, and text clips where applicable;
- with a multi-layer Timeline composition, choose Full, Half, and Quarter from
  `View > Playback Preview Quality`. Confirm the Preview composition uses
  1920×1080, 960×540, and 480×270 respectively (the preview metrics report the
  submitted dimensions), playback continues through changes, and a paused
  frame is recomposed immediately. Confirm audio, playhead, selection,
  Undo/Redo, and project dirty state do not change; reopen the editor and verify
  the selected quality persists. Check that isolated Media Browser preview is
  unaffected and a 1920×1080 Render job still exports at its configured full
  output size;
- use the default-enabled Preview performance metrics (or enable them in
  Settings) and compare a simple 1080p playback run
  with the metrics disabled: confirm the one-second summaries include decode,
  composition, decoded-frame cache hits, text-raster cache hits, and final
  composition-cache hits, `metrics_schema_version="9"`, absolute Timeline
  frame/seconds/timecode when a project position is available, Timeline FPS
  rational fields, p95/p99 timings,
  delivery FPS, window-local `first_frame_ms`, lifecycle timings for media
  open, audio setup, composition setup, activation, playback start, and seek,
  cache bytes, and process-resource fields;
  verify that a sequential run does not seek for every frame, that composition
  remains on the CPU, and that the optimized path does not change the Preview
  output, frame rate, project dirty state, or Undo/Redo;
- with Preview metrics enabled, cross several clip cuts including a text layer,
  scrub into a gap, and seek with no selected clip; confirm each associated
  `preview/performance_metrics`, `playback/slow_frame`, `playback/frame_delivery`
  sample, and playback error reports absolute `timeline_frame`,
  `timeline_time_seconds`, and `timeline_timecode`. Verify the global frame and
  timecode remain continuous at cuts while `active_clip_local_frame` or
  `clip_local_frame` restarts, source decode frames remain separate, and each
  delivery example's timecode matches its global frame. Standalone media events
  without a Timeline association must not invent a global position;
- with Preview metrics enabled, compare `decode_avg_ms` with
  `decode_packet_avg_ms`, `decode_receive_avg_ms`, `pixel_conversion_avg_ms`,
  `frame_cache_copy_avg_ms`, and `decode_discarded_frames`; confirm that
  sequential playback reuses the pixel converter, composed-playback gaps up to
  eight source frames use sequential draining and larger gaps use direct seek,
  neither path converts intermediate frames to RGBA, and only the requested
  target is materialized. Confirm zero `frame_cache_copy_count`, unchanged
  target pixels, and no extra overwritten frames; a seek rejected before moving
  a valid decoder position should continue from that position without
  materializing the intervening frames;
- with Preview metrics enabled, play the same Timeline twice through a video
  Cross Dissolve, starting at least one second before its first overlap frame;
  confirm the incoming decoder is prepared before the overlap, decoded-frame
  cache hits appear as the incoming frame arrives, and the first dissolve frame
  no longer incurs the measured `frame_at` seek spike. Verify the Preview keeps
  moving, the playhead stays continuous, and the next source frame decodes
  sequentially. Then seek directly into a dissolve and confirm normal decoding
  remains the fallback when preroll did not run in advance;
- with Preview metrics enabled during playback, compare `playback_ticks`,
  `pacing_skipped_frames`, `pacing_coalesced_frames`, `pacing_lag_avg_ms`,
  `pacing_lag_max_ms`, `pacing_lag_p95_ms`, `pacing_lag_p99_ms`,
  `pacing_audio_catchup_frames`, `pacing_deadline_catchup_frames`,
  `audio_clock_drift_samples`, `audio_clock_drift_avg_ms`,
  `audio_clock_drift_max_abs_ms`, and `audio_buffered_ms`,
  `emitted_frames`, `received_frames`, `submitted_frames`,
  `cpu_presented_frames`, `gpu_presented_frames`, `presented_fps`,
  `presentation_ratio_percent`, and `overwritten_frames`; confirm that a
  simple run stays close to the source FPS, that intentional catch-up reports
  skipped frames instead of emitting a burst, stale frames are counted after a
  seek/generation change, and the one-slot mailbox prevents unnecessary UI
  queue growth; for audio playback, confirm that a one-frame drift does not
  immediately skip video frames, that audio catch-up starts only after three
  consecutive ticks above the tolerance, and that no more than one additional
  audio catch-up frame is selected per tick;
- with Preview metrics enabled, play a layered Timeline containing an opaque,
  unrotated video layer for 15 seconds at Full quality, then repeat the same
  section once to warm decoder and text caches;
  confirm one `playback/slow_frame` event at most per metrics interval, only
  when frames exceed the target-FPS budget. Check that schema `9` reports the interval
  slow-frame count, the worst timeline frame, total processing/decode/
  composition/payload times, compositor list/output initialization and layer
  setup/raster/blend/copy buckets, and no more than four costly layers with
  IDs, indices, source frames, kinds, decode paths, and per-layer timings. For
  each reported layer, check canvas/source dimensions, stride, transform values,
  raster path, and each full-frame-copy eligibility condition; confirm
  `full_copy_alpha_check_performed` is false when another condition rejects the
  copy.
  Check the `preview/performance_metrics` interval totals for composition
  frames, observed and active layers, lookup table builds, build time, exact
  lookup pixel count, active block count, and inclusive estimated block time.
  These totals must be present even if the interval has no slow-frame event;
  cached compositions do not add layer observations. For partially opaque,
  unrotated layers, check `blend_lookup_built`, lookup
  build time, exact `blend_lookup_pixel_count`, and the count and inclusive
  time of 16-row blocks that used the table. Treat the block time as an estimate
  that includes other raster work in those blocks and may include lazy table
  construction in the first active block; confirm that metrics remain
  aggregated and no event is emitted per frame.
  For forward-decoded video layers, check the decoder start and requested frames,
  discarded intermediate-frame count, total forward time, packet read/send,
  decoder receive, target pixel conversion, and residual time. Confirm that
  the measured substages do not exceed total forward time. Compare these worker
  timings with aggregate UI/GPU timings to distinguish decode, composition,
  and presentation delays. For composed-playback `frame_at` samples with a
  source-frame gap greater than eight, confirm that aggregate discarded-frame
  counts rise without a corresponding RGBA conversion for each intermediate
  frame. Compare raster/blend timings with the previous baseline using the same
  project and Full quality, first with cold caches and then with warmed caches;
  report the measured change without applying a hardware-independent threshold.
  Include a section with partially opaque full-frame video layers and compare
  its raster/blend time with the prior run; verify that fades and overlapping
  layers look unchanged, while the automated compositor test checks exact RGBA
  equality for the optimized blend path.
  Confirm no paths or frame
  contents are logged, the existing `preview/performance_metrics` schema
  is `7`, metrics-disabled playback collects no slow-frame diagnostics, and the
  project dirty state and playback output are unchanged;
- with Preview metrics enabled, verify one `playback/frame_delivery` event at
  most per metrics interval. Correlate the same trace ID from worker emission
  through mailbox, controller, window callback, Preview submission, and either
  GPU upload/draw/Qt `frameSwapped` or CPU paint. Confirm coalesced, stale,
  overwritten, invalid, failed, shutdown, and incomplete frames are distinguishable;
  incomplete samples identify their last stage, and completed/dropped traces
  are retired after aggregation. Verify that `frameSwapped` is treated as a Qt
  milestone rather than physical monitor scanout, storage is capped at 512
  traces and four examples per event, and no media paths or pixels are logged;
- with Preview metrics enabled, activate a media item and perform seeks in a
  composition with text and video layers; confirm `activation_events`,
  `playback_start_events`, `seek_requests`, and `seek_operations` distinguish
  requested and executed lifecycle work, `seek_to_presentation_*` is populated
  for composition seeks, and `first_frame_ms` is not interpreted as the
  playback-start latency;
- with Preview metrics enabled, exercise decode, seek, composition, and GPU
  failures; confirm their counters increase in the next aggregate sample while
  the detailed technical error remains in its normal error log entry;
- with Preview metrics enabled, verify `preview_backend` changes between
  `opengl` and `cpu_fallback` when GPU preview is disabled or fails, and verify
  unsupported `gpu_utilization_percent` and `gpu_memory_used_bytes` values are
  written as `N/A` rather than guessed;
- with Preview metrics enabled, verify source width/height/FPS/codec/container,
  preview dimensions, composition layer/text/transition counts, audio state,
  and active generation/clip context contain no media paths or frame data;
- with Preview metrics enabled, confirm every log entry contains numeric
  `process_id` and `thread_id` values plus a stable `process_instance_id`;
  confirm `playback/worker_ready` identifies `thread_role="playback_worker"`,
  `preview/performance_metrics` identifies `thread_role="ui_logger"`, and
  its `playback_worker_thread_id`, `playback_generation`, active track and
  clip indices, and playback frame index correlate with the active playback
  session; verify missing track or clip selections are recorded as `-1` and
  no media paths are added to performance samples;
- the application footer RAM indicator: confirm it is aligned to the right, uses
  the `RAM: <megabytes> MB` format, refreshes approximately once per
  second, reports only the Video Editor process, and does not affect playback,
  Timeline state, project dirty state, or Undo/Redo;
- clicking the application footer RAM indicator: confirm the non-modal `Memory
  Usage` window opens and can remain open during playback and editing; verify
  System Memory shows total, used, and available values, Video Editor shows
  Working Set and Private Usage, values refresh approximately once per second,
  failed metrics show `N/A`, and closing the window leaves project state
  unchanged;
- Transform Inspector sliders for Position X/Y, Scale, Rotation, and Opacity;
  confirm that the numeric fields remain editable, values stay within their
  property ranges, keyframe edits still target the current frame, and one
  slider drag creates one Undo/Redo entry;
- Inspector tabs: switch between `Inspector`, `Audio`, and `Effects`, close and
  reopen the application to confirm the last active tab is restored, and
  select clips without an automatic tab change; confirm the Effects controls
  are enabled for video/image clips and remain visible but disabled with
  guidance for audio, text, transitions, and no selection;
- Inspector scrolling: reduce the dock height until controls overflow in each
  Edit tab and in the Fusion Inspector; scroll to the final controls with the
  vertical bar and mouse wheel, then enlarge the dock until the bar is hidden;
  confirm scrolling does not alter project state or the dock size;
- Effects tab: add, adjust, reorder, disable, re-enable, and remove visual
  filters; confirm disabled rows are dimmed, parameters remain editable, each
  toggle participates in Undo/Redo, and Preview matches an export with the
  same enabled/disabled stack;
- Clip attribute paste: select a clip and use `Ctrl+C`, then select a different
  compatible clip and use `Ctrl+Shift+V`. Confirm compatible categories are
  checked by default, incompatible categories stay visible but disabled, and
  Apply transfers only checked groups. Cover effects (including clearing with
  an empty source stack), transform and animation, audio gain/mute, volume
  envelope, and text between matching clip types. Copy a linked video and
  confirm audio envelope is copied from/to its companion without changing the
  link. Compare shorter and longer destinations to confirm local keyframe frame
  offsets are preserved and the shortened curve keeps its sampled endpoint.
  Confirm paste is one Undo/Redo edit, copying does not dirty the project,
  position/duration/media/track/link are unchanged, Ctrl+C still copies selected
  text in an editable field, and Paste Attributes with no selected clip shows
  guidance with Apply disabled;
- Audio tab: confirm the vertical Clip and Track blocks expose volume and mute
  controls, edits update playback, and Undo/Redo restores both properties;
  confirm all four controls are disabled for text clips, gaps, and no
  selection, and that the Timeline no longer contains an audio-control row;
- project prompts, Save/Open behavior, dirty-state title, and failed-open
  preservation; reopening a project restores its timeline zoom, separate
  Video/Audio track heights, and starts at
  the beginning of the horizontal scroll;
- Open Media: inspect Image Files and confirm its extensions match the
  deployed Qt image readers plus WebP/TIFF when their FFmpeg fallback decoders
  are available; select multiple video and still-image files together, including
  an image without an extension or with a misleading extension. Confirm valid
  files are imported when another file fails, duplicate paths are ignored,
  dimensions and RGBA transparency are preserved, a one-frame GIF is accepted,
  a multi-frame image is rejected with a clear summary and no technical error
  log entry, and the summary names failed files. The maintainer confirmed
  static-image import, Preview, and save/reopen against the rebuilt Windows
  Release executable on 2026-10-07; one-frame and multi-frame edge cases have
  automated coverage;
  drag an image from list and block modes to the Timeline, confirm it creates
  a five-second static clip with no audio, plays the same frame across seeks,
  participates in snapping, trim, transforms, transitions, and save/reopen,
  and reopens as offline when its source is unavailable;
- confirm that timeline zoom changes the timeline only: preview dimensions,
  playback limits, frame rate, clip data, and Undo/Redo remain unchanged; at
  the highest levels, adjacent frames are visibly separated and the horizontal
  scrollbar remains usable for short and long projects;
- scroll the Timeline horizontally at normal and high zoom; confirm that the
  track names, clip counts, and active-track highlight remain fixed on the
  left, while the ruler and clips move; scroll vertically and confirm that the
  frozen header rows remain aligned with their tracks; verify selection,
  playhead, clip movement, snapping, and viewport media drops still work;
- hold Shift and scroll over the Timeline content and ruler at low, medium, and
  maximum row heights. In Together mode, confirm both current heights receive
  the same delta. In Independently by group mode, confirm only the group under
  the pointer changes, including an empty group, while the ruler and divider
  change neither height. Confirm both heights stay within 30–180 pixels, Video
  grows upward from the divider and Audio grows downward when each group fits,
  boundary anchors are preserved when possible, compact headers do not overlap,
  and the vertical scrollbar appears when needed;
- confirm new projects start with 70-pixel Video and Audio rows, version 23
  stores the separate values, version 22 shared `row_height` migrates to both
  groups, and projects without a row-height field migrate to 70 pixels;
- project autosave: with a dirty saved project, confirm that the default
  30-second timer creates snapshots in the sibling `<project>.autosave`
  directory without changing the `.csp` file, dirty indicator, or playback;
  repeat with an unsaved project and confirm snapshots use the application
  data recovery directory; verify Settings changes for enablement, 10–300
  second interval, and 5–20 snapshot retention;
- Settings > Autosave: confirm the current project's and unsaved-project
  snapshots appear with project/type/date/name information, the newest entry
  is selected, Refresh reloads the list, Delete Selected asks for confirmation,
  and Open Folder opens the containing recovery directory;
- Settings > Autosave recovery: with a dirty project, confirm Restore Selected
  asks for confirmation, leaves the main `.csp` untouched, loads the selected
  snapshot as dirty working data, closes Settings only after success, and
  retains the restored project's or session's snapshot set until successful
  Save/Save As or explicit Discard; a failed save or another process failure
  must leave the snapshot recoverable;
- recovery: leave a newer snapshot, restart the editor, and confirm the
  dialog lists snapshots by date; Restore opens dirty working data without
  replacing the original `.csp`, Ignore leaves the snapshots available, and
  Delete removes only the selected snapshot; malformed snapshots must be
  ignored and logged without blocking project open;
- confirm that Ctrl + scroll still changes only horizontal zoom and normal
  scrolling still moves the scroll area;
- GPU preview, CPU fallback, grayscale, aspect-ratio preservation, and logs;
  with metrics enabled, confirm CPU paint and Qt frame-swap markers appear only
  on their respective Preview backends and disabling the preference leaves no
  retained delivery traces;
- GPU playback frame handoff: with metrics enabled, confirm normal GPU playback
  does not repeatedly update the hidden CPU surface, Preview submission does
  not retain stale frames after clear, and the shared frame handoff preserves
  the same visual output; repeat with `CREATIVE_SUITE_DISABLE_GPU_PREVIEW=1`
  to confirm the lazy CPU fallback, grayscale, and invalid-frame behavior.
- playback pacing: run a video with and without audio, then add a text layer
  and repeat; confirm static text reuses its prepared alpha-coverage geometry,
  animated text position/scale/rotation keeps the normal compositor behavior,
  the Preview remains responsive and follows the newest target frame while
  static text overlays the video, audio stays
  synchronized when available, intermediate frames are skipped only when the
  worker is late, `decode_discarded_frames` increases without a matching rise
  in RGBA pixel conversions during catch-up,
  `pacing_coalesced_frames` identifies UI pressure, and `overwritten_frames`
  is not confused with mailbox coalescing. Verify seek,
  Previous Frame, Next Frame, Blade Tool, selection, playback completion, and
  project dirty state remain unchanged.
- Timeline audio mix: place two videos with distinct embedded audio on
  overlapping tracks, with one video visually covered. Confirm both audio
  sources are audible in Preview; adjust each clip and track gain/mute and
  confirm only the affected source changes. Seek across gaps and cuts, test a
  trimmed clip with a source frame rate different from the Timeline, and
  confirm Preview and exported audio follow the same sample scheduling. For a
  visual Cross Dissolve, confirm embedded video audio continues until the
  original cut and incoming embedded audio starts at that cut from the source
  position corresponding to local Timeline frame D; this visual transition
  leaves embedded audio at a hard cut. Repeat with
  `CREATIVE_SUITE_DISABLE_AUDIO_OUTPUT=1` and confirm video playback remains
  available; the deterministic mixer test validates sample output without
  requiring a device. Add a video with audio and confirm a synchronized Audio
  companion appears on a compatible `Audio N` track; add a silent video and
  confirm it creates no audio lane. Move, trim, split, and delete each linked
  side and confirm the pair stays synchronized, including Undo/Redo. Use the
  clip context menu to unlink; then move and remove the Audio clip separately
  and confirm its removal does not restore audio from the video clip. Import a
  WAV or another supported audio-only file and
  drag it to a video track; confirm a new `Audio N` track appears at the end.
  Drop another audio clip on that Audio track and confirm it is reused; verify
  a visual clip cannot be dropped there and two clips cannot overlap within
  that track, while clips on separate Audio tracks can overlap. Split, trim,
  move, delete, change gain/mute, and Undo/Redo an audio clip; save and reopen
  the project and confirm the source offset and Timeline placement persist.
  Open a v1–v13 project with an online video that has audio and confirm one
  companion is generated while the project remains clean; save/reopen and
  confirm it is not duplicated. Repeat with offline media, restore the source,
  and confirm the pending companion is created once. Select the Audio companion
  and confirm its waveform appears after background decoding. In
  `Settings > Timeline`, switch between Mono and Stereo and confirm the view
  changes immediately without dirtying the project. Verify a stereo source has
  L above R, a mono source remains centered in either mode, and the global
  choice remains selected after restarting the editor. Trim or split a clip
  and confirm both channel views follow the source in-point. Add an audio-only
  clip and confirm it uses the same waveform presentation. Select the Audio
  companion and confirm the Inspector's clip
  and track gain and mute controls update the correct source. Save/reopen and
  confirm those values persist. Mix independent audio with embedded video
  audio in Preview and export, confirming the video audio
  is audible only once and companion gain/mute affects that source. When
  the audio is longer than visual content, confirm the output reaches the
  audio end with black frames; disable export audio and confirm the output has
  no audio stream. Confirm waveforms and the selected envelope tool are
  transient UI state and do not dirty the project on their own. Select the
  Volume Tool and click an imported audio clip: confirm the first point creates
  a flat 100% edge-to-edge curve. Drag an interior point to create a fade from
  0% to 100%, add an intermediate point, and verify right-click removes it;
  reset each edge point to 100%. Split and trim the audio clip and confirm the
  curve remains continuous at the new edges. Undo/Redo once and confirm one
  point drag is one history action. Repeat on a video's linked Audio companion,
  save/reopen, and confirm the curve persists and Preview/export apply the same
  gain. For an Audio Crossfade, first unlink any video companions. Place two
  independent audio clips consecutively on one Audio track, right-click their
  cut, and add Audio Crossfade. Confirm the default 15-frame overlap is drawn
  on the incoming clip, the Inspector exposes its duration, and later clips on
  that track ripple left. Change the duration and verify the overlap and ripple
  update; play through it and compare Preview with an export while varying
  endpoint clip/track gain, mute, and volume automation. Undo/Redo the duration
  edit, remove the transition, and confirm the original sequence timing is
  restored. Confirm a linked clip or unrelated overlap is rejected, and save a
  v16 project then reopen it with the crossfade intact. Recording, track
  automation, advanced mixing, and audio-only file export remain deferred.
- composed global clock with text: use a Timeline with a 491-frame background
  clip and a 150-frame text clip beginning at frame 294. Confirm the active
  layer can switch to text and back while playback continues in the composition's
  global frame domain; the background keeps advancing during and after the text,
  playback ends only at the composition end, and no burst of stale catch-up
  frames appears. The automated worker regression uses a deterministic synthetic
  background and accelerated Timeline rate to cover the same boundaries.
- composed video activation: play a video clip whose decoder session was prepared
  by the Timeline composition, then continue into another prepared video clip.
  Confirm playback completes both activations without a “Playback session is
  not available” error and the Preview keeps showing composed frames.
- absolute-deadline pacing: run a continuous 24 fps and 25 fps playback for at
  least 30 seconds, with Preview performance metrics enabled. Confirm that
  normal playback does not show a periodic frame-loss pattern, that the
  effective frame rate stays close to the source rate with and without audio,
  and that `pacing_lag` increases only during real worker delays. With audio
  enabled, confirm the worker does not collapse to a lower cadence when the
  audio-selected target is ahead. Introduce a temporary decode or composition
  delay and confirm that catch-up skips due intermediate frames, then remove
  the delay and confirm playback resumes without accumulating timer drift or
  changing Timeline, project, GPU, or Undo/Redo state.

Record a manual result in the task or commit description when a milestone
changes one of these behaviors.

## Rules for adding coverage

- Add a deterministic CTest case when a behavior can be exercised without a
  real window or external service.
- Keep intentional user outcomes out of error-log assertions; test that
  unexpected technical failures are logged with actionable context.
- Keep tests independent, use temporary files, and do not depend on private
  media or machine-specific paths.
- Update this matrix when a new subsystem, user-facing rule, or keyboard
  shortcut is introduced.

## Multi-clip Paste Attributes manual check

Select a source clip and press `Ctrl+C`. In the Selection tool, Ctrl+click
several destinations of different types; confirm the last added clip is
highlighted as primary. Open `Edit > Paste Attributes` with `Ctrl+Shift+V` and
check that each category shows its compatible destination count, categories
with at least one compatible clip start checked, and categories with no
compatible clips are disabled. Apply a category and confirm it changes only
compatible destinations. Use Undo once to restore all destinations, then Redo
to reapply them. A normal click should collapse selection to one clip; a gap
click should clear it. Start an individual edit and confirm only the primary
remains selected. Confirm text fields still use normal `Ctrl+C` copy.

## Ripple Delete manual check

In the Timeline, select a clip with following clips on its track and press
`Shift+Delete` or choose `Edit > Ripple Delete Selected Clip`. Confirm the
selected clip is removed, later clips on that track move left, and clips on
other tracks stay fixed. Repeat with a linked video/audio pair and confirm its
companion and the companions of shifted clips remain synchronized. Create a
blocker on one companion's track so Ripple Delete stops at it; confirm the
blocker remains intact, the movement stops at the nearest valid frame, and the
remaining gap stays open. Use Undo and Redo once each to restore and reapply the
whole operation. Finally, use ordinary `Delete` and confirm it leaves the
following clips in place, and focus an editable text field to confirm
`Shift+Delete` cuts text instead of removing a Timeline clip. Check the
customized shortcut in `Settings > Shortcuts` and reset it to `Shift+Delete`.

## Operating system file-drop manual check

From Windows File Explorer, drag a video, an audio file, and an image into the
Media list. Confirm the drag is accepted and each file appears under the
selected bin. With All Media selected, drop onto a media row or empty list area
and confirm the file goes to Unsorted without a stale-bin warning. Select a
different bin and drop another file directly onto that bin; confirm it is
assigned there. Drag two or more files onto a compatible
Timeline track and confirm the drag is accepted, import runs without blocking
the editor, clips appear in the original order from the drop frame, and videos
with sound receive linked Audio companions. Drop a batch that would collide
with existing content or has an incompatible media type; confirm no part of
that batch appears in the Timeline while successful imports remain in the
Media Browser. Undo and Redo should remove and restore a valid batch in one
step. Try dropping a folder or a remote URL and confirm it is rejected.

## Experimental GPU timeline checklist

Follow [GPU_COMPOSITION_RESULTS.md](../gpu/GPU_COMPOSITION_RESULTS.md#reproducible-manual-checklist)
for opt-in persistence, paused/live toggle, rapid navigation, quality, physical
audio synchronization, linked masked PNG refresh, CPU fallback/retry, shutdown,
and independence from presentation disabling. Native Windows automation is
recorded separately from pending human checks and macOS/Linux acceptance.

### Direct texture stage 2 checks

- Shared `creative-suite-composition-opengl`: CPU/RGBA/direct parity, exact alpha
  and geometry with RGB tolerance 2, producer/consumer fences, cross-thread returns,
  leases surviving worker teardown, three targets, 64 MiB including retired
  compositors, release of unused retiring slots while one lease remains displayed,
  Busy, foreign sessions, missing sharing, cancellation and resize.
- `creative-suite-main-editor-gpu-timeline`: direct cache identity, text/keyframes,
  transitions, all qualities, retained readback, paused latest-request retry,
  presentation-disable RGBA fallback, consumer-fence failure latching and masked
  PNG producer/consumer refresh.
- `creative-suite-main-editor-opengl-preview`: real sharing required on a valid
  native context; bottom-left orientation, padding, linear viewing, grayscale,
  resize/letterboxing, stale epochs, retained-frame recovery, context cleanup
  direct fence failure followed by RGBA recovery and preference-cycle retry,
  and zero output readback/viewer uploads for normal direct frames.
- Controller/worker/metrics boundaries preserve RGBA entry points, one-slot
  coalescing, generation/epoch rejection, settings/live toggles and project state.
- Run focused/shared tests in Debug and Release and the complete Release suite.
  Native context skips are not driver acceptance. For physical audio, rapid seeks,
  resizing, toggles, linked PNG refresh and close with pending resources on each
  platform, follow [the manual checklist](../gpu/GPU_COMPOSITION_RESULTS.md#reproducible-manual-checklist).


## Experimental GPU export checklist

The default-off Render > Video checkbox captures the choice per queue item;
preview settings remain independent. Automated evidence includes injected faults,
fallback/retry, close/cancel, all-outcome summaries, mixed queue items and native
CPU/GPU pre-encoding comparisons through UHD/portrait 4K. Shared direct delivery
also exercises the expanded lookup buffers. The native target requires actual GPU
work when a context is available; a skip is not driver acceptance.

Follow [GPU_EXPORT_RESULTS.md](../gpu/GPU_EXPORT_RESULTS.md#manual-acceptance-checklist)
for session/snapshot/accessibility, output/audio, PNG producer/consumer, fallback,
shutdown and platform checks. It records measured results separately from pending
human acceptance. Export metrics use schema 2; preview schemas are now 9/4
with additive native video import/conversion counters.

## Motion Studio linked-composition manual check

Use a disposable Video Editor project and a video source with audio. Place the
video clip away from frame zero, trim its source-in, shorten its Timeline
duration, and keep its original audio companion. Right-click the video clip and
create a Motion composition. Choose a container, compatible codec, and quality
profile. In Motion Studio, confirm the video layer starts from the selected
source frame. Save the composition and confirm a linked render is published.
In the Video Editor, confirm the same clip updates while its Timeline position,
duration, source identity, and original audio remain intact. The clip must stay
trimmed if the render is longer; extend it in the Video Editor and confirm the
newly published tail becomes visible.

Change the Motion composition, leave it unsaved, and confirm the Video Editor
does not update. Save, then repeat for several revisions and confirm each
successful render refreshes the linked clip and its Preview/cache. Reopen the
Video Editor project and confirm the link and render profile persist. Cancel a
publication and trigger a codec/export failure; in both cases confirm the
previous render remains usable and Motion Studio reports publication pending.

From the Media Pool, create linked compositions from one image and one video.
Confirm the original media items remain available and unchanged, the linked
renders appear as new Video items, and an image layer defaults to a five-second
duration.
Save a revision and confirm only the linked Media Pool output refreshes. Reopen
the project and confirm both links persist. Use Motion Studio **Save As**, edit
and save the copy, and confirm it no longer publishes to the original Video
Editor link.

For recovery, temporarily move or remove a linked render and confirm the
Video Editor falls back to the source when it is available and reports a
repair path. Restore the render and confirm refresh resumes. Move the `.motion`
document and render out of reach, then restore them and reopen the linked item
to repair the path. Also test when the original source is missing; when both
source and render are missing, the Video Editor should explain that the link
needs repair. Open the same `.motion` file in two Motion Studio sessions, save
from one, and confirm the stale session cannot overwrite the newer revision.
Repeat the handoff, save/reopen, and failure checks with paths containing
spaces and non-ASCII characters.

## Fusion node graph

Windows Release evidence (2026-10-07): the canonical Video Editor executable
was built at `build/apps/video-editor/Release/creative-suite-video-editor.exe`.
The five focused CTest targets below passed.

Automated coverage includes `creative-suite-main-editor-node-graph` for graph
validation, cycle rejection, Transform/Color and all four effect evaluations,
animated Transform and repeated Brightness nodes, effect bypass and chaining,
alpha preservation, Merge alpha, and transparent missing input frames;
`creative-suite-main-editor-project` for v22 animated-curve round-trip and v20/
v21 graph compatibility; the Timeline model for keyframe split, trim, and frame-
rate conversion; the Timeline command-service case for graph Undo/Redo; and
`creative-suite-main-editor-fusion-workspace` for effect drops, animated
Inspector diamonds, clip-local values, key insertion/removal, playback pause,
and cycle rejection. `creative-suite-main-editor-render-export` compares
Preview and offline Render pixels at the first and last frames of an animated
Brightness graph within the encoder's loss tolerance. Both paths use the same
Fusion node evaluator before the Color correction graph and clip transform.

Effect-node verification (2026-10-07): the five focused CTest entries for the
node graph, project persistence, Fusion workspace, Timeline command history,
and Preview/Render passed. The canonical Release executable was relinked at
`build/apps/video-editor/Release/creative-suite-video-editor.exe`; MSBuild then
reported a `windeployqt` post-build error because its `qtpaths` subprocess
returned `3221225794`. The executable and its existing Qt, platform-plugin,
and FFmpeg runtime files are present at the canonical path. Manual drag,
Preview, save/reopen, and Undo/Redo acceptance remains pending below.

Open-in-Fusion context-menu verification (2026-10-07): the canonical Release
Video Editor and the `creative-suite-main-editor-main-window` and
`creative-suite-main-editor-timeline-widget` test targets were built; both
focused CTest entries passed. Manual confirmation in the running application
remains pending below.

Fusion wire interaction verification (2026-10-07): the canonical Release Video
Editor and the `creative-suite-main-editor-fusion-workspace` and
`creative-suite-main-editor-main-window` test targets were built; both focused
CTest entries passed. Manual confirmation in the running application remains
pending below.

Disconnected graph persistence, transparent evaluation, cable dragging, and
workspace edits passed the focused project, node-graph, Fusion workspace, and
Timeline command-service CTest entries on 2026-10-07. Manual confirmation in
the running application remains pending below.

Live Fusion wire feedback verification (2026-10-22): the focused
`creative-suite-main-editor-fusion-workspace` CTest passed with coverage for
connected wires and hit targets following either moved endpoint, pointer-
following new-connection and rewire previews, and canceled drops leaving the
graph unchanged. Manual Release acceptance remains pending below.

Fusion grid snap and wire style verification (2026-10-22): the focused
`creative-suite-main-editor-fusion-workspace` CTest passed with coverage for
background-only context menu actions, persisted global settings, straight and
curved paths, obstacle-avoiding grid routes, hidden-grid snapping, live node
movement, and snapped catalog/effect node insertion. Manual Release acceptance
remains pending below.

Fusion grid settings verification (2026-10-08): the focused
`creative-suite-main-editor-fusion-workspace` CTest passed with coverage for
grid drawing, Lines/Dots styles, visibility, spacing and intensity adjustments,
preference restoration and invalid-value normalization, graph-history isolation,
and node interactions with the grid enabled. The canonical Release executable
linked at `build/apps/video-editor/Release/creative-suite-video-editor.exe`;
the subsequent `windeployqt` step failed while querying `qtpaths` (return code
`3221225794`). Visual confirmation in the running application remains pending.

Manual check: right-click a video or image clip in the Timeline and choose
**Open in Fusion**. Confirm Fusion opens with that clip selected and its nodes
visible. Connect nodes by dragging an output port to an input port; disconnect
by dragging a connected cable or input port onto empty canvas space. Confirm the
Inspector shows the selected node's parameters instead of connection dropdowns.
For a video with linked audio, confirm **Open in Fusion** and
**Unlink Audio** are both available; for its audio companion, confirm only
**Unlink Audio** is available. Confirm an image clip still offers **Edit Clip
Image in Image Editor**. Check that the pass-through graph matches the Edit
Preview. Add Transform and Color nodes, connect them,
change parameters in the Inspector, and confirm the Preview changes. Drag each
of Grayscale, Brightness, Contrast, and Saturation from the Effects panel and
the Functions window onto empty canvas and onto a cable. Confirm that a
Functions drag keeps the picker open while dragging, closes it after a
successful node drop, and leaves it open when the drag is canceled or rejected.
Confirm that a blank-canvas drop stays disconnected and a cable drop inserts
the node between its endpoints. Select
the effect nodes and confirm the Inspector shows Enabled and the effect's
existing parameter controls. Toggle Enabled, adjust values, and confirm the
Preview changes. Confirm Text creates a disconnected Text node; transitions,
Edit-only generators, and Audio Gain are unavailable and rejected by the graph. Add a Merge, connect the selected clip as background and a Media Pool image as
foreground, and confirm transparent pixels reveal the background. Add a
Media Pool video input and confirm it starts at the selected clip's local
frame zero and becomes transparent at its end. Export the same frame and
compare it with Preview. Animate Transform scale and Brightness amount with the
Inspector diamonds, edit a keyed value, move the playhead across both keys, and
confirm the displayed values update. Play the clip and confirm both parameters
change in the Viewer. Save/reopen the v22 `.csp`, then Undo and Redo keyframe,
effect-node, insertion, and parameter edits; confirm v20 graphs retain their
static nodes without effect nodes and v21 graphs retain their static effect
nodes without animation. Split and trim an animated clip and change the project
frame rate; confirm node keyframes remain aligned with the source moments. Also
Undo and Redo other graph edits;
confirm connections and parameters persist and the clip's Timeline position,
duration, audio, effect stack, and transform/keyframes remain intact.
Click **Grid** and confirm **Grid Settings** opens. Toggle the grid, switch
between Lines and Dots, and adjust spacing and intensity; verify each change is
visible immediately, remains behind nodes and cables, and does not dirty the
project or add a graph-history entry. Close and reopen the application and
confirm the selected grid preferences are restored.

Manual live-wire check: move the source and destination of a connected wire
and confirm its visible stroke and clickable area remain attached to the ports
throughout the drag. Release, then Undo and Redo; the wire should stay aligned.
Drag a new output connection toward empty canvas and confirm its dashed preview
follows the cursor and disappears on release without changing the graph. Drag a
connected input toward a compatible output and confirm the preview follows the
pointer, then release and verify the solid wire connects the chosen source and
still follows either node when moved. Manual Release acceptance is pending.

Manual grid snap and routed-wire check: right-click an empty area of the Fusion
canvas and switch between Straight and Curved; toggle Snap to grid, restart, and
confirm both preferences persist. Move nodes and add catalog/effect nodes with
snap enabled, including while the visual grid is hidden; confirm each node's
top-left corner aligns with a grid intersection and node moves undo/redo once.
Connect and rewire around an intervening node in both styles, checking that
completed paths avoid node bodies and previews follow the cursor. Confirm the
same settings apply to all wires and do not dirty the project. Manual Release
acceptance is pending.

Per-node Viewer preview: automated coverage exercises target-node evaluation
for Input, Transform, Color, Merge, effect, and Output nodes; disconnected nodes
render transparent output at the selected clip's dimensions, and downstream
nodes do not affect an intermediate preview. The Playback Worker test confirms
the target output is isolated from other Timeline tracks, clip effects, and
Timeline transforms. Its reference-video case confirms the Viewer follows
selected-clip source time and clamps beyond the clip's last frame. The Playback
Controller test confirms changing or clearing the temporary
target does not mark the project dirty and restores normal composition. The
MainWindow integration test covers pausing and seeking to the selected clip's
start when Fusion opens. Manual check in the Release build: confirm Output is
active on entry; click `VIEW` on Input, an effect, Merge, and Output; confirm
the Inspector selection stays unchanged and the image follows playback. Leave
Fusion and confirm the normal multi-track Timeline preview returns. Reopen
Fusion, remove the selected preview node or clip, and confirm the Viewer falls
back to Output when a visual clip remains selected.

Per-node preview verification (2026-10-07): all seven focused CTest entries for
MainWindow, Playback Worker (including reference-video time mapping), Playback
Controller, node graph evaluation, workspace switching, and Fusion workspace
passed. The Release app target linked at
`build/apps/video-editor/Release/creative-suite-video-editor.exe` (last
modified 2026-10-07 23:40:59). MSBuild returned an error afterward because
`windeployqt` could not query `qtpaths` (exit code `3221225794`); manual
confirmation in the running Release application remains pending.

Fusion preview ownership verification (2026-10-08): the Fusion workspace,
workspace page switch, MainWindow, Playback Controller, Timeline command
service, project, node graph, and Preview/Render CTest entries all passed.
Coverage confirms that Fusion requests its current node target and clip-start
activation on entry, updates the target when the selected clip or preview node
changes, falls back to Output after the viewed node is removed, and clears the
temporary target on exit. Graph changes continue through the existing Edit
history and project services. The canonical Release app and Qt runtime
deployment completed; `build/apps/video-editor/Release/creative-suite-video-editor.exe`
was last modified 2026-10-08 12:26:48 (2,442,240 bytes). Manual confirmation
of node previews during playback and restoration of the normal Timeline
composition remains pending. The repository-wide Release CTest run passed 96
of 98 entries; the two repeated failures were unrelated Image Editor tests:
`creative-suite-image-editor-masks` (mask document version expectation) and
`creative-suite-image-editor-ui` (paint-control compact-layout expectation).
No Image Editor files were changed for this Video Editor work.

Fusion node animation verification (2026-10-08): the animation, project,
Timeline, node-graph, Fusion workspace, and Preview/Render CTest entries all
passed. Coverage includes scalar interpolation and editing, Transform and
Brightness node evaluation, clip split/trim/frame-rate conversion, v22
round-trip with v20/v21 compatibility, Inspector diamonds and playhead updates,
and Preview/Render pixel parity at matching Timeline frames. The canonical
Release build and Qt runtime deployment completed successfully on 2026-10-08.
The executable at `build/apps/video-editor/Release/creative-suite-video-editor.exe`
was last modified 2026-10-08 00:24:26 and launched successfully. An initial
restricted build attempt could not start `qtpaths` from `windeployqt`; rerunning
the build outside that process restriction completed the deployment. Manual
animated playback, save/reopen, Undo/Redo, and Timeline conversion checks
remain pending.

Effects-to-Fusion drag verification (2026-10-08): the Effects panel,
Functions-window, and Fusion-workspace CTest entries passed. Functions exposes
the same copy-only effect MIME payload as Effects for Grayscale, Brightness,
Contrast, and Saturation. Automated checks cover window deactivation during a
drag, keeping the picker open after a canceled/rejected drag, closing after an
accepted drop, and the canvas accepting a drop only when graph creation
succeeds. The canonical Release build and Qt runtime deployment completed;
`build/apps/video-editor/Release/creative-suite-video-editor.exe` was last
modified 2026-10-08 09:38:16. Manual dragging from both panels onto empty canvas
and cables, plus confirming the existing Add/Enter Timeline behavior, remains
pending.

Workspace modularization documentation closeout (2026-10-08): `UI.md`,
`REPOSITORY_STRUCTURE.md`, `SHORTCUTS.md`, the roadmap, and this regression
index were checked against the current Edit, Fusion (including
`workspaces/fusion/nodes/`), Render, shared rendering, and workspace-host
structure. The source and CMake no longer reference the superseded workspace
paths. `git diff --check` completed without whitespace errors. The nine focused
Release CTest entries for MainWindow, workspace switching, Fusion, node graph,
Timeline, project persistence, playback-worker errors/reference mapping, and
Render export passed. The canonical Video Editor Release build completed at
`build/apps/video-editor/Release/creative-suite-video-editor.exe`, last
modified 2026-10-08 13:48:33 (2,441,216 bytes). Manual menu and shortcut checks,
Edit command/focus checks, Fusion preview/restoration, and Render queue
switching/cancel/shutdown checks remain pending; automated coverage does not
mark those manual checks as complete.

The native video-pipeline executable also accepts `--native-hevc`, `--benchmark`
(30 full-resolution frames, three tracks, 1080p/1440p/4K, same NVENC codec for
CPU/native comparisons), and `--stress 900` (15-minute paced offscreen preview).
All require actual hardware, native transfers, and no fallback. See
[the pipeline acceptance record](../gpu/GPU_PIPELINE.md) for the additional explicit
hardware-encoder probe and pending native platform/physical timing gates.

Hardware-decode controls are covered by `settings_dialog_test.cpp` (default,
live signal after persistence, reopen, disable), `main_window_integration_test.cpp`
(startup application), `workspace_page_switch_test.cpp` (Render default and
checkbox-to-job snapshot), and `render_queue_model_test.cpp` (independent job
choices). Native integration covers unknown progress-callback exception cleanup
and absent-context recovery through RGBA while preserving the selected NVENC codec.
It also injects final composition failure after a completed GPU Fusion graph.
Preview invalidates the graph lease before recovery and compares the same frame
with CPU. Export reevaluates original sources without graph readback, compares
all encoded frames with the CPU reference, and verifies that technical failure
latches CPU for the remaining item.
The same native preview fixture compares Full/Half/Quarter output through live
quality changes, including rerendering a cached timeline position.
An injected lost native transfer during Fusion CPU recovery requires the original
input session to reopen software decoding at the same index, with one diagnosed
recovery and a graph result matching the software reference.
The Media Browser list-widget target links the shared media library and deploys
its FFmpeg runtime because `main_window_support.cpp` checks decoder availability
for still-image import patterns. This keeps its standalone compile/runtime gate
consistent with the application dependency boundary.
The legacy MainWindow layout fixture serializes fresh named docks in a plain
QMainWindow, then tests migration in the real editor. This avoids moving the real
Preview through Qt's pending dock animation while retaining the v8 state contract.
The Timeline constructor with separate video/audio row heights requires all
eight arguments, preserving the original five-argument fixed-duration overload.
The existing geometry round-trip test protects that overload from treating a
fixed duration as a zoom factor.
The native export comparison uses the global share context and copies a foreign
Fusion lease into its own compositor session before an explicit oracle readback.
Those verification transfers do not qualify the no-readback native pipeline;
the separate hardware video-pipeline target enforces that contract directly.

On 2026-10-10, the final canonical Windows Release build passed all 101
registered CTest entries in 118.19 seconds, including the shared libraries and
their Video Editor, Image Editor, Motion Studio, and Hub consumers. Explicit
H.264 and HEVC native pipeline checks also passed after the final relink.
Native encoder, performance, prolonged preview, and pending physical/platform
acceptance are recorded separately in [GPU_PIPELINE.md](../gpu/GPU_PIPELINE.md).

## Selectable OpenGL/Vulkan renderer

Automated coverage: `creative-suite-main-editor-renderer-selection`,
`creative-suite-main-editor-settings-dialog`, `creative-suite-composition-vulkan`,
`creative-suite-main-editor-vulkan-preview`, `creative-suite-main-editor-vulkan-timeline`
and `creative-suite-main-editor-vulkan-export`. Native commands use `--require-gpu`;
skips are not native approval. Scope, command-line recovery and the manual
startup/playback/Fusion/export/dock/display checklist are documented in
[Vulkan Renderer](../gpu/VULKAN_RENDERER.md). Native platform and manual acceptance
remain separately recorded; run existing OpenGL and affected producer/consumer
regressions after shared interface changes.
The [Windows evidence and benchmark tables](../performance/VULKAN_RESULTS_WINDOWS_2026-10-15.md)
record the selected 38-test run without skips and distinguish automated coverage
from pending manual, driver-loss and other-platform acceptance.

### Asynchronous Vulkan execution

The native shared Vulkan test covers explicit batch submission, two FIFO tickets,
wrong-order/repeated collection, cancelled collection, retained resources,
single-slot staging, and injected collection failure. The Vulkan export suite
also exercises the production FIFO with ordered pixel callbacks/encoded colors,
one/zero staging slots, mid-job pressure draining two pending frames before
reducing to one, CPU reconstruction after collection failure, audio output,
and cancellation preserving an existing destination. Run the existing native
preview/timeline/Fusion suites and affected OpenGL/Motion/Image consumers after
changing this shared boundary. Graphics skips do not satisfy native acceptance.


### Vulkan preview pacing and per-frame receipts

Automated coverage present: `creative-suite-composition-vulkan` checks unavailable
acquisition ten times without empty submissions, recovery, receipt stability after
context reuse/window retirement, weak device lifetime and completion independent
of unrelated pending/recording work. `creative-suite-main-editor-preview-performance-metrics`
checks appended stage IDs, nonterminal queued traces, once-only completion and
retirement across snapshots, while preserving OpenGL traces.
`creative-suite-main-editor-vulkan-preview` exercises the production scheduler's
latest-frame replacement, one in-flight slot, stale epochs, visual invalidation,
suspend/resume and retry cancellation; native checks cover repeated UpdateRequest
without resubmission, unchanged/changed grayscale, resize, generation changes,
workspace animation, hidden/exposed resumption, closing before the completion
timer fires, and two Viewers fed during a real two-slot software export.
Native commands require `--require-gpu`, installed Khronos layers and
`CREATIVE_SUITE_VULKAN_VALIDATION=1; VK_LAYER_VALIDATE_SYNC=1`.

Manual check documented / pending validation: run a layered project with synchronized
audio, seek rapidly at Full/Half/Quarter, view Fusion nodes concurrently with
software/NVENC export, minimize/restore, change monitor DPR, switch workspaces,
then close while processing. Verify the latest generation, correct grayscale,
borders/orientation, snapshots, no growing queue, preserved destination and logs.
Repeat on Linux/macOS natively before accepting those platforms; automated Windows
synthetic delivery does not replace paced audiovisual or driver-loss acceptance.
[Current native/performance evidence](../performance/VULKAN_PREVIEW_PACING_WINDOWS_2026-10-16.md)
records results and pending scope separately.

## Reduced-memory native 4K prototype

Automated coverage present: `prototypes/vulkan-nvenc/decoded_pipeline.inc` and its
CTest registrations `creative-suite-vulkan-decoded-pipeline` /
`creative-suite-vulkan-decoded-4k` cover direct and forced legacy conversion,
FIFO/retained images, saturation/one-flight reduction, failures and cancellation.
The dedicated 4K matrix requires H.264/HEVC D3D11VA input and H.264/HEVC NVENC output,
pre-encoder RGB tolerance 2/exact alpha, lossy tolerance 12, count/ordered PTS and
preservation of an existing destination. Run with `--require-native` and
synchronization validation; skipped tests do not approve a device.
`libs/tests/vulkan_composition_test.cpp` checks memory-class reconciliation,
empty canvas and first-layer effects after deferred canvas allocation. Existing
native-output qualification, two Viewers, OpenGL/video/color, media, Motion and
Image shared-consumer regressions remain required, plus a no-Vulkan build.
See [4K evidence](../performance/VULKAN_DECODE_4K_WINDOWS_2026-10-17.md) for execution
results, separate decoder accounting, benchmark commands and pending platforms.

`creative-suite-isolated-timeout` configures and executes isolated default/custom
wrappers, verifies 120/300 s forwarding and rejects zero/noninteger timeouts. This
protects the 4K matrix from a shorter inner-process timeout.

The decoded self-test also injects host metadata allocation failure for images,
transfers and both imported bridges, asserting exact reservation restoration and
continued device validity. GPU fault/retirement tests remain separate.

## Shared affine compositor regression boundary

Video defaults retain uniform geometry. Shared CPU/OpenGL/Vulkan composition tests cover the optional Motion affine contract; Video transform/text/Fusion/GPU timeline and render-export regressions protect the unaffected default. No new Video UI or schema is introduced.

The selected consumer and shared gates passed in the 2026-10-17 Release run;
see [Scale boundary evidence](../../motion-editor/features/SCALE_AXES.md#automated-windows-evidence--2026-10-17).

## Shared static blend-mode maintenance

Motion's additive shared layer mode defaults to Normal for Video. Run shared
composition/OpenGL/Vulkan plus Video composition, effect/mask, preview/export and
interchange regressions. No Video UI, project-format or image-operation semantics
change. Native GPU success must be distinguished from unsupported/skipped/fallback
results. See [shared contract](../../CROSS_APPLICATION_COMPATIBILITY.md#shared-static-blend-mode-composition).

## Shared Track Matte maintenance

Shared CPU/OpenGL gain an additive alpha/luma image operation for Motion;
Vulkan refuses it explicitly. This application gains no matte UI or persisted
fields. Its existing composition/raster, masks, preview/UI and export gates
protect unchanged operations and defaults. See [contracts and pending acceptance](../../motion-editor/features/TRACK_MATTES.md).

## Drop Shadow contract maintenance

Motion Drop Shadow extends shared CPU effects/GPU image operations only. Video adds no selector or persisted field. Shared composition/OpenGL/Vulkan, blur/mask/composition interchange, Fusion mask/composition, preview/OpenGL preview and render/export regressions protect existing behavior. Native UI/platform acceptance remains separate.


## Image transparent blend composition maintenance

Image v19 reuses shared CPU blend math and adds default-Normal OpenGL raster
layer/group fields. Video keeps opaque output, native schemas and PNG refresh
contracts. Shared composition/OpenGL/Vulkan, main-window/application-media,
workspace-page-switch, transform/text compositor, GPU timeline and render/GPU
export gates protect this boundary. Image producer blend UI tests compare its
published PNG with the reference rendering. See [contract and execution evidence](../../image-editor/features/BLEND_MODES.md).
Native cross-application visual acceptance remains pending.


## Shared Gradient Map maintenance

Shared effects/composition/OpenGL/Vulkan and main-window, application-media, workspace switching, transform/text, GPU timeline and CPU/GPU export regressions protect opaque output and existing PNG refresh contracts. No Video adjustment selector or schema is added. See [producer contract](../../image-editor/features/GRADIENT_MAP.md).

## Brightness/Contrast shared maintenance

Image v21 does not change the linked PNG consumer. Shared color-adjustment RGB
math is reused without changing Video effect semantics. Run effects/composition,
linked-image/main-window, GPU timeline, transform/text and render/export gates.
[Image contract](../../image-editor/features/BRIGHTNESS_CONTRAST.md).

## Image v22 exposure publication

`creative-suite-main-editor-linked-image` runs the existing linked refresh scenario
independently of the full main-window suite. When Image is enabled it publishes
an actual v22 document with canvas resize, raster mask and +1-stop linear exposure;
Video verifies the new encoded RGB values, alpha, stale-revision rejection and
clip-variant isolation. The full main-window suite reuses the same scenario.
See [Image delivery evidence](../../image-editor/features/EXPOSURE_OFFSET_GAMMA.md).

## Image v23 Hue/Saturation publication

The focused `creative-suite-main-editor-linked-image` gate and full main-window
scenario now use an actual Image v23 producer with raster mask, resized canvas,
+1 stop exposure and +120° hue. Expected RGB rotates from (38,58,255) to
(255,38,58), while alpha, stale-revision refusal and clip variants retain their
contracts. Shared effects checks retain Video's Rec.709 saturation. See
[Image execution evidence](../../image-editor/features/HUE_SATURATION.md).

## Audio dialogue processing and ducking (CSP v44)

| Behavior | Verification |
| --- | --- |
| Cleanup/denoise response, hum rejection, click repair, mono/stereo, duration/alignment, persistent block state | `creative-suite-main-editor-timeline-audio-mix` |
| Automatic RMS attack/hold/release, solo-independent source, order-independent mixing, curve-mode exclusivity and at most 0.1 dB simplification error | `creative-suite-main-editor-timeline-audio-mix` |
| Full chains, ducking settings/curves, invalid self-reference/points, source deletion and atomic Undo/Redo | `creative-suite-main-editor-timeline-command-service` |
| CSP v44 round-trip, invalid parameters/references, v43 migration and v45 rejection | `creative-suite-main-editor-project` |
| New processing and curves survive autosave/recovery | `creative-suite-main-editor-autosave` |
| Audio-only effect editor, Edit preservation, ducking source controls, real-source curve generation, cancellation and stale-project rejection | `creative-suite-main-editor-audio-workspace` |
| Audio Timeline curve add/drag emits one track command and does not move clips | `creative-suite-main-editor-timeline-widget` |
| Real offline export uses the expanded processing path | `creative-suite-main-editor-render-export` |
| Shared playback decoder/mixer boundaries | `creative-suite-main-editor-playback-worker-errors`, `creative-suite-main-editor-playback-controller`, `creative-suite-main-editor-audio-playback` |
| Expanded processing/curve preservation in Hub backup/restoration; future version rejection | `hub-backup-format-test`, `hub-backup-manager-test` |
| pt-BR controls and tracked compiled catalog | `creative-suite-main-editor-translation-catalog`, `creative-suite-video-editor-translation-catalog` build target |

Native manual check (pending Windows/macOS/Linux device and visual acceptance):
open voice and music clips on separate tracks. In Audio, edit a selected clip's
cleanup, denoise and repair controls, then add/reorder track processors. Confirm
Cancel preserves the prior chain and Edit displays Audio-owned entries without
removing them. Compare beginning/end timing and sound in Preview/export. Save,
reopen, split/duplicate linked clips, paste Audio Effects and exercise Undo/Redo.
Choose the voice as the music track's ducking source; audition attack, hold,
release, mute and solo, including a pre-fader send. Generate Curve, check progress,
cancel a second generation, and verify no partial result is applied. Add/drag a
point and remove one through its context menu; each action must undo once.
Switch Automatic/Curve and verify no doubled attenuation and preservation of
manual points. Regenerate, undo, change the source during analysis and replace
the project; stale results must not modify the document. Remove the source
track and undo; confirm saved curve and source settings restore. Back up and
restore the CSP v44 project through Hub and compare settings and exported audio.

The audio playback regression always generates its own silent-video fixture for
missing-stream fallback. The optional reference-video invocation checks actual
decode availability and may contain audio. Timeline widget catalog-drop checks
follow the existing Edit/Fusion/Color action ownership; the new ducking lane
adds no catalog-drop behavior.

Windows Release verification (2026-10-26): all 17 selected CTest entries passed
across Audio/MainWindow, project/autosave, Timeline commands/widget/mix,
playback worker/controller and audio/reference decoding, export, Edit controller,
translation catalog and Hub backup format/manager. The final Audio/MainWindow
and translation-catalog rerun passed 3/3 after the background-task lifetime/logging
adjustments and pt-BR encoding corrections.
Video Editor and Hub Release application targets built successfully; no
installers or release packages were generated. The canonical Video Editor is
`build/apps/video-editor/Release/creative-suite-video-editor.exe` (4,785,152 bytes; modified 2026-10-26 15:15:59 UTC-03:00).
Native device/visual and macOS/Linux runtime acceptance remain pending.


## Voice isolation (CSP v45)

| Behavior | Verification |
| --- | --- |
| Licensed speech preservation and noise attenuation; duration, partial blocks, mono/stereo/multichannel, seeks and persistent resampling | `creative-suite-main-editor-voice-isolation` ([source](../../../apps/video-editor/tests/playback/voice_isolation_test.cpp), [registration](../../../apps/video-editor/tests/playback/CMakeLists.txt)) |
| Clip/track stage order and amount, dependency preparation, source-cache reuse after movement, post-fader independence, input invalidation, cancellation, corrupted cache and I/O failure | `creative-suite-main-editor-voice-isolation` |
| Background completion/cancel, configuration confirm/cancel | `creative-suite-main-editor-voice-isolation`, `creative-suite-main-editor-audio-workspace` |
| Typed settings, linked clip mirroring, one-edit history and invalid amount rejection | `creative-suite-main-editor-timeline-command-service` |
| CSP v45 round-trip and invalid model/amount; migration and future v46 rejection | `creative-suite-main-editor-project` |
| Recovery retains voice-isolation settings, excluding derived PCM | `creative-suite-main-editor-autosave` |
| Real export prepares clip and track artifacts; zero-intensity preserves existing effects | `creative-suite-main-editor-render-export` |
| Real producer/consumer backup and restoration retain settings without the PCM cache; reject v46 | `hub-backup-format-test`, `hub-backup-manager-test` |
| Bundled pt-BR controls and catalog/source parity | `creative-suite-main-editor-translation-catalog`, `creative-suite-video-editor-translation-catalog` build target |

The dedicated signal test embeds no private media. Its short LibriSpeech fixture
is CC BY 4.0 with attribution and hash beside the file; noise is deterministic.
The test sets `CREATIVE_SUITE_VOICE_ISOLATION_CACHE_ROOT` to an isolated temporary
directory. The application uses its platform CacheLocation by default.

Native manual workflow (pending device/UI acceptance on Windows/macOS/Linux):
open speech with background sounds, enable clip isolation in Audio and compare
0/50/100% intensity. Cancel a configuration dialog and a generation; confirm no
partial audio or history entries from completion. Enable track isolation with
multiple clips and effects, audition routing/sends/ducking, then edit clip gain,
envelopes, effects, trim and placement. Verify automatic regeneration, current
original audio while processing, ready transition, and no audio-duration drift.
Test Undo/Redo, linked clips, split/duplicate, attributes, Save As and recovery.
Generate a ducking curve from the isolated source. Export with a cold cache and
cancel during preparation; an existing destination must survive. Back up and
restore through Hub with an empty cache and compare regenerated output. Check
technical errors in the local log; cancellation must not create error entries.

Windows Release execution (2026-10-26): all 15 selected CTest entries passed:
Audio workspace, MainWindow, playback worker errors/reference, playback
controller, Timeline audio mix, voice isolation, project, autosave, Timeline
commands, render/export, Edit controller, translation catalog and both Hub backup
tests. The dedicated isolation target also verifies forced dependency
regeneration and source modification before artifact publication. Edit's real
batch attribute-paste path has a direct isolation regression. Export uses an
isolated temporary cache rather than a developer's platform cache.

Video Editor and Hub Release targets built successfully. The confirmed direct
launcher is `build/apps/video-editor/Release/creative-suite-video-editor.exe`
(5,196,288 bytes; modified 2026-10-26 16:44:03 UTC-03:00). Hub is
`build/apps/hub/Release/creative-suite-hub.exe` (868,352 bytes; modified
2026-10-26 16:33:00 UTC-03:00). Both retain application version 0.1.0. The tracked
pt-BR catalog matches its generated counterpart. No installer/release package
was generated. Native visual/device and macOS/Linux runtime acceptance remain
pending; automated offscreen UI checks do not establish those statuses.
