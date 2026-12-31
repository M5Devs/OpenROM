# Changelog

All notable changes to OpenROM are documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [v5.3.0] - 2026-12-31

### Added
- **Modern card-based Qt Widgets UI.** Converter ROM rows, Patch Queue rows,
  tools and settings now use structured cards with consistent spacing, clearer
  metadata and responsive layouts.
- **Responsive Plugin Store card grid.** Plugin cards preserve full route pills
  across one or more flow rows and grow to show complete descriptions without
  clipping.
- **Full dedicated About page.** The sidebar About destination now opens an
  in-app page with official Website, Marketplace, Documentation, Privacy &
  Security, GitHub and OpenROMs links, plus Support & Donations, Credits and
  License information.
- **Microsoft Store and documentation assets.** The official `M5Dev.OpenROM`
  MSIX identity ships with `5.3.0.0` package metadata, and six refreshed
  `1920x1080` screenshots provide Store listing and documentation imagery.
- **Dedicated Security & Privacy documentation.** `README.md` and `SECURITY.md`
  now link the consolidated policy covering local data handling, opt-in online
  features, crash-report scrubbing and bundled tools.

### Changed
- **Patch Queue cards.** Sequential patch entries show a format badge, filename
  and inline remove button; move up, move down and remove rebuild the queue
  without losing order.
- **Converter ROM cards.** Dropped files and batch results use card rows with
  size, format and remove controls.
- **Plugin card layout.** Long descriptions no longer clip, and long route chains
  wrap instead of overflowing their cards.
- **Translation catalogs.** All twelve Qt locales remain in parity at 512 shared
  strings, including the new About page and card UI text.

### AI Disclosure
- This release was prepared with AI assistance (OpenHands agent) on behalf of
  the maintainer. All code was reviewed and all builds verified through the
  project's Quality Gate before release.

## [v5.2.1] - 2026-12-31

### Fixed
- **Official Microsoft Store package identity.** The MSIX now uses the Partner
  Center identity `M5Dev.OpenROM` and publisher
  `CN=DC2DC899-063E-4FE8-BEAB-E115D9D0216F`, with `M5 Dev` as the display
  publisher. Package versions are normalized to four parts with the Store
  revision digit forced to `0`.
- **MSIX logo validation.** Release packaging verifies every generated Store
  logo exists at the exact required dimensions before MakeAppx runs.
- **MSIX asset casing.** Manifest asset paths now match the lower-cased paths
  stored by MakeAppx, so Store validation and sideloading resolve every logo.

### Changed
- Nightly releases now publish the generated `.msix` alongside the existing
  Windows portable, installer, and Core CLI archives.

### AI Disclosure
- This release was prepared with AI assistance (OpenHands agent) on behalf of
  the maintainer. All code was reviewed and all builds verified through the
  project's Quality Gate before release.

## [v5.2.0] - 2026-12-29

### Added
- **Unsigned MSIX package for the Microsoft Store.** Release builds now stage
  `OpenROM-GUI.exe`, `openrom.exe`, `openrom.dll`, the Qt runtime, assets,
  themes and bundled tools into `OpenROM-v5.2.0-x64.msix` with a
  `runFullTrust` manifest. The package identity and publisher are
  parameterized for Partner Center signing and submission.
- **Live conversion terminal log.** The Show terminal log panel now streams
  the resolved `[ROUTE]`, exact `[CMD]`, real tool stdout/stderr, exact
  `[OUTPUT]` path, `[VERIFY]` result and `[SIZE]` input/output savings. Log
  updates are batched every ~100 ms so conversion stays responsive.
- **Translated MAME audit details.** The Arcade / MAME details dialog now
  follows the selected locale across all twelve Qt catalogs.
- **Twelve locales.** German, Italian, Russian and Turkish join the existing
  eight catalogs, for 488 shared Qt strings across `en`, `ar`, `de`, `es`,
  `fr`, `it`, `ja`, `pt`, `ru`, `tr`, `zh` and `zh_TW`.

### Changed
- **Qt Widgets shell polish.** Slim 64 px icon rail, the ROMeo mascot drop
  zone, refreshed QSS and responsive conversion controls replace the old
  dashboard styling.
- **Flatpak runtime.** Switched to `org.kde.Platform`, producing a roughly
  5.18 MB bundle — about 80% smaller than the previous GNOME runtime bundle.
- **CUE input sizing.** Conversion summaries include the paired BIN size, so
  CUE → CHD reports the real disc-image input instead of the tiny cue sheet.
- **WinGet release wiring.** `Release.yml` now passes `WINGET_TOKEN` to the
  reusable WinGet workflow explicitly instead of relying only on
  `secrets: inherit`.

### AI Disclosure
- This release was prepared with AI assistance (OpenHands agent) on behalf of
  the maintainer. All code was reviewed and all builds verified through the
  project's Quality Gate before release.

## [v5.1.0] - 2026-12-29

### Added
- **Strictly opt-in crash reporting (Sentry).** Off by default and initialized
  only when `crash_reporting_enabled` is true and a DSN was compiled in. A
  first-launch consent prompt and a Settings → Privacy toggle control the
  preference. The `before_send` hook removes file paths, ROM names, usernames
  and command-line arguments, sending only the OpenROM version, OS/architecture
  and anonymized stack traces.
