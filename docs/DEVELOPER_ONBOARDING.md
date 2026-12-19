# OpenROM — Mental Map & Developer Onboarding Guide

> Universal Retro Gaming Toolkit (M5 Dev, GPL v3) — a Flutter desktop GUI
> wrapped around a C++17 backend engine (`openrom`) that orchestrates
> native third-party tools (`chdman`, `maxcso`, `xdelta3`, …).

Version at time of writing: **4.1.1** (`VERSION` and `gui/pubspec.yaml` = `4.1.1+1`).

---

## 0. Repository at a glance

```
OpenROM/
├── VERSION                     # single source of truth for release version
├── README.md  CONTRIBUTING.md  SECURITY.md  THANKS.md  TRANSLATORS.md
├── build_linux.sh              # local dev build (core + gui)
├── build_mac.sh
├── build_windows.bat
├── openrom.nsi                 # NSIS installer script (Windows)
├── macos_entitlements.plist
├── crowdin.yml                 # localization sync config
│
├── core/                       # ── BACKEND (C++17 shared library + CLI) ──
│   ├── CMakeLists.txt          # builds libopenrom + openrom CLI + tests
│   ├── include/openrom.h       # stable C ABI consumed by the Flutter GUI
│   ├── src/cli.cpp             # CLI entry point — arg parsing + JSON output
│   ├── src/c_api.cpp           # openrom_* C ABI wrappers
│   ├── src/config.cpp          # ★ tool-path resolution, config dir, config.json
│   ├── src/detector.cpp        # magic-byte format/platform detection
│   ├── src/converter.cpp       # ★ conversion state machine (dispatch → tool → parse)
│   ├── src/compressor.cpp      # ZIP create/extract
│   ├── src/patcher.cpp         # IPS/BPS/UPS/xdelta/… patching
│   ├── src/plugin.cpp          # .orplug manifest, installer, registry, builder
│   ├── src/hash.cpp            # CRC32/MD5/SHA-1/SHA-256
│   ├── src/mame_auditor.cpp    # MAME/Logiqx DAT auditing
│   ├── src/watch_folder.cpp    # folder watcher
│   ├── src/presets.cpp         # ★ emulator/handheld presets (PCSX2, DuckStation, …)
│   ├── src/sync.cpp            # ★ convert-on-copy planner + executor
│   ├── src/renamer.cpp         # DAT import + rename
│   └── tests/                  # Catch2 unit tests (ctest)
│
├── gui/                        # ── FRONTEND (Flutter) ──
│   ├── lib/
│   │   ├── main.dart           # bootstrap: window_manager, deep links, runApp
│   │   ├── app.dart            # MaterialApp + responsive shell (sidebar / bottom-nav)
│   │   ├── screens/            # 7 screens (see §3)
│   │   ├── controllers/        # HomeController, PluginController (ChangeNotifier)
│   │   ├── services/           # CoreBridge ★, ToolsService, PatcherService, ThemeService…
│   │   ├── providers/          # LocaleProvider (ChangeNotifier)
│   │   ├── patcher/            # in-process patch formats (IPS/BPS/UPS/xdelta/…)
│   │   ├── widgets/            # Sidebar, TopBar, TerminalPanel, RomCard, DropZone
│   │   ├── models/             # ConversionJob, RomFile, errors, ThemeConfig
│   │   ├── l10n/               # 11 locales (.arb + generated Dart)
│   │   └── utils/              # AppVersion, AppConfig (tool paths)
│   ├── linux/ macos/ windows/   # per-platform runner projects
│   ├── themes/                 # JSON theme definitions
│   └── test/                   # widget + unit tests (flutter test)
│
├── assets/
│   └── icons/                  # icon.png/.ico/.icns, banner, screenshots
│   (assets/{windows,linux,macos}/ are GITIGNORED — injected at build time)
│
├── io.github.M5Devs.OpenROM.yml # Flatpak manifest (runtime 26.08)
├── flatpak/                    # Flatpak .desktop, metainfo, launcher
├── themes/                     # theme JSON (mirror of gui/themes)
├── scripts/fetch-binaries.sh   # ★ download + SHA-256 verify native tools
├── scripts/update_website.py   # generates the SourceForge redirect page
├── docs/                       # GitHub Pages site (index.html)
└── .github/workflows/          # CI/CD (see §4)
```

