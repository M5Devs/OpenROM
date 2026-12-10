# AGENTS.md

Guidance for AI coding agents (OpenHands, Claude, Jules, Codex, …) working in
the OpenROM repository. Read this before changing code or cutting a release.

OpenROM is a desktop ROM toolkit: convert, patch, compress, audit and manage
ROM collections. It is a Flutter GUI on top of a C++17 engine, licensed
GPL-3.0-only.

---

## 1. Repository architecture

| Path | What it is |
|------|------------|
| `core/` | C++17 shared library (`libopenrom`), C ABI (`include/openrom.h`) and CLI (`core/src/cli.cpp`). **Must stay 100% headless — zero Flutter dependencies.** |
| `gui/` | Flutter Desktop UI (`gui/lib`). Talks to the engine over FFI (`gui/lib/ffi/`). Effective minimums: **Flutter ≥ 3.50.0 / Dart ^3.14.0** (driven by `window_manager ^0.7.x`). |
| `core/src/plugin.cpp` | `.orplug` plugin engine: manifest v2, registry, installer, builder, store models. |
| `core/src/` | Domain modules: `converter.cpp`, `detector.cpp`, `compressor.cpp`, `mame_auditor.cpp`, `hash.cpp`, `watch_folder.cpp`, `dcp.cpp`, `plugin.cpp`, `patcher.cpp`, `renamer.cpp`, etc. |
| `gui/lib/` | `screens/` (incl. `screens/tools/` per-tab files), `services/` (FFI-backed), `ffi/` (bindings + dispatcher), `controllers/`, `models/`, `widgets/`, `utils/`, `patcher/`, `l10n/`. |
| `packaging/chocolatey/` | Chocolatey `openrom.nuspec` and `tools/chocolateyInstall.ps1` (auto-patched by `chocolatey.yml` at publish time). |
| `openrom.nsi` | Windows NSIS installer. `APP_VERSION` is injected by `makensis /DAPP_VERSION=…` from `Release.yml`. |
| `flatpak/` | Flatpak desktop entry, metainfo and launcher (release history lives in `*.metainfo.xml`). The manifest is `io.github.M5Devs.OpenROM.yml` at the repo root. |
| `snap/` | `snapcraft.yml` (Snap packaging). |
| `scripts/` | `fetch-binaries.sh` (downloads third-party tools from OpenROM-bins and verifies checksums), `update_website.py`, etc. |
| `docs/` | `DEVELOPER_ONBOARDING.md` (architecture deep-dive), website. Bundle specs live in [OpenROMs/manifests](https://github.com/OpenROMs/manifests). |
| `themes/`, `assets/` | Theme JSON files and icons/images. `assets/{linux,macos,windows}/` is gitignored and fetched at build time. |
| `.github/workflows/` | `quality.yml` (gate), `Release.yml`, `chocolatey.yml`, `Flatpak.yml`, `pages.yml`, `deploy_website_sf.yml`, `auto_fix.yml`. |

Conventions:

- State management is plain `ChangeNotifier` + `setState` (no Provider/Riverpod/Bloc).
- The GUI talks to the core through `gui/lib/ffi/openrom_ffi_service.dart` (C ABI, blocking work in worker isolates).
- Bundled tools resolve via config override → `assets/<os>[/<arch>]/<tool>` → OS `PATH` (`core/src/config.cpp`).
- `.orplug` is a ZIP with a declarative `plugin.json` (manifest v2). Scaffold, validate and pack with `openrom --plugin-init`, `--plugin-validate`, `--plugin-pack`.
- User-facing strings belong in `gui/lib/l10n/*.arb`; regenerate localizations after editing.

---

## 2. Local verification / quality gate

Run these before committing. CI (`.github/workflows/quality.yml`) runs the same steps.

### `core/` (C++17)

```bash
cmake -S core -B core/build -DCMAKE_BUILD_TYPE=Release
cmake --build core/build --parallel
ctest --test-dir core/build --output-on-failure
```

### `gui/` (Flutter)

```bash
cd gui
flutter pub get
dart format --output=none --set-exit-if-changed .
flutter analyze --no-fatal-infos
OPENROM_LIB_PATH="$PWD/../core/build/libopenrom.so" flutter test
```

Build `core/` first so the FFI test suite can load `libopenrom`.

- `flutter analyze --no-fatal-infos`: **errors and warnings are fatal**; only info-level notices are ignored. Flutter 3.50 deprecates `package:flutter/material.dart` in favour of `package:material_ui/material_ui.dart`, producing ~70 info notices. Do not treat those as failures and do not mass-migrate unless the task asks.
- On Linux, `flutter test` needs GTK/X11 headers because `window_manager` builds the `cnativeapi` native asset at test time:

  ```bash
  sudo apt-get install -y libgtk-3-dev libx11-dev libxi-dev clang pkg-config
  ```

  (`libgtk-3-dev` pulls `libx11-dev`/`libxi-dev` transitively on Debian/Ubuntu.)
- Toolchain: the Quality Gate pins **Flutter 3.50.1 (Dart 3.14.0)**; `Release.yml` uses the `stable` channel (currently 3.50.1). Match CI locally.

### Version consistency (CI checks this)

```bash
version="$(tr -d '[:space:]' < VERSION)"
grep -q "^version: $version+1$" gui/pubspec.yaml
```

---

## 3. Domain & regression guardrails

### CSO / ZSO

- **Always keep `--block=2048`** for CSO/ZSO output. maxcso raises the block size on large ISOs (e.g. 16384), which PSP firmware and PS Vita **Adrenaline** cannot read. See `core/src/converter.cpp` (~L627) and `core/src/detector.cpp` (~L115).
- `--use-lz4brute` and `--format=zso` are **ZSO-only**. DEFLATE compression flags are **CSO-only** (maxcso rejects DEFLATE blocks inside a ZSO container). Do not mix them.
- Keep the regression tests that assert `--block=2048` for every compression level, for multi-gigabyte ISOs, and for ZSO output.

### BIN/CUE merging

- CUE `INDEX` timestamps are **relative to their own `FILE`**, not to the merged output. When merging multi-BIN sets, **never subtract `INDEX 01` offsets** when computing merged sector positions; preserve each track's `INDEX` values and rewrite the `FILE` lines. See `core/src/converter.cpp` (~L204) and `core/tests/test_converter.cpp`.

### Magic bytes & media routing

- Platform detection uses magic bytes/headers (`core/src/detector.cpp`). Keep CD vs DVD routing accurate:
  - CD-based images (CUE/BIN/GDI/CDI; PS1, Dreamcast, Saturn, Sega CD, PC-Engine CD, Neo Geo CD) → `createcd`.
  - DVD-based (PS2, GameCube, Wii, Xbox) → `createdvd`.
  - UNKNOWN images require an explicit `--media cd|dvd` or platform override; never silently default. See `core/src/converter.cpp` (~L492-531).
- CUE detection must parse the `FILE` entry (quotes, spaces, apostrophes), resolve the BIN relative to the CUE, and fall back to UNKNOWN without throwing.

### Other invariants

- `core/` must never import `package:flutter/*` or depend on the GUI.
- `.orplug` execution must stay shell-free (argv vector), contained to the plugin directory, and SHA-256 verified.
- File operations must be Zip-Slip safe; never trust archive entry paths.

---

## 4. Release & version bump checklist

Every release (`X.Y.Z`) must keep these in sync:

| File | Value / action |
|------|----------------|
| `VERSION` | `X.Y.Z` |
| `gui/pubspec.yaml` | `version: X.Y.Z+1` |
| `gui/pubspec.lock` | regenerate with `flutter pub get` after dependency changes |
| `gui/lib/utils/app_version.dart` | `AppVersion.fallback = 'X.Y.Z'` (+ doc comment) |
| `gui/test/app_version_test.dart` | expectation `'X.Y.Z'` |
| `packaging/chocolatey/openrom.nuspec` | `<version>X.Y.Z</version>` + release-notes URL |
| `packaging/chocolatey/tools/chocolateyInstall.ps1` | download URL `vX.Y.Z` |
| `flatpak/io.github.M5Devs.OpenROM.metainfo.xml` | add a `<release version="X.Y.Z" date="YYYY-MM-DD">` entry |
| `CHANGELOG.md` | new `## [vX.Y.Z] - YYYY-MM-DD` section (Keep a Changelog) |
| `snap/snapcraft.yml` | `version: 'X.Y.Z'` (Snap; not covered by CI — currently lags) |

Notes:

- `openrom.nsi` needs no edit: `Release.yml` passes `APP_VERSION` to `makensis`.
- `io.github.M5Devs.OpenROM.yml` has no app version; the Flatpak workflow writes `VERSION` at build time.
- `README.md`, `docs/index.html` and `docs/DEVELOPER_ONBOARDING.md` contain historical version strings; update them only when the change is user-facing.
- `Release.yml` is **`workflow_dispatch`-only** (inputs: `version`, `bins_ref`). It patches `VERSION`/`gui/pubspec.yaml` at build time, then creates the tag and GitHub Release via `GITHUB_TOKEN`:

  ```bash
  gh workflow run Release.yml --ref main -f version=X.Y.Z -f bins_ref=main
  ```

- Because the release is created with `GITHUB_TOKEN`, the `release: published` event does **not** trigger `chocolatey.yml`. Dispatch it manually if publishing:

  ```bash
  gh workflow run chocolatey.yml -f version=X.Y.Z
  ```

- Never move or re-create existing tags. Let `Release.yml` create the tag after all builds pass.

---

## 5. Agent safety rules

- **Do not merge PRs, close issues, push to `main`, move/delete tags, or trigger `Release.yml` / `chocolatey.yml` / `Flatpak.yml` without explicit maintainer approval.** Ask first.
- Do not force-push to `main`. Do not rewrite published history.
- When a maintainer approves a merge, use squash merges unless told otherwise, and wait for the post-merge `Quality Gate` to pass.
- Keep `CHANGELOG.md` current (Keep a Changelog) for every user-facing change.
- Do not commit `build/`, `dist/`, `.dart_tool/`, `assets/{linux,macos,windows}/`, `logs/`, `config.json`, `.openhands/` or `.agent_tmp/`.
- Do not edit generated/ephemeral files (`gui/macos/Flutter/ephemeral/`, `gui/build/`).
- Do not add dependencies without justification; prefer the existing stack. If you bump one, regenerate the lockfile and run the full gate.
- Security: never embed secrets; never pipe remote scripts to a shell; keep `.orplug` and archive handling sandboxed (Zip-Slip safe, SHA-256 verified).
- When in doubt, open a draft PR with a clear description and ask for review instead of pushing directly.

---

## Quick reference

| Task | Command |
|------|---------|
| Core tests | `cmake -S core -B core/build && cmake --build core/build && ctest --test-dir core/build --output-on-failure` |
| GUI tests | `cd gui && OPENROM_LIB_PATH="$PWD/../core/build/libopenrom.so" flutter test` |
| Full gate | see §2 |
| Build CLI | `cmake -S core -B core/build && cmake --build core/build` |
| Build GUI | `cd gui && flutter build linux --release` (or `windows` / `macos`) |
| Audit MAME set | `openrom --audit-mame --dat mame.xml --folder /roms` |
| Build plugin | `openrom --plugin-init DIR` → `--plugin-validate` → `--plugin-pack` |
| Release | `gh workflow run Release.yml -f version=X.Y.Z -f bins_ref=main` (approval required) |