- `getsentry/sentry-native` 0.17.8 via `FetchContent`, using a Windows 7
  SP1-safe `inproc` backend and `winhttp` transport.

### Changed
- `OPENROM_SENTRY_DSN` is supplied at configure time; builds without it never
  initialize the SDK and make zero network calls.
- Nightly `-nightly...` versions no longer break CMake: `project(VERSION ...)`
  uses the numeric `X.Y.Z` prefix while the full string is exposed as
  `OPENROM_QT_VERSION`.
- New Qt strings across all twelve translation catalogs (477 shared strings).

## [v5.0.0] - 2026-12-28

### Fixed
- **`--verify-after` no longer deletes the source.** Verification and source
  deletion are now separate: `--verify-after` checks the output and keeps the
  source, while `--delete-source` (which still implies verification) removes it
  only after the check passes. The GUI exposes both switches with explicit
  warnings.
- **Dreamcast drag & drop crash (#224).** Dropping a `.gdi`/disc image or a
  folder onto the Converter no longer fails with
  `type 'String' is not a subtype of type 'int' of 'index'`. `RomFile.fromJson`
  derived the filename by indexing a `List` with `'last'` whenever the core
  omitted `filename`; the core now always reports `filepath`/`filename`, and the
  model derives the basename safely for POSIX and Windows paths.
- **Flatpak sandbox guidance.** When a dropped or browsed path is not readable
  inside the Flatpak sandbox, OpenROM now shows a localized dialog explaining
  how to grant access in Flatseal instead of silently ignoring the drop.

### Added
- **Qt Widgets desktop UI (Phase 1).** Added the `gui/` C++17 application
  linked directly to `openrom`, with drag-and-drop conversion, emulator
  presets, worker-thread processing, `.orskin` v2 QSS themes and Qt
  translation catalogs. The Qt 5.15 build targets Windows 7 SP1; CI checks
  both Qt 5 and Qt 6.
- **Qt desktop Tools, Sync and Patcher (Phase 2).** Added worker-thread-backed
  tabs for archive compression, M3U/CUE/BIN utilities, ROM headers/checksums,
  hashes, DAT renaming/1G1R, arcade audits and watch folders; added handheld
  storage estimation and convert-on-copy sync, plus single patching, ordered
  patch queues and single/batch patch building. Core gained M3U generation,
  SMD/N64 byte-order transforms and stoppable watch-folder handles.
- **One-click emulator & handheld presets.** `--preset <id>` and the Converter
  preset selector now resolve per-console rules in the core:
  - `pcsx2` — PS2 disc images to CHD in DVD mode.
  - `duckstation` — PS1 disc images to CHD in CD mode, with an automatic M3U
    for multi-disc games.
  - `ppsspp` — PSP ISOs to CSO with 2048-byte blocks for PPSSPP and PS Vita
    Adrenaline.
  - `dolphin` — GameCube/Wii images to RVZ (`zstd:5`).
  - `emudeck`, `retrodeck`, `batocera` — per-console auto routing into the
    frontend's folder layout.
  New `openrom_presets_json`, `openrom_preset_plan_json` and
  `openrom_resolve_preset` C ABI, `--list-presets`, and a GUI preset bar.
- **Handheld Sync tab.** Convert-on-copy only the missing games to an SD card
  or handheld. The planner reports scanned files, estimated/required bytes and
  free space, skips files already present, supports EmuDeck/RetroDECK/Batocera/
  ES-DE/OnionOS layouts, optional RetroAchievements-preferred editions,
  verify-after and delete-source (with confirmation), and writes M3U playlists
  for multi-disc sets. New `--sync-handheld` CLI and
  `openrom_sync_handheld_json` C ABI.
- **Verify-after and delete-source in the GUI.** Converter settings now expose
  a safe verify-after-conversion switch and an explicitly warned
  delete-source switch; both are wired through the C ABI.
- **Nightly pre-releases.** A new `nightly.yml` workflow builds Windows, Linux
  x64/arm64, macOS x64/arm64 and Flatpak from every push to `main` and publishes
  a rolling `nightly` pre-release. Versions use a clean SemVer pre-release
  (`X.Y.(Z+1)-nightly.YYYYMMDD.RUN`) without touching `VERSION` on `main`; the
  Windows installer receives a four-part numeric version for `VIProductVersion`.

### Changed
- **Qt desktop cutover (Phase 4).** Promoted the Qt Widgets client to the
  canonical `gui/` application, retired the Flutter desktop client, made the
  Qt TS catalogs the translation source of truth, and migrated Windows,
  Linux, macOS, Flatpak and CI packaging to the Qt application.
- **German, Italian, Russian and Turkish catalogs.** Four new Qt TS catalogs
  (`de`, `it`, `ru`, `tr`) join the existing eight, bringing the desktop UI to
  twelve locales. They ship with the English source text marked
  `type="unfinished"` until Crowdin translations land, so selecting them
  currently shows English. The translation checker, Crowdin config and
  packaging now cover all twelve.
- **Chinese localization (post-v4.5.0).** Traditional Chinese (Taiwan)
  and Simplified Chinese now cover the emulator presets, handheld sync and the
  Patcher screen, including its new tab labels, dialogs and warnings.

## [Unreleased]

## [v4.5.0] - 2026-12-11

Feature release focused on patching power tools and broader patch-format
coverage, inspired by `DevYukine/rom-converto` (MIT).

### Added
- **Multi-patch queue (sequential patching).** Apply several patches to one ROM
  in order and write a single output. New `patch_chain()` core API,
  `openrom_patch_chain` C ABI, `--patch-chain <rom> <out> <patch...>` CLI, and
  `PatcherService.applyPatchChain` in the Flutter layer. Options include
  ignoring checksums, in-place `--overwrite`, a post-chain `--fix-checksum`,
  and header handling (`--header auto|strip|add:smc|add:ines|add:fds|add:lnx`)
  that strips a copier header before patching and reinserts it afterwards.
- **In-app checksum fixers (`fix_checksum`).** Recomputes and rewrites internal
  checksums for SNES (LoROM/HiROM, 512-byte copier-header aware), Game Boy,
  Game Boy Advance, Mega Drive/Genesis, Master System/Game Gear, and Nintendo
  64 (CIC 6101/6102/6103/6105/6106 bootcode detection). Exposed via
  `openrom_fix_checksum`, `--fix-checksum`, and the FFI bindings.
- **Manual header injection (`add_header`).** Prepends a copier/emulator header
  (`.smc` 512-byte, iNES, FDS, Lynx) via `openrom_add_header` and
  `--add-header <file> --type <smc|ines|fds|lnx>`, complementing
  `--remove-header`.
- **New patch formats.** RUP (Ninja2, forward apply), PMSR/`.mod` (Paper Mario
  Star Rod), classic XDelta1 simple streams (decoded natively, no external
  tool), and BSDiff `.bdf`/`.bsdiff`.
- **Bundled bzip2 1.0.8** (`core/third_party/bz2/`) to decode BSDiff's bzip2
  blocks without a system dependency.
- **Patch archives (`.zip` / `.7z`).** `apply_patch()` and `patch_chain()` now
  accept an archive as the ROM source: the ROM is extracted, patched and
  repacked into a new archive with its original layout preserved. Patches may
  also be supplied inside a `.zip`/`.7z` bundle. Extraction is Zip-Slip safe
  (traversal, absolute and drive-letter entries rejected) and 7-Zip archives
  are staged through the bundled/system `7z` binary.
- **Batch patch building.** New `build_patch_batch()` core API,
  `openrom_build_patch_batch` C ABI and
  `--build-patch-batch <orig> <outdir> <mod...> --format <fmt>` CLI. Builds one
  patch per modified ROM with per-item success/error reporting.
- **Batch Build GUI tab.** A fourth Patcher tab picks an original ROM, a list of
  modified ROMs and an output folder, then builds every patch in one run and
  shows per-file results.

### Fixed
- **SIMD config option now works.** `config.json` accepts `"simd": true` (and
  `false`, `1`/`0`), and `openrom --convert` / `--watch` honor it unless
  `--simd` or `--no-simd` is passed explicitly. Previously the key was declared
  but ignored because only string values were loaded.

### Changed
- XDelta detection now distinguishes classic XDelta1 (`%XDELTA%` simple
  streams), decoded natively, from VCDIFF `.xdelta`, which still uses
  `xdelta3`.
- `patch_format_for_path` recognises `rup`, `bdf`/`bspatch`, and `pmsr`/`mod`.
- The Patcher UI recognises `.zip`/`.7z` ROMs, offers three output-naming modes
  (`_patched`, `(patched)`, or the patch filename), and the Patch Queue tab now
  accepts dropped patch and ROM files.

### Credits
- Feature inspiration: `DevYukine/rom-converto` (MIT).
- Patch-format reference: `marcrobledo/RomPatcher.js` and
  `btimofeev/UniPatcher` (GPL-3.0-only).

### AI Disclosure
- This release was prepared with AI assistance (OpenHands agent) on behalf of
  the maintainer. All code was reviewed and all builds verified through the
  project's Quality Gate before release.

## [v4.4.0] - 2026-12-11

### Added
- **C++17 core rewrite** — the Dart `core/` is fully migrated to a headless
  C++17 `libopenrom` shared library with a C ABI (`dart:ffi`) and an `openrom`
  CLI. Ported modules with behavior parity: detector (magic-bytes + CUE/GDI/
  CHD/ISO/CSO/ZSO/RVZ/ZAR/CCI matrix), hasher (streaming CRC32/MD5/SHA-1/
  SHA-256), BIN merger (preserves relative `INDEX` timestamps), CUE generator,
  header remover (NES/SNES/GB/GBA), IP.BIN editor, GDI reader/IP.BIN extraction.
- **Native C++17 Patch Builders** — IPS, IPS32, BPS, UPS, PPF3, EBP, APS-GBA,
  APS-N64 and xdelta patch *creation* moved into `libopenrom`, exposed through
  the C ABI and `--build-patch` CLI, wired to the Flutter GUI via `dart:ffi`.
  Fixes APS-N64 RLE source advancement and supports IPS truncation records for
  shorter targets. Duplicate Dart patchers removed.
- **`.orplug` v3 runtime & Dynamic UI** — schema v3 action/execution support in
  the C++ core and FFI, a manifest-driven `PluginActionPanel` UI, per-action
  routing (`actions[]`), script runtimes (`python3`/`node`), and runtime
  discovery for script plugins.
- **`.ciso` support** — automatic header-based routing: PSP/PS2 → `maxcso`,
  GameCube/Wii → `nintool` (#192).
- **`nintool` v1.0.1** — replaces the Rust `nodtool` for RVZ/WIA/WBFS/GCZ
  handling, bringing GameCube/Wii conversion to Linux ARM64.
- **Turbo SIMD Mode (`chdman-simd`)** — opt-in x86_64-accelerated CHD mode
  (`--simd` / `--no-simd`, `"simd"` config option, Settings toggle with info
  dialog), falling back to standard `chdman` on ARM64 or when the binary is
  absent. Includes the `chdman` v1.0.1 `LSB_FIRST` header fix.
- **Magic-byte detection expansions** — added `NCSD`/`NCCH` (3DS `.cci` at
  `0x100`, disambiguated from Xbox 360 `.cci`), `NCCH` (`.cxi`), `PFS0`
  (`.nsp`), `HEAD` (`.xci`), `NSZ`/`.nsz`, `XCZ`/`.xcz`, `NRO`, `WUD`/`WUX`/
  `WUDX` (Wii U), `RPX`, `GDI`, `CDI`, `PKG` (Neo Geo), `SCE` (PS3 ISO),
  plus Dreamcast (`GDI`/`CDI`) and NDS trim-state detection. Newer formats
  route to Store `.orplug` plugins with no core targets.
- **NDS trim / untrim (`--trim-nds`)** — reads the ROM-size field at NDS
  header offset `0x10C` and strips trailing `0xFF`/`0x00` padding down to cart
  size (trim), or restores padding up to the cart size (untrim). Exposed via
  CLI, C ABI (`openrom_trim_nds`) and FFI.
- **`--verify-after` & `--delete-source`** — post-conversion verification
  (`chdman verify` for CHD outputs) and optional source-file deletion on
  successful conversion, exposed through CLI, C ABI (`OpenRomConversionOptions`)
  and FFI.
- **Frontend organization (`--organize` / `--organize-list`)** — organizes (or
  dry-runs) ROMs into frontend-specific folder structures under an output root:
  Batocera, RetroDeck, ES-DE, OnionOS, MiSTer and ROMM. Mapped platform →
  system-folder presets per frontend.
- **36 new arcade/tools translations** across all 8 exposed locales (372/372
  complete, thanks `@ainlee` #216), with ARB parity tests.

### Changed
- **Core engine** — converter, patcher, compressor and DCP modules ported to
  C++17 (Phase 2); plugins, MAME audit, DAT renaming and watch folder ported
  (Phase 3). Cross-platform process runner with live stdout/stderr streaming
  and cancellation; tool resolver for `chdman`, `chdman-simd`, `nintool`/
  `nodtool`, `maxcso`, `ecm`/`unecm`, `xdelta3`, `7z`; ZIP/7z compression with
  Zip-Slip-safe extraction.
- **window_manager** bumped 0.7.1 → 0.7.2 (#215).
- `.orskin` spec moved to the canonical `OpenROMs/manifests` repo; this
  repository no longer carries its own copy (docs, AGENTS.md and README now
  point there).
- Winstall badge added to README.

### Fixed
- **APS-N64 RLE source advancement** in native patch builders.
- **IPS truncation records** now supported for shorter targets.
- **`chdman` v1.0.1 `LSB_FIRST` header fix** in SIMD/CHD path.
- **`openrom --version` string** — printed `openrom-cli` although the binary is
  `openrom`; corrected to `openrom <version>`.
- **3DS `.cci` vs Xbox 360 `.cci` disambiguation** — `NCSD` magic at `0x100`
  now correctly routes `.cci` to 3DS instead of Xbox 360.

### CI & Tooling
- Quality Gate runs on Flutter 3.50.1 (Dart 3.14); `cpp-core-checks` job added
  to `.github/workflows/quality.yml` for the C++ core (Catch2 + CTest).
- Turned `openrom.sourceforge.io` into a redirect to `openroms.github.io`
  (#214), and point downloads at the Store with docs at the new Docs site
  (#212).
- CI automates WinGet publishing and documents `winget install` (#211).
- Flatpak builds a standalone 26.08 bundle with the Flathub runtime repo.
- Only versioned release assets are published; duplicate Flatpak uploads avoided.
- `actions/checkout` v7, `actions/upload-pages-artifact` v5.

### AI Disclosure
- This release was prepared with AI assistance (OpenHands agent) on behalf of
  the maintainer. All code was reviewed and all builds verified through the
  project's Quality Gate before release.

## [v4.3.2] - 2026-12-11

### Fixed
- **`openrom --version` string** — printed `openrom-cli` although the binary is
  `openrom`; corrected to `openrom <version>`.

## [v4.3.1] - 2026-12-11

### Changed
- **`nintool` 1.0.2 — RVZ/WIA compression is ~19x faster by default.** The
  default zstd level drops from 19 to 5: on 40 MiB of real disc payload that is
  0.6 s / 14.37 MB instead of 11.0 s / 13.20 MB. Level 5 matches Dolphin's
  default and sits near upstream `nodtool` (zstd 3). Images stay fully
  compatible — they verify losslessly in `nintool`, `nodtool` and Dolphin — and
  `-l 19` (or `-c zstd:19`) still produces the old, smaller output. The bundled
  `bins` mirror is refreshed to nintool 1.0.2.
- **Command previews now name `nintool`.** The preview shown for RVZ/WIA/WBFS/
  GCZ conversions reads `nintool convert ...` instead of the retired
  `nodtool convert ...`, so a copied command works on a fresh install.
- **Config cleanup.** Removed the legacy `nodtool` key from the default config.
  Existing configs keep working, and the tool resolver still falls back to a
  system `nodtool` when `nintool` is not installed.
- Old `.orskin` skins that list `dreamcast` in `hiddenTabs` still load;
  unknown tab ids are ignored.

### Removed
- **Dreamcast tooling moved to the `dctool` Store plugin.** Removed the
  Dreamcast screen, `gui/lib/core/dcp.dart`, `core/src/dcp.*`, IP.BIN/GDI
  C ABI, CLI and FFI surface, DCP patch handling, their tests, and unused
  Dreamcast ARB keys. IP.BIN editing, GDI inspection and `.dcp` build/apply
  now live in the **Dreamcast Toolkit (`dctool`)** `.orplug` extension.
  `.gdi` detection and `GDI -> CHD` conversion remain built in.

## [v4.3.0] - 2026-12-11

### Added
- **C++17 core rewrite** — the Dart `core/` is fully migrated to a headless
  C++17 `libopenrom` shared library with a C ABI (`dart:ffi`) and an `openrom`
  CLI. Ported modules with behavior parity: detector (magic-bytes + CUE/GDI/
  CHD/ISO/CSO/ZSO/RVZ/ZAR/CCI matrix), hasher (streaming CRC32/MD5/SHA-1/
  SHA-256), BIN merger (preserves relative `INDEX` timestamps), CUE generator,
  header remover (NES/SNES/GB/GBA), IP.BIN editor, GDI reader/IP.BIN extraction.
- **Native C++17 Patch Builders** — IPS, IPS32, BPS, UPS, PPF3, EBP, APS-GBA,
  APS-N64 and xdelta patch *creation* moved into `libopenrom`, exposed through
  the C ABI and `--build-patch` CLI, wired to the Flutter GUI via `dart:ffi`.
  Fixes APS-N64 RLE source advancement and supports IPS truncation records for
  shorter targets. Duplicate Dart patchers removed.
- **`.orplug` v3 runtime & Dynamic UI** — schema v3 action/execution support in
  the C++ core and FFI, a manifest-driven `PluginActionPanel` UI, per-action
  routing (`actions[]`), script runtimes (`python3`/`node`), and runtime
  discovery for script plugins.
- **`.ciso` support** — automatic header-based routing: PSP/PS2 → `maxcso`,
  GameCube/Wii → `nintool` (#192).
- **`nintool` v1.0.1** — replaces the Rust `nodtool` for RVZ/WIA/WBFS/GCZ
  handling, bringing GameCube/Wii conversion to Linux ARM64.
- **Turbo SIMD Mode (`chdman-simd`)** — opt-in x86_64-accelerated CHD mode
  (`--simd` / `--no-simd`, `"simd"` config option, Settings toggle with info
  dialog), falling back to standard `chdman` on ARM64 or when the binary is
  absent. Includes the `chdman` v1.0.1 `LSB_FIRST` header fix.
- `scripts/fetch-binaries.sh --with-simd` fetches the optional x86_64
  `chdman-simd` binary alongside the default tools; default and ARM64 installs
  remain unchanged.

### Changed
- **Core engine** — converter, patcher, compressor and DCP modules ported to
  C++17 (Phase 2); plugins, MAME audit, DAT renaming and watch folder ported
  (Phase 3). Cross-platform process runner with live stdout/stderr streaming
  and cancellation; tool resolver for `chdman`, `chdman-simd`, `nintool`/
  `nodtool`, `maxcso`, `ecm`/`unecm`, `xdelta3`, `7z`; ZIP/7z compression with
  Zip-Slip-safe extraction.
- **window_manager** bumped 0.7.1 → 0.7.2 (#215).
- `.orskin` spec moved to the canonical `OpenROMs/manifests` repo; this
  repository no longer carries its own copy (docs, AGENTS.md and README now
  point there).
- Winstall badge added to README.

### Fixed
- **APS-N64 RLE source advancement** in native patch builders.
- **IPS truncation records** now supported for shorter targets.
- **`chdman` v1.0.1 `LSB_FIRST` header fix** in SIMD/CHD path.

### CI & Tooling
- Quality Gate runs on Flutter 3.50.1 (Dart 3.14); `cpp-core-checks` job added
  to `.github/workflows/quality.yml` for the C++ core (Catch2 + CTest).
- Turned `openrom.sourceforge.io` into a redirect to `openroms.github.io`
  (#214), and point downloads at the Store with docs at the new Docs site
  (#212).
- CI automates WinGet publishing and documents `winget install` (#211).
- Flatpak builds a standalone 26.08 bundle with the Flathub runtime repo.
- Only versioned release assets are published; duplicate Flatpak uploads avoided.
- `actions/checkout` v7, `actions/upload-pages-artifact` v5.

## [v4.1.1] - 2026-12-02

### Added
- **MAME / arcade auditing** — a native, pure-Dart MAME/Logiqx DAT auditor that streams the XML instead of loading it as a DOM. It verifies required BIOS zips (`romof`), split-set parent zips for clones, and CHD disks (beside the zip or in a `<machine>/<disk>.chd` folder). New `--audit-mame` CLI with `--dat`, `--folder`, `--json`, `--only-present`, `--no-crc-check` and `--include-bios`, plus a new Arcade/MAME Manager tab with a library-health dashboard, filterable results and per-game missing-chip details.
- **ZSO output** — `--format=zso` with `--use-lz4brute` and a `.zso` extension. ISO → ZSO is now an advertised route in detection, CLI help and docs. DEFLATE methods remain CSO-only.

### Fixed
- **CSO/ZSO on PSP/PS Vita Adrenaline** — CSO/ZSO output now always passes `--block=2048`. maxcso previously raised the block size on large ISOs (e.g. 16384), which PSP firmware and PS Vita Adrenaline cannot read. (#201)
- **BIN/CUE merging** — each track's `INDEX` offsets are now preserved when merging multi-BIN CUE sheets. Thanks @jayhemnani9910! (#202)

### Changed
- `window_manager` 0.7.1, `file_picker` 13.4.1 and `desktop_drop` 0.8.0.
- `tools_screen.dart` split into per-tab files (internal refactor, no behavior change).

### CI & Tooling
- Quality Gate now runs on Flutter 3.50.1 (Dart 3.14) with the GTK/X11 headers required by `window_manager`'s native asset build; Flutter 3.50 `material.dart` deprecation notices are non-fatal. (#207)
- `actions/checkout` v7 (#206) and `actions/upload-pages-artifact` v5 (#205).

## [v4.1.0] - 2026-11-10

### Added
- **Hasheous lookup** — key-free ROM identification by SHA-1/MD5/CRC32, with an `--identify` CLI flag and an "Identify Game (Hasheous)" card in the ROM Hasher tab (opt-in; only the hash is sent).
- **Space-saved metrics** — per-job original/output sizes and batch totals, with a ROMéo celebration dialog showing bytes and percentage reclaimed.
- **Watch Folder daemon** — `--watch` and `--settle-seconds` CLI flags with size-stability debounce and clean Ctrl+C shutdown, plus a GUI "Watch Folder" tab with live log.
- **ROMéo mascot** — animated GIFs across processing, success and error states.
- **`.orskin` v2** — runtime custom fonts, animated GIF wallpapers and dropzones, custom icon packs, and hidden-tab modular navigation.
- Localized the 4.x plugin, theme and tools UI (English, Simplified and Traditional Chinese).
- `snapcraft.yml` for Snap packaging.

### Changed
- Adopted the `window_manager` 0.6 native API and the `file_picker` 13 API.
- Fixed the Traditional Chinese label in the language picker.

### Fixed
- Formatting and quality-gate violations in core.

## [v4.0.0] - 2026-11-06

### Added
- **Advanced skinning engine** — wallpapers with opacity/blur, secondary accent and border colors, and geometry (border radius) driven by the palette.
- **`.orskin` bundle format** — documented in `docs/orskin-spec.md`; import/export in the Theme Editor with Zip-Slip-safe, atomic handling.
- **Plugin Builder Studio** — visual `.orplug` builder (manifest, scaffold, per-platform binary scan, route/argv mapping).
- **Live storefront** — registry-first catalogue with on-disk cache fallback, search and category filters.
- **`openrom://` deep links** — `openrom://install/<id>` parsing plus platform registration (NSIS, Flatpak, macOS, Android).

### Changed
- **Desktop-only** — Android moved to the separate OpenROM-Android repository; Android sources and workflow removed.
- **Decoupled specialized tools** — nkit, saturn-patcher, XGDTool and extract-xiso are now community `.orplug` extensions. Core bundles only chdman, nodtool, maxcso, xdelta3, ecm and unecm.
- Chocolatey workflow/nuspec version handling and metadata updated.

## [v3.9.9] - 2026-11-04

### Added
- **Streamed ROM hasher** — single-pass CRC32/MD5/SHA-1/SHA-256 over a 1 MiB buffer; `openrom-core --hash <rom> [--json]` and a GUI ROM Hasher tab with copy buttons.
- **`orplug-builder` CLI** — `--plugin-init`, `--plugin-validate` and `--plugin-pack` for the `.orplug` Manifest v2 workflow.

## [v3.9.8] - 2026-11-02

### Fixed
- CLI now recognizes `--help` and prints usage. (#191)

### CI & Tooling
- `openrom_core` 3.9.7 (#189) and `crypto` 3.0.8 (#190).

## [v3.9.7] - 2026-11-02

### Added
- System/Light/Dark theme support (stored preference plus `ThemeMode.system`).
- macOS `.dmg` published directly (no ZIP wrapper) for Homebrew cask use.
- Chocolatey packaging (nuspec, install script, publish workflow).

### Fixed
- CUE platform detection now parses the `FILE` entry, resolves the BIN relative to the CUE and reads magic bytes (PS1, Dreamcast, Saturn, Sega CD, PC-Engine CD, Neo Geo CD, PS2).
- Conversion no longer hangs: CD images map to `createcd` unless `--media dvd` is explicit, and the CLI emits an explicit error payload when no job can be dispatched.
- M3U generator orders all discs sequentially and preserves on-disk filename casing.

## [v3.9.5] - 2026-10-31

### Added
- **`.orplug` plugin engine** and **Plugins dashboard/Store UI** with drag-and-drop install, verified-publisher badges and one-click install. (#161, #162)
- **Dynamic version resolution** via `AppVersion` (dart-define → VERSION file → fallback).
- RetroArch Ozone theme and a responsive mobile layout (bottom navigation, 48 dp touch targets). (#159)
- Android ARM64-v8a and universal APK builds, with ROMeo as the launcher icon. (#157, #158)
- Traditional Chinese (zh_TW) localization. (#144)

### Changed
- **Hardened plugin subsystem** — declarative Manifest v2, no shell execution, executable containment, SHA-256 verification, Zip-Slip-safe atomic install, and optional execution timeouts.
- xdelta3 and other bundled tools resolve via config override → bundled assets → OS PATH; the About/CLI version is no longer hardcoded. (#176)
- 1G1R clustering fixes (multi-disc tags, companion files, pre-release ranking), streamed ZIP extraction, and CLI/README archive docs. (#168)
- SourceForge-hosted binaries, split Linux x86_64/ARM64 releases, and a macOS-compatible `fetch-binaries.sh`.

### Fixed
- Data loss in `header_remover` during in-place removal. (#167)
- Frozen conversion queue and missing progress updates during CUE→CHD conversion. (#155)

## [v3.9.0] - 2026-10-09

### Added
- WUA support and strict media routing. (#141)
- CHD CD-audio codec selection (FLAC vs Vorbis) in the CLI and Settings. (#135)
- 1G1R collection filter with `--1g1r` and `--priority`. (#135)

### Fixed
- UNKNOWN platform fallback and DAT index collisions (composite `crc32_size` key). (#133)
- Unmapped platforms in CHD routing now require `--media cd|dvd`. (#134)
- Architecture hardening and bug fixes. (#130)

### CI & Tooling
- Supply-chain CI hardening and CRLF normalization in checksum verification. (#142, #143)

## [v3.8.0] - 2026-10-05

### Added
- Opt-in online features: update checks, RetroAchievements hash checks, settings toggles, home-screen badges and localization. (#125)

### CI & Tooling
- Fixed Node.js deprecation warnings in GitHub Actions. (#127)

## [v3.7.5] - 2026-10-04

### Added
- Base ROM identity manifests in generated patches. (#123)

### Fixed
- Hardened DCP patching and release reliability. (#121)

### CI & Tooling
- Aligned formatter and quality-gate toolchains. (#122)

## [v3.7.0] - 2026-10-03

### Added
- **Patch Builder** — create patches from two ROMs (xdelta3, IPS, BPS). (#108)
- IPS32, EBP and UPS patch builders. (#109)
- DCP patch builder compatible with UDP v2.1.7. (#117)
- SSP (Sega Saturn Patcher) builder in pure Dart (bsdiff 4.0, EDC/ECC, ZIP packaging). (#118)

### Fixed
- FilePicker API usage across all screens. (#115, #119)

### CI & Tooling
- Dependency and Actions bumps, plus Crowdin updates. (#95, #103, #104, #112, #113, #114)

## [v3.6.1] - 2026-09-26

### Fixed
- Added `splitCommas` to CLI multi-options.

## [v3.6.0] - 2026-09-25

### Added
- Xbox 360 CCI/ZAR support via XGDTool, with a pre-flight tool check.
- CDI format detection.

### Changed
- Flatpak build overhauled for the Flutter/Dart app (SDK/runtime install, symlink, `StartupNotify`, `Exec`).
- Assets directory included in release packages.
- Translation platform moved from Weblate to Crowdin.

## [v3.5.0] - 2026-09-24

### Added
- `ThemeEditorScreen` with live preview and HSV color picker; custom theme save/load.
- Crowdin translations across many languages.

### Changed
- Removed Python/Nuitka; core is built with `dart compile exe`.
- Flutter package renamed to `gui`; imports updated.
- Refactored `gui/lib/core` into `utils`, `widgets` and `models`.
- `file_picker` 13.1.0; macOS signing/packaging improvements.

### Fixed
- Duplicate settings screen replaced; assorted GUI bugs.

## [v3.0.0] - 2026-09-22

### Added
- Dreamcast DCP patcher and IP.BIN editor, with a Dreamcast screen (Apply DCP, IP.BIN Editor, GDI Info).
- SSP (Sega Saturn Patcher) support.
- NKit support (NKit, WUD, WUX).
- ROM Renamer and DAT Checker (`--import-dat`, `--list-dats`, `--scan-roms`, `--rename-roms`, `--dry-run`).
- Compression preview, CUE editor and queue manager.
- Auto-fix/format and daily code-review workflows.

### Changed
- Relicensed strictly under GNU GPLv3.
- Third-party binaries removed from the repo and fetched from OpenROM-bins at build time.
- `flutter_lints` 6 and `window_manager` 0.5.2.

### Fixed
- Zip Slip in `DcpPatcher`; INDEX 00 pregaps and sub-indexes in multi-BIN merging; CUE sector-mode sniffing; SNES header double-stripping; `.bak` preservation; Shift-JIS/CP932 in the IP.BIN editor; streamed DAT parsing; subprocess stderr/exit codes; bundled-tool execute permissions.
- Python core bugs in config, converter, compressor, header remover and ROM renamer.

## [v2.8.0] - 2026-09-18

### Added
- Linux ARM64 build job; Linux assets split into x86_64/arm64.
- Dependabot configuration.

### Changed
- Flutter 3.47.1, `intl` 0.20.3, Nuitka ≥4.2.1, `zstandard`, `py7zr`, and Actions bumps.

### Removed
- Winget packaging.

### Fixed
- Thread race (`threading.Event`), config caching, header remover, CUE output location, SNES header detection, macOS architecture detection and `.bak` overwrite behavior.

## [v2.7.3] - 2026-09-17

### Added
- Windows NSIS installer with ImageMagick-generated BMP/ICO assets and the EnVar plugin.

### Changed
- Rebuilt/fixed `Release.yml`; Windows packaging restored.
- Version bumped 2.7.0 → 2.7.3.

## [v2.7.2] - 2026-09-16

### Added
- `--force-platform` CLI flag for modded/patched ISOs.
- Dynamic version read from `VERSION` and injected at build time.

### Changed
- Split CHD compression presets for `createcd` vs `createdvd`.
- macOS entitlements and ad-hoc code signing.

### Fixed
- Added a regression test proving `cdlz` never reaches `createdvd`.

## [v2.7.0] - 2026-09-13

### Added
- Saturn, Sega CD, PC-Engine CD and Neo Geo CD platform detection.
- Project website (HTML, sitemap, robots.txt, Pages workflow).

### Changed
- Completed the PyInstaller → Nuitka migration in the local build scripts and requirements.
- Security policy/checksum docs and README branding updates.

### Fixed
- ISO → CHD command selection and Xbox magic detection.

## [v2.6.0] - 2026-09-08

### Added
- CUE Generator, BIN Merger and Header Remover tools.
- Tools tab with ROM Compressor and M3U Generator.

### Changed
- Release workflow switched from PyInstaller to Nuitka.
- Translation status badge.

## [v2.5.5] - 2026-09-07

### Added
- ROM Patcher tab in the sidebar/navigation.
- i18n support and a language selector.
- Centralized error handling.
- xdelta3 tool.

### Changed
- `intl` pinned to ^0.19.0.

### Fixed
- macOS config handling.

## [v2.5.1] - 2026-09-07

### Changed
- Release packaging: per-platform README files; workflow renamed to `Release.yml`.
- README banner/screenshot updates.

## [v2.5.0] - 2026-09-07

### Changed
- Replaced the CustomTkinter UI with a Flutter Desktop frontend (headless Python core with `--json`/`--detect` IPC).
- Added themes (default, cyberpunk, terminal, minimal).
- Improved platform detection via magic bytes/headers and updated the XISO conversion map.
- Improved progress parsing across output formats and tuned CHD compression presets.
- Multi-platform release workflow and documentation updates.

## [v2.2.3] - 2026-08-23

### Added
- Flatpak packaging (manifest, workflow, `python-deps.json`).

### CI & Tooling
- Multiple Flatpak workflow/manifest iterations.

## [v2.2.2] - 2026-08-21

### Added
- RVZ conversion via nodtool; additional file formats and conversion commands.

### Changed
- Tool names normalized in config.

## [v2.2.1] - 2026-08-21

### Added
- Xbox ISO detection via magic strings at known offsets.
- `THANKS.md`.

### Changed
- Detector and converter refactors; scrollable settings card.

## [v2.2.0] - 2026-08-20

### Added
- Per-job progress bar and CHD info panel.
- Privacy policy.

### Changed
- Project renamed to OpenROM.
- Release workflow refactored for versioning/packaging; CLI path fixed.

### Fixed
- Executable permissions.

## [v2.1.0] - 2026-08-20

### Added
- OpenROM CLI for universal ROM compression.
- File-detection result caching.
- Drag-and-drop unavailable notice.
- `FUNDING.yml` (GitHub Sponsors, Patreon).

### Changed
- License changed to GPL v3 + Commons Clause.
- Refined file processing and UI updates.

## [v2.0.5] - 2026-08-18

### Added
- Terminal log UI with clear button.
- Output folder selection in Settings.

### Changed
- README: SourceForge badge/download links, feature list and screenshot.

### Removed
- `--windowed` option from the PyInstaller/release build.

## [v2.0.0] - 2026-08-18

### Added
- First tagged release (development since 2026-08-07): CustomTkinter desktop app with a dark two-column layout.
- Complete conversion matrix: ISO, BIN, CUE, GDI, IMG, CHD, CSO, ZSO, ECM and XISO.
- Native menu bar, manual input/output overrides and configurable tool paths.
- Live terminal output and file logging in `logs/`; config-directory logging.
- Automatic CUE generation for BIN files and automatic ECM output detection.
- GitHub API update checker.
- USDT TRC20 donation QR code in About.
- Windows, Linux and macOS (x86_64/arm64) build assets.

### Fixed
- Extension detection and ECM output naming.