> **Third-party binaries are never committed.** `.gitignore` excludes
> `assets/linux/`, `assets/macos/`, `assets/windows/`. They are downloaded from
> the **OpenROM-bins SourceForge project** and SHA-256 verified at build time by
> `scripts/fetch-binaries.sh` (see §4.1).

---

## 1. Architecture & Flow

### 1.1 The two-layer model

OpenROM is deliberately split into two independently-shippable artifacts that are
**packaged side-by-side** in every release:

| Layer | Artifact | Language | Role |
|-------|----------|----------|------|
| Frontend | `OpenROM-GUI` / `OpenROM-GUI.exe` / `OpenROM.app` | Flutter (Dart) | UI, queue, drag-drop, theme, i18n, in-process patchers |
| Backend | `libopenrom` / `openrom.dll` / `openrom` | C++17 (`core/`) | Detection, conversion, compression, hashing, DAT tools, plugins, patching |

The GUI loads `libopenrom` through `dart:ffi`. `gui/lib/ffi/openrom_bindings.dart`
declares the `openrom_*` C functions and `gui/lib/ffi/openrom_ffi_service.dart`
dispatches each operation to a worker isolate. There is no Dart package dependency
and no JSON-lines subprocess for conversion, hashing, patching or plugin work.

`CoreBridge` is retained only for small GUI-facing models; the engine is the
single source of truth for format, tool and plugin behaviour.

### 1.2 The FFI bridge (`gui/lib/ffi/`)

`OpenRomFfiService` is the single choke point between the GUI and the native
engine. Synchronous calls (version, tool paths, plugin listing) run on the UI
isolate; blocking work (conversion, hashing, compression, plugin archives) runs
in a short-lived worker isolate and streams progress over a `SendPort`.

The library is resolved in this order: `OPENROM_LIB_PATH` → next to the
executable → `lib/` beside the executable → platform bundle (`Contents/MacOS`,
`../Frameworks`) → the local `core/build` tree. Releases bundle the matching
`libopenrom` next to the GUI executable.

### 1.3 Full conversion pipeline (GUI pick → external binary → completion)

Trace: *user drops `game.bin` in the GUI and clicks Convert to CHD.*

```
1. DROP / PICK
   DropZone.onFilesDropped  ──► HomeController.addFilesFromPaths(paths)
   (or file_picker)               └─► FileDetector.detectPaths()
                                        └─► CoreBridge.detectFile(path)   [Process.run]
                                             core: --json --detect <file>
                                             ◄─ {format,platform,valid_targets,…}
                                        └─► builds RomFile, wraps in ConversionJob

2. QUEUE
   ConversionJob holds: targetFormat, compression, verify, media, audioCodec,
   estimatedOutputSize (ConversionJob.estimateSize()).

3. CONVERT PRESSED  (app.dart _onConvertPressed)
   HomeController.startConversion(globalFormat, compression, verify, outputDir,
                                  audioCodec, onPromptMedia)
     ├─ applies globalFormat if the job supports it
     ├─ if target=CHD and platform unknown and media unset → onPromptMedia() dialog
     │     ("Is this a CD or DVD?") → sets job.media
     └─ per job → CoreBridge.runConversion(...)

4. CORE SUBPROCESS  (core/bin/openrom.dart)
   parse args → build ConversionJob(s) → new Converter(onLogCb, onProgress)
   Converter.convert(job):
     ├─ job.getFileInfo()  → detector.detectFile()  (magic bytes, CHD header type)
     ├─ PluginRegistry.getConversion(fmt,tgt)?  → run plugin command template
     ├─ validate route via detector.getValidTargets(fmt)
     └─ _dispatch() picks the handler:
          CHD   → _toChd()      → chdman createcd|createdvd  (codec per platform)
          ISO   → _fromChd()    → chdman extractcd|extractdvd
          CSO   → _toCso()      → maxcso --block=2048 --threads=N
          CISO  → _toCso() / _toNintool()
                → maxcso for PSP/PS2, nintool for GameCube/Wii
          ZSO   → _toCso()      → maxcso --format=zso --block=2048 --use-lz4brute
          RVZ   → _toRvz()      → nintool convert
          ECM   → _toEcm()/_fromEcm() → ecm / unecm
          XISO / WUD… / WUX… / WUA / CCI / ZAR / NKIT
                → decoupled in v4.0.0; served by community `.orplug`
                  extensions, otherwise fail with communityExtensionError
          (BIN→CHD auto-generates a temp .cue via _autoCue())

5. EXTERNAL BINARY  (Converter._run)
   Process.start(tool, args)
     ├─ stdout+stderr pumped through processStreamLines()
     ├─ each line → _log()  → onLogCb → CLI emits {"type":"log",…}
     ├─ each line → _parseProgress():
     │     • "… NN%"  (chdman/maxcso style)      → percent
     │     • "Wrote X of Y bytes"                → X/Y*100
     │     • guards against cpu/memory/ram/disk/usage/load lines
     │   → job.progress + onProgress → CLI emits {"type":"progress","percent":NN}
     └─ await exitCode
          exit 0 → progress 100, return true
          else   → job.error = "<tool> failed with exit code N: <stderr>"

6. VERIFY (optional, CHD only)
   Converter.convert(): if ok && job.verify && target==CHD → verifyChd() → chdman verify

7. COMPLETION
   CLI emits {"type":"done","success":true|false,"error":?}
   CoreBridge.onDone → job.status = Done|Failed
   GUI: progress bar completes, terminal shows logs, queue updates.
   Converter._cleanup() deletes temp auto-CUE files.
```

