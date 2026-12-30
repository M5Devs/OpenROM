# AGENTS.md

Guidance for AI coding agents working in the OpenROM repository.

OpenROM is a ROM conversion, patching, auditing and management toolkit. Its
desktop application is a Qt Widgets frontend linked directly to the C++17
engine; the project is licensed GPL-3.0-only.

## Repository architecture

| Path | What it is |
|---|---|
| `core/` | C++17 shared library (`openrom`), C ABI (`include/openrom.h`), CLI and native tests. Keep it headless and independent of the GUI. |
| `gui/` | Canonical Qt Widgets application, CMake project, sources, tests, resources and twelve Qt TS translation catalogs. |
| `gui/src/` | Main shell, core bridge/workers, converter, tools, patcher, plugins, settings and theme engine. |
| `gui/i18n/` | Canonical Qt TS catalogs: `en`, `ar`, `de`, `es`, `fr`, `it`, `ja`, `pt`, `ru`, `tr`, `zh`, `zh_TW`. |
| `core/src/` | Conversion, detection, compression, auditing, hashing, plugins, patching, renaming and other domain modules. |
| `scripts/` | Build helpers, binary fetching and translation catalog checks. |
| `packaging/chocolatey/`, `packaging/msix/`, `openrom.nsi`, `flatpak/`, `snap/` | Platform packaging and installers. |
| `.github/workflows/` | Core/Qt quality checks, reusable cross-platform packaging and release automation. |
| `themes/`, `assets/` | Themes, icons and images. Platform binaries under `assets/{linux,macos,windows}/` are fetched at build time. |

The GUI links `core/` via CMake and runs long operations on worker threads.
Do not reintroduce Flutter, Dart FFI, or a CLI subprocess bridge. User-facing
Qt strings use `tr(...)`; edit TS catalogs and run
`python3 scripts/check_qt_translations.py` to check twelve-locale/477-string
parity. Arabic must retain right-to-left layout support.

The `.orplug` plugin engine must remain shell-free (argv vector), confined to
the plugin directory, and SHA-256 verified. Archive extraction must remain
Zip-Slip safe. Avoid Windows APIs newer than Windows 7 SP1 and keep the Qt UI
pure Widgets/QSS (no QML/OpenGL rendering); Windows builds set
`_WIN32_WINNT=0x0601`.

## Local verification

### C++ core

```bash
cmake -S core -B core/build -DCMAKE_BUILD_TYPE=Release
cmake --build core/build --parallel
ctest --test-dir core/build --output-on-failure
```

### Qt GUI (Qt 5 or Qt 6)

Install the corresponding Qt Widgets, Network, LinguistTools and Test
development packages. For headless Linux GUI tests, install `xvfb`.

```bash
python3 scripts/check_qt_translations.py
cmake -S gui -B gui/build -DCMAKE_BUILD_TYPE=Release -DOPENROM_QT_MAJOR=5
cmake --build gui/build --parallel
xvfb-run -a ctest --test-dir gui/build --output-on-failure
```

Set `OPENROM_QT_MAJOR=6` to validate against Qt 6. The root
`.github/workflows/quality.yml` checks the C++ core on Linux/Windows and builds
and tests the GUI with both Qt versions.

## Domain regression guardrails

### CSO / ZSO

- Always keep `--block=2048` for CSO/ZSO output. maxcso can increase block size
  for large ISOs, which PSP firmware and PS Vita Adrenaline cannot read.
- `--use-lz4brute` and `--format=zso` are ZSO-only. DEFLATE flags are CSO-only.

### BIN/CUE merging

CUE `INDEX` timestamps are relative to their own `FILE`; do not subtract
`INDEX 01` offsets when computing merged sector positions. Preserve indexes and
rewrite `FILE` lines.

### Media routing

Keep CD/DVD routing accurate: CD images use `createcd`; DVD images use
`createdvd`. Unknown images require an explicit media or platform override.
CUE detection must resolve quoted/space-containing BIN paths and fall back to
unknown without throwing.

### Other invariants

- `core/` must not depend on GUI libraries.
- Keep plugin execution contained and verified; never trust archive entry paths.
- Do not require Windows 10-only APIs; preserve Qt 5.15 and Qt 6 compatibility.

## Release and versioning

`VERSION` is the canonical version. Packaging workflows receive a version
input, stage it at build time, then produce Windows portable ZIP/NSIS/MSIX,
Linux AppImage/CLI archives, macOS DMG/CLI archives and Flatpak artifacts.
The release workflow is manual; nightly packaging runs from `main`.

Keep the following release data current when required:

- `VERSION` and `CHANGELOG.md`
- `flatpak/io.github.M5Devs.OpenROM.metainfo.xml`
- `packaging/chocolatey/openrom.nuspec` and installer download URL
- `packaging/msix/AppxManifest.xml` and the Store identity/publisher defaults
- Snap metadata if Snap packaging remains supported

Never move or recreate existing tags. Do not merge a PR, push to `main`, or
trigger release/publishing workflows without explicit maintainer approval.

## Safety and change hygiene

- Do not commit generated `build/`, `dist/`, fetched platform binaries,
  configuration files, logs, or secrets.
- Preserve unrelated user changes and do not rewrite published history.
- Prefer focused changes; update directly related documentation and tests.
- Never embed secrets or pipe remote scripts directly to a shell.

## Quick reference

| Task | Command |
|---|---|
| Core tests | `cmake -S core -B core/build && cmake --build core/build && ctest --test-dir core/build --output-on-failure` |
| Qt tests | `cmake -S gui -B gui/build -DOPENROM_QT_MAJOR=5 && cmake --build gui/build && xvfb-run -a ctest --test-dir gui/build --output-on-failure` |
| Build CLI | `cmake -S core -B core/build && cmake --build core/build` |
| Build GUI | `cmake -S gui -B gui/build -DOPENROM_QT_MAJOR=5 && cmake --build gui/build` |
| Audit MAME set | `openrom --audit-mame --dat mame.xml --folder /roms` |
| Build plugin | `openrom --plugin-init DIR` → `--plugin-validate` → `--plugin-pack` |