Progress parsing lives in **one** place in the core (`_parseProgress` in
`converter.cpp`) and is re-emitted to the GUI as clean JSON — the GUI never
parses native tool output itself.

---

## 2. Binary Resolution & Dependencies

All third-party tool discovery funnels through **`core/src/config.dart` →
`getToolPath(tool)`**. The GUI calls the same logic either via the CLI
(`--tool-path <tool>`, used by `CoreBridge.getToolPath`) or directly
(`gui/lib/utils/config.dart`).

### 2.1 Resolution order (per platform)

```
getToolPath(tool)
  │
  ├─ Desktop (Windows / Linux / macOS) ────────────────────────────────────
  │    1. config.json override  (config[tool])  → if non-empty & (exists || absolute)
  │    2. getDefaultBundledPath(tool)  → bundled asset next to exe
  │    3. bare tool name  → resolved by the OS PATH
```

### 2.2 Bundled-asset layout (`getDefaultBundledPath`)

```
<baseDir>/assets/
   ├── windows/                     chdman.exe, ecm.exe, unecm.exe, maxcso.exe,
   │                                nintool.exe, xdelta3.exe
   ├── linux/
   │    ├── x86_64/                 chdman, ecm, unecm, maxcso, nintool, xdelta3
   │    └── arm64/                  chdman, ecm, unecm, maxcso, nintool, xdelta3
   └── macos/
        ├── arm64/  ┐              chdman, ecm, unecm, maxcso, nintool, xdelta3
        └── x86_64/ ┘
```

`<baseDir>` is discovered by probing, in order:
1. `<exeDir>/assets`
2. `<CWD>/assets`
3. up to **3 parent directories** above `<exeDir>` for an `assets/` folder
4. final fallback: CWD

Architecture folder (`x86_64` vs `arm64`) is inferred from
`'${Platform.version} ${Platform.operatingSystem}'` containing `aarch64`/`arm64`.

One naming special-case:
- **Windows uses `<tool>.exe`, Linux/macOS use the bare name.** See the
  `winNames`/`unixNames` maps in `config.cpp`.

The specialized tools (`nkit`, `saturn-patcher`, `XGDTool`, `extract-xiso`) were
decoupled from Core in v4.0.0 and are distributed as community `.orplug`
extensions.

`ensureExecutable()` runs `chmod +x` on Linux/macOS paths.

### 2.3 Config & environment variables

Config directory (`getDirectoryConfig()`, also used by logger and DAT store):

| OS | Location | Env var used |
|----|----------|--------------|
| Windows | `%APPDATA%\OpenROM` | `APPDATA`, else `USERPROFILE` |
| macOS | `~/Library/Application Support/OpenROM` | `HOME` |
| Linux | `$XDG_CONFIG_HOME/openrom`, else `~/.config/openrom` | `XDG_CONFIG_HOME`, `HOME` |

- **Config file:** `<configDir>/config.json` — a flat map of `tool → absolute path`
  (keys: `chdman`, `maxcso`, `ecm`, `unecm`, `nintool`, `xdelta3`).
  `loadConfig()`/`saveConfig()` with an
  in-memory cache. Empty string = "use bundled/PATH".
- **Plugins dir** (`PluginManager.pluginsDir`): Windows `%APPDATA%\OpenROM\plugins`;
  Linux/macOS `~/.local/share/openrom/plugins` (fallback `~/.openrom/plugins`).
- **Logs:** `<configDir>/logs/` (`logger.dart`).
- **DATs:** `<configDir>/dats/` (`rom_renamer.dart`).

**Environment variables used by the build/fetch tooling** (not by the app at
runtime):

| Variable | Where | Meaning |
|----------|-------|---------|
| `OPENROM_BINS_BASE_URL` | `scripts/fetch-binaries.sh` | Override the SourceForge base URL (default `https://downloads.sourceforge.net/project/openrom-binaries`) |
| `OPENROM_BINS_CHECKSUMS_URL` | `scripts/fetch-binaries.sh` | Override the checksums URL (default the raw `OpenROM-bins` GitHub `checksums.sha256`) |
| `SF_USER`, `SF_SSH_PRIVATE_KEY` / `SF_SSH_KEY` | OpenROM-bins publish + `deploy_website_sf.yml` | SourceForge SSH upload credentials |
| `GITHUB_TOKEN` | release workflows | Publishing the GitHub Release |

### 2.4 Tool → purpose map

| Tool | Used for | Handler in `converter.cpp` |
|------|----------|-----------------------------|
| `chdman` | CD/DVD ⇄ CHD, verify | `_toChd`, `_fromChd`, `verifyChd` |
| `maxcso` | ISO ⇄ CSO/CISO/ZSO | `to_cso`, `cso_to_iso` |
| `ecm` / `unecm` | ISO/BIN ⇄ ECM | `_toEcm`, `_fromEcm` |
| ~~`extract-xiso`~~ | XISO pack/unpack | community extension |
| `nintool` | RVZ/WIA/WBFS/GCZ/CISO ⇄ ISO | `to_nintool`, `from_nintool` |
| ~~`nkit`~~ | WUD/WUX/WUA/NKIT ⇄ ISO | community extension |
| ~~`XGDTool`~~ | CCI/ZAR ⇄ ISO (not on macOS) | community extension |
| `xdelta3` | xdelta/VCDIFF patches (GUI-side) | `gui/lib/patcher/xdelta_patcher.dart` |
| ~~`saturn-patcher`~~ | Saturn SSP patches | community extension |
| plugin binaries | `.orplug`-registered routes | `_pluginConvert` |

> **`xdelta3` is resolved by the GUI, not the core** — `gui/lib/utils/config.dart`
> → `AppConfig.xdelta3Path` looks **next to the executable**
> (`<exeDir>/xdelta3[.exe]`).
> Similarly `PluginManager` binaries resolve under the plugins dir.

---

## 3. State Management & UI Structure

### 3.1 State approach — `ChangeNotifier` + `setState` (no Provider/Riverpod/Bloc)

There is **no** Provider, Riverpod, Bloc, GetX or similar package in
`gui/pubspec.yaml`. State is handled with a hand-rolled pattern:

- **`ChangeNotifier` controllers/services** holding long-lived state:
  - `HomeController` — the conversion queue (`jobs`), `logs`, `isConverting`,
    `showTerminal`; drives `startConversion`, `pickFiles`, `addFilesFromPaths`,
    `removeJob`, `clearCompleted`, `reorderJobs`.
  - `PluginController` — installed plugins + store catalog.
  - `ThemeService` — current + available themes (persisted via `shared_preferences`);
    installs/exports `.orskin` bundles via `SkinManager` (spec: [https://github.com/OpenROMs/manifests](https://github.com/OpenROMs/manifests)).
  - `LocaleProvider` — active locale (persisted via `shared_preferences`).
- **`StatefulWidget` + `setState`** for local, screen-scoped state.
- **Manual listener wiring**: `_OpenROMAppState` subscribes to the three global
  notifiers and calls `setState` on change (`_onChanged`); screens subscribe to
  their controller in `initState` and re-render via `setState`.
- **Persistence** is `shared_preferences`; **injection is constructor-based**
  (e.g. `OpenROMApp(homeController:)`, `HomeScreen(controller:)`,
  `PatcherScreen(patcherService:)`) which keeps widgets testable without a DI
  framework.

### 3.2 Screens (all in `gui/lib/screens/`)

The app shell (`app.dart`) is a `MaterialApp` whose `home` is a responsive
`LayoutBuilder`: **wide** → left `Sidebar` (index 0–6) + `TopBar`; **narrow**
→ `TopBar` + `BottomNavigationBar` exposing a subset
(`_mobileScreenIndices = [0, 1, 2, 3, 4]` = Convert, Patch, Tools, Plugins, Settings).
All screens live in an `IndexedStack` (kept alive, not rebuilt).

| # | Screen | File | Controls |
|---|--------|------|----------|
| 0 | Home / Convert | `home_screen.dart` | ROM queue, drop zone, ROM cards, progress, terminal panel, core-presence check on startup |
| 1 | Patcher | `patcher_screen.dart` | 2 tabs — **Apply Patch**, **Build Patch** (IPS/IPS32/UPS/BPS/PPF/APS/EBP/DPS/xdelta/SSP) |
| 2 | Tools | `tools_screen.dart` + `tools/tabs/` | 11 tabs — Compressor, M3U, CUE Generator, BIN Merger, Header Remover, CUE Editor, ROM Renamer, 1G1R Cleaner, ROM Hasher, Watch Folder, Arcade / MAME |
| 3 | Plugins | `plugins_screen.dart` | 3 tabs — installed plugins, live storefront, and the visual `.orplug` Builder Studio; drag-drop `.orplug` install; handles `openrom://` links |
| 4 | Settings | `settings_screen.dart` | Format/compression/verify/output/audio-codec (pushed up via `onSettingsChanged`), theme, locale, update check, online features |
| 5 | About | `about_screen.dart` | version (from `AppVersion.current` / `CoreBridge.getVersion()`), links |
| 6 | Theme Editor | `theme_editor_screen.dart` | edit/save custom theme JSON (HSV picker), wallpaper + geometry, import/export `.orskin` (spec: https://github.com/OpenROMs/manifests) |

Newer core subsystems (C++17, CLI + FFI):

| Module | Purpose |
|--------|---------|
| `mame_auditor.cpp` | MAME/Logiqx DAT auditor with BIOS, parent and CHD checks (`--audit-mame`) |
| `hash.cpp` + `hash.cpp (Hasheous lookup)` | Streaming CRC32/MD5/SHA-1/SHA-256 and opt-in Hasheous lookup (`--hash`, `--identify`) |
| `watch_folder.cpp` | Size-stable watch-folder daemon (`--watch`, `--settle-seconds`) |
| `one_g_one_r logic in converter.cpp` | 1G1R collection filter (`--1g1r`, `--priority`) |

Supporting widgets: `Sidebar`, `TopBar`, `TerminalPanel`, `RomCard`, `DropZone`,
`ErrorDialog`, `WallpaperBackground` (composites an `.orskin` wallpaper).

### 3.3 Dynamic application version

`gui/lib/utils/app_version.dart` resolves the displayed version with this
priority: `--dart-define=APP_VERSION` → `readAppVersion()` (reads `VERSION` next
to the executable, or the repo root in dev) → the `AppVersion.fallback`
constant. Release builds ship `VERSION` next to the binary, so the runtime value
tracks the release; keep `AppVersion.fallback` in sync with `VERSION` so dev
builds and `gui/test/app_version_test.dart` stay correct.

---

## 4. CI/CD & Packaging Lifecycle

Workflows live in `.github/workflows/`:

| Workflow | Trigger | Purpose |
|----------|---------|---------|
| `Release.yml` | `workflow_dispatch` (version input) | Build + publish all desktop release artifacts |
| `Flatpak.yml` | `workflow_dispatch` / called by `Release.yml` | Build a `.flatpak` bundle with Flathub embedded as the runtime repo and attach it to the release |
| `quality.yml` | PR/push to `main`, manual | Version consistency + format/analyze/test for `gui` and `core` |
| `auto_fix.yml` | manual | `dart format` both packages and auto-commit |
| `pages.yml` | push to `docs/**` | Deploy the docs site to GitHub Pages |
| `deploy_website_sf.yml` | `release: published`, manual | Push the website to SourceForge |
| `daily_code_review.yml` | cron `0 6 * * *` | Static analysis / health check, files issues |

### 4.1 The shared binary-fetch step (`scripts/fetch-binaries.sh`)

Every packaging job downloads the native tools from **SourceForge** and verifies
each file against the published `checksums.sha256`:

```bash
bash scripts/fetch-binaries.sh --os <linux|macos|windows> [--arch <x86_64|arm64>] --dest <dir>
```

The script:
1. downloads the checksum list (raw `OpenROM-bins` GitHub `checksums.sha256`),
2. selects every `"<os>/<arch>/<file>"` entry (arch omitted → all arches),
3. downloads each from `https://downloads.sourceforge.net/project/openrom-binaries/<os>/<arch>/<file>`,
4. verifies SHA-256 (and `chmod +x` on Unix), aborting on any mismatch.

Exit codes: `0` success, `1` bad args, `2` no match, `3` download failure,
`4` checksum mismatch. This is why `assets/linux|macos|windows/` are gitignored.

### 4.2 `Release.yml` job graph

```
                       workflow_dispatch(version)
                                │
   ┌───────────────┬────────────┼───────────────┬──────────────────────┐
   ▼               ▼            ▼               ▼                      │
build-windows   build-linux   build-linux-arm64  build-macos (matrix:   │
(windows-2022)  (ubuntu-22.04)(ubuntu-24.04-arm)  macos-15 [arm64],     │
                                                   macos-15-intel       │
                                                   [x86_64])            │
   │               │            │               │                      │
   └───────────────┴────────────┴───────────────┘                      │
                                ▼                                      │
                             release (needs: all four) ────────────────┘
                                ▼
                     softprops/action-gh-release@v3 (tag v<version>)
```

**Common build recipe in every job:**
1. checkout → `scripts/fetch-binaries.sh … --dest assets/<os>/[<arch>]`
2. write `VERSION`, patch `gui/pubspec.yaml` version to `<version>+1`
3. `cmake -S core -B core/build -DCMAKE_BUILD_TYPE=Release` → `cmake --build core/build`
   → `libopenrom` + `openrom[.exe]`  ← **the backend is the C++17 shared library and CLI**
4. `subosito/flutter-action` → `cd gui && flutter pub get && flutter build <target>`
5. bundle core + `VERSION` + `themes/` + `assets/` next to the GUI

**Per-platform packaging:**

| Platform | Runner | GUI build | Core | Packaging | Artifact(s) |
|----------|--------|-----------|------|-----------|-------------|
| **Windows** | `windows-2022` | `flutter build windows` | `openrom.dll`, `openrom.exe` | Copy core/VERSION/themes/assets into `…/Release`, write `README.txt`; `Compress-Archive` → **ZIP**; install NSIS + EnVar plugin + ImageMagick, generate BMP/ICO, `makensis openrom.nsi` → **Setup.exe** | `OpenROM_Windows`, `OpenROM_Windows_Installer` |
| **Linux x86_64** | `ubuntu-22.04` | `flutter build linux` | `libopenrom.so`, `openrom` | Build **AppDir** (`AppRun`, `.desktop`, icon), `appimagetool` → standalone **AppImage**; plus a **Core CLI ZIP** (`openrom` + light tools: xdelta3, ecm, unecm) | `OpenROM_Linux` → `…_Linux_x86_64.AppImage`, `OpenROM-Core-…_Linux_x86_64.zip` |
| **Linux ARM64** | `ubuntu-24.04-arm` | `flutter build linux` (manual Flutter clone + `precache --linux`) | `libopenrom.so`, `openrom` | Same as x86_64: standalone **AppImage** + **Core CLI ZIP** (light tools only — heavy conversions need x86_64) | `OpenROM_Linux_arm64` → `…_Linux_arm64.AppImage`, `OpenROM-Core-…_Linux_arm64.zip` |
| **macOS** | matrix `macos-15` (arm64) / `macos-15-intel` (x86_64) | `flutter build macos` | `libopenrom.dylib`, `openrom` | Embed core/VERSION/themes/assets into `*.app/Contents/MacOS`, **ad-hoc codesign** with `macos_entitlements.plist`, `hdiutil` → **DMG** (published directly) | `OpenROM_macOS_arm64`, `OpenROM_macOS_x86_64` |
| **Flatpak** (`Flatpak.yml`) | `ubuntu-22.04` | `flutter build linux` | `libopenrom.so`, `openrom` | Install bundle + core + tools into `/app`, `flatpak-builder` → **.flatpak** (runtime 26.08, `--runtime-repo` = Flathub) | `OpenROM_Flatpak` → `OpenROM-v<version>.flatpak` |

The final `release` job downloads all artifacts and publishes only versioned
filenames to a GitHub Release tagged `v<version>` with the download table in the
body. The store links through `https://openrom-store.pages.dev/dl/<target>`,
which resolves the latest versioned asset through the GitHub API.

> **Linux split (Issue #174).** Linux releases no longer ship a redundant ZIP
> that duplicates the AppImage. Each arch publishes two clean artifacts: the
> **AppImage** (GUI + bundled engine, run directly) and a separate
> **`OpenROM-Core-<version>_Linux_<arch>.zip`** (headless CLI + light tools) for
> scripting. See the release body's "Linux notes".

### 4.3 Android

Android is **no longer built from this repository**. The mobile app lives in the
separate `OpenROM-Android` Kotlin repository, and this repo is desktop-only
(Windows, Linux, macOS). The former `gui/android/` runner project,
`Android.yml` workflow, `core.initAndroid()` entry point and the
`lib<tool>.so` tool-resolution branch have all been removed.

### 4.4 `quality.yml` gate

On every PR/push to `main` it:
- asserts `VERSION` matches `gui/pubspec.yaml` `+1`,
- `dart format --set-exit-if-changed`, `flutter analyze --no-fatal-infos`,
- builds `core` and runs `flutter test` against the resulting `libopenrom`,
- configures/builds/tests the C++ core with CMake and CTest.

> **Formatter gotcha.** The formatter style (short vs. tall) is decided by the
> package *language version*, which comes from `.dart_tool/package_config.json`.
> A package with no resolved `.dart_tool` is formatted in the **current** style.
> Format a file with the package that owns it (`cd gui && dart format …`) so CI
> agrees.

---

## 5. Quick reference for a new developer

- **Run the GUI (dev):** `cmake -S core -B core/build && cmake --build core/build`, then `cd gui && flutter pub get && OPENROM_CORE_LIB="$PWD/../core/build/libopenrom.so" flutter run`.
- **CLI only:** `core/build/openrom --detect game.iso` / `--input game.iso --format CHD` / `--list-formats`.
- **Fetch tools locally:** `bash scripts/fetch-binaries.sh --os linux --arch x86_64 --dest assets/linux/x86_64`.
- **The contract between layers is the JSON-lines protocol in §1.2.** Change the C ABI in `core/include/openrom.h` and the Dart binding together.
- **All tool discovery is `core/src/config.cpp`.** Change it there; both the CLI and the GUI pick it up.
- **Adding a conversion route:** add the extension/format to `detector.cpp` maps, add a handler in `converter.cpp:_dispatch`, and a tool to `config.cpp` `defaultConfig`. Plugins can add routes without touching core (`plugin.cpp`).
- **Adding an emulator preset:** add an `EmulatorPreset` in `presets.cpp` (and
  the GUI label list in `gui/lib/models/emulator_preset.dart`), then keep the
  `--preset`/`openrom_preset_plan_json` contract unchanged. `sync.cpp` reuses
  the same plan for convert-on-copy; never duplicate format/media rules in the
  GUI.
- **Adding a screen:** create `gui/lib/screens/<x>_screen.dart`, add it to the `screens` list and nav items in `app.dart` (+ `sidebar.dart` icons, `_mobileScreenIndices` if mobile-visible).
- **Releasing:** follow the checklist in [AGENTS.md §4](../AGENTS.md#4-release--version-bump-checklist) (`VERSION`, `gui/pubspec.yaml` + lock, `AppVersion.fallback`/test, Chocolatey, Flatpak metainfo, `CHANGELOG.md`, Snap), commit to `main`, then dispatch `Release.yml` (which now builds the Flatpak bundle too) and `chocolatey.yml` as needed with the version input.
