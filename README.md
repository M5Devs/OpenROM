<p align="center">
  <img src="assets/icons/OpenROM-Banner.jpeg" alt="OpenROM Banner" width="100%"/>
</p>

<h1 align="center">⬡ OpenROM</h1>
<p align="center"><b>Universal Retro Gaming Toolkit</b> — by M5 Dev</p>

<p align="center">
  <a href="LICENSE"><img src="https://img.shields.io/badge/License-GPL%20v3-blue.svg"/></a>
  <a href="https://sourceforge.net/projects/openrom/files/latest/download"><img src="https://img.shields.io/sourceforge/dt/openrom.svg?color=2ea043&logo=sourceforge"/></a>
  <img src="https://img.shields.io/badge/platform-Windows%20%7C%20Linux%20%7C%20macOS-cyan"/>
  <a href="https://github.com/M5Devs/OpenROM/releases/latest"><img src="https://img.shields.io/github/v/release/M5Devs/OpenROM"/></a>
  <a href="https://github.com/M5Devs/OpenROM/releases/latest"><img src="https://img.shields.io/github/downloads/M5Devs/OpenROM/total"/></a>
  <a href="https://sourceforge.net/projects/openrom/files/latest/download"><img src="https://img.shields.io/sourceforge/dm/openrom.svg?color=1f6feb&logo=sourceforge"/></a>
<a title="Crowdin" target="_blank" href="https://crowdin.com/project/openrom"><img src="https://badges.crowdin.net/openrom/localized.svg"></a>
  <a href="SECURITY.md">
  <img src="https://img.shields.io/badge/Security-Policy-green.svg" alt="Security Policy">
  <a href="https://deepwiki.com/M5Devs/OpenROM"><img src="https://deepwiki.com/badge.svg" alt="Ask DeepWiki"></a>
    <a href="https://discord.gg/FYEjpcFYXc" target="_blank">
  <img src="https://img.shields.io/badge/Discord-M5%20Dev-5865F2?style=flat&logo=discord&logoColor=white" alt="M5 Dev Discord" />
</a>

</p>

---

> 🎮 Meet **ROMeo** — OpenROM's official mascot. Your friendly pixel-art cartridge companion for all things ROM.

OpenROM is a free, open-source **Universal Retro Gaming Toolkit** — one app to replace every fragmented ROM tool out there. Convert, patch, compress, clean, and manage your ROM collection with a modern **Qt Widgets desktop UI**, real-time terminal logging, smart platform detection, and a full headless CLI for automation — with optional online features that are always opt-in.

---

## ⬇️ Download

<a href="https://alternativeto.net/software/openrom/about/?utm_source=badge&utm_medium=referral" target="_blank">
  <img src="https://alternativeto.net/static/badges/badge-compact-dark.svg"
       alt="OpenROM | AlternativeTo"
       width="171" height="58"
       style="width: 171px; height: 58px;" />
</a>

<a href="https://get.microsoft.com/installer/download/9mtfn564p8j3?referrer=appbadge" target="_self" >
  <img src="https://get.microsoft.com/images/en-us%20dark.svg" width="200"/>
</a>

**[Download every build at openrom.dpdns.org/download](https://openrom.dpdns.org/download)** — Windows 7 SP1–11, Linux and macOS, with live sizes and SHA-256 checksums.

[![Open in winstall](https://winstall.app/badge.svg)](https://winstall.app/apps/M5Dev.OpenROM)

| Platform | GitHub Release | SourceForge Mirror |
|----------|---------------|-------------------|
| 🪟 Windows (Installer) | [Windows Setup (.exe)](https://github.com/M5Devs/OpenROM/releases/latest) | [Mirror](https://sourceforge.net/projects/openrom/files/latest/download) |
| 🪟 Windows (Portable) | [Windows Portable (.zip)](https://github.com/M5Devs/OpenROM/releases/latest) | [Mirror](https://sourceforge.net/projects/openrom/files/latest/download) |
| 🪟 Windows (Microsoft Store) | [Get it from Microsoft Store](https://apps.microsoft.com/detail/9MTFN564P8J3) (signed, auto-updating) | [All downloads](https://openrom.dpdns.org/download) |
| 🐧 Linux x86_64 | [Linux x86_64 AppImage](https://github.com/M5Devs/OpenROM/releases/latest) · [Core CLI ZIP](https://github.com/M5Devs/OpenROM/releases/latest) | [Mirror](https://sourceforge.net/projects/openrom/files/latest/download) |
| 🐧 Linux ARM64 | [Linux ARM64 AppImage](https://github.com/M5Devs/OpenROM/releases/latest) · [Core CLI ZIP](https://github.com/M5Devs/OpenROM/releases/latest) | [Mirror](https://sourceforge.net/projects/openrom/files/latest/download) |
| 🍎 macOS Apple Silicon | [macOS arm64 DMG](https://github.com/M5Devs/OpenROM/releases/latest) | [Mirror](https://sourceforge.net/projects/openrom/files/latest/download) |
| 🍎 macOS Intel | [macOS x86_64 DMG](https://github.com/M5Devs/OpenROM/releases/latest) | [Mirror](https://sourceforge.net/projects/openrom/files/latest/download) |

### 🪟 Windows (Winget)

Install the latest release from the Windows Package Manager:

```powershell
winget install M5Dev.OpenROM
```

Each release includes the **Qt Widgets GUI** (`OpenROM-GUI`), the **headless C++ CLI** (`openrom`), and an unsigned **MSIX** package for offline/sideload installation. The signed, auto-updating build is on the [Microsoft Store](https://apps.microsoft.com/detail/9MTFN564P8J3).

🌐 **Website:** [openrom.dpdns.org](https://openrom.dpdns.org/) — the project home page with the feature tour and Microsoft Store link.

⬇️ **Downloads:** [openrom.dpdns.org/download](https://openrom.dpdns.org/download) — every Windows, Linux and macOS build with live version, file sizes and SHA-256 checksums.

📖 **Guides & Docs:** [docs.openrom.dpdns.org](https://docs.openrom.dpdns.org/) — installation, format conversion, patching, CLI reference, Steam Deck and FAQs.

🛒 **Marketplace:** [store.openrom.dpdns.org](https://store.openrom.dpdns.org/) — community `.orplug` plugins and `.orskin` themes.

---

## 🎮 Features

### 🔁 ROM Conversion
- **Built-in conversion paths** — ISO, BIN, CUE, GDI, CDI, IMG, ECM, CHD, CSO, CISO, ZSO, RVZ, WIA, WBFS and GCZ. Xbox (XISO), Wii U (WUD/WUX/WUA), NKit and Sega Saturn SSP ship as community **`.orplug`** extensions.
- **Smart Platform Detection** — Magic byte detection for PS1, PS2, PSP, Xbox, GameCube, Wii, Dreamcast, Saturn, Sega CD — not size guessing.
- **Real CHD Header Parsing** — Reads actual CHD v4/v5 headers to determine CD vs DVD type accurately.
- **Correct CHD Codec Routing** — `createcd` for PS1/Dreamcast/Saturn/Sega CD, `createdvd` for PS2/GameCube/Wii/Xbox — never mixed up.
- **Auto CUE Generation** — Generates CUE sheets for standalone BIN files with correct track mode detection (MODE1/MODE2/AUDIO) via sector header inspection.
- **Integrity Verification** — Post-conversion CHD integrity check via `chdman verify`.
- **SIMD Mode (Turbo CHD)** — Optional x86_64 acceleration with `chdman-simd`
  (triple-buffer pipeline, runtime AVX2/SHA-NI and zlib-ng), with automatic SSE2
  and standard-`chdman` fallbacks. Off by default; see
  [docs/simd-mode.md](docs/simd-mode.md).

### 🕹️ Arcade / MAME Auditor
- **C++ MAME/Logiqx auditor** — stream-audits `mame.xml` or Logiqx DATs without loading them into memory.
- **BIOS, parent and CHD checks** — verifies required BIOS zips (`romof`), split-set parents for clones, and CHD disks beside the zip or in a `<machine>/<disk>.chd` folder.
- **CLI + GUI** — `openrom --audit-mame --dat mame.xml --folder /roms [--json]`, plus an **Arcade / MAME** tab with a library-health dashboard and per-game missing-chip details.

### 🩹 ROM Patching
- **10 patch formats** — IPS, IPS32, UPS, BPS, PPF, APS, EBP, DPS, xdelta3, **SSP (Sega Saturn)**. Dreamcast `.dcp` patches are handled by the **Dreamcast Toolkit (`dctool`)** Store plugin.
- **Auto format detection** — Drop a patch file and OpenROM detects the format automatically.
- **Checksum verification** — CRC32 integrity checks before and after patching with a detailed report.
- **Ignore checksum mode** — Force-apply patches even on modified ROMs.

> **Dreamcast tooling moved to a plugin.** IP.BIN editing, GDI inspection and
> `.dcp` patch build/apply now live in the **Dreamcast Toolkit (`dctool`)**
> `.orplug` Store plugin. Built-in `GDI → CHD` conversion remains unchanged.
> See [OpenROMs/dctool](https://github.com/OpenROMs/dctool) and the
> [Store listing](https://store.openrom.dpdns.org/plugins/dctool).

### 🗜️ Compression & Extraction
- **ZIP support** — Compress ROMs or entire folders with fast / normal / ultra presets. Needs nothing installed.
- **7Z support** — Compress and extract `.7z` archives (fast / normal / ultra) through an installed 7-Zip binary (`7zz`/`7z`), or one pointed to by `OPENROM_7Z`. Not bundled.
- **Smart skip** — Already-compressed formats (CHD, CSO, CISO, RVZ, 7Z…) are automatically skipped.
- **Batch extraction** — Extract ZIP and 7Z archives with progress tracking.
- **Delete source option** — Auto-clean source files after successful compression.

#### 7-Zip requirement
ZIP compression and extraction work with no external tools. 7Z compression and
extraction shell out to a 7-Zip binary:

- **Linux** — `sudo apt-get install p7zip-full` (or your distro's `p7zip` / `7zip` package).
- **macOS** — `brew install sevenzip` (provides `7zz`).
- **Windows** — install 7-Zip, or rely on the default `%ProgramFiles%\7-Zip\7z.exe` lookup.

The lookup order is `OPENROM_7Z` (an explicit path), then `7zz`, `7z`, `7za`,
`7zr` on `PATH`, then the Windows Program Files locations. If no binary is found,
7Z jobs fail with a clear message instead of throwing. Encrypted archives are
not supported and fail fast.

### 🧹 ROM Header Removal
- **Copier header detection and removal** for NES (iNES), SNES (SMC), Game Boy / GBC — with confidence rating (certain / likely).
- **Double-strip protection** — SNES internal header validation prevents stripping clean ROMs twice.
- **Auto backup** — Original ROM backed up as `.bak` before any modification. Existing backups are never overwritten.
- **Non-destructive** — Output written to a separate file; source untouched by default.

### 🗂️ Collection Utilities
- **M3U Playlist Generator** — Auto-generate M3U playlists for multi-disc games (PS1, Saturn, etc.).
- **BIN Merger** — Merge multi-track BIN files into a single BIN + CUE, with correct INDEX 00 pregap handling.
- **CUE Sheet Editor** — Open, edit, and save `.cue` files directly inside OpenROM.
- **Batch Processing** — Drop a whole folder, process everything at once.

### 🧹 1G1R Cleaner
- **1 Game 1 ROM** — filters duplicate titles in a folder using a regional priority order (`--1g1r`, `--priority`).
- **Multi-disc aware** — preserves Disc/CD tags and ignores companion files (`.cue`, `.m3u`, `.sav`).
- **Pre-release ranking** — prefers commercial releases over beta/proto/demo builds.

### 👁️ Watch Folder
- **Automatic conversion** — `--watch <folder> --output <folder> --format CHD` converts files as they arrive.
- **Size-stability debounce** — waits for a file to stop changing (`--settle-seconds`, default 3 s) before starting.
- **GUI tab** — live log, start/stop controls, and input/output folder pickers.

### 🏷️ ROM Renamer
- **No-Intro + Redump DAT support** — Import any DAT file from datomatic.no-intro.org or redump.org.
- **CRC32 matching** — Identifies ROMs by hash, not filename.
- **Dry run mode** — Preview renames before applying.
- **DAT library** — Import multiple DATs and OpenROM stores them locally for reuse.
- **Event-based streaming parser** — Parses DAT and MAME XML without building a full DOM tree, so multi-hundred-MB DATs stay memory-safe.
- **100% offline** — No network requests, no API keys.

### 📊 Queue & Preview
- **Queue Manager** — Drag to reorder conversion jobs before running. Clear completed jobs with one click.
- **Compression Preview** — See estimated output size before converting, based on format and compression level.

### 🎮 Emulator & Handheld Presets
- **One-click presets** — choose PCSX2 (PS2 → CHD, DVD mode), DuckStation
  (PS1 → CHD, CD mode + M3U), PPSSPP/Adrenaline (PSP → CSO), Dolphin
  (GameCube/Wii → RVZ), or EmuDeck / RetroDECK / Batocera auto layouts.
- **Per-console routing** — presets pick the right format, CHD media mode and
  folder layout automatically; the same rules are available in the GUI and the
  CLI (`--preset`, `--list-presets`).
- **Handheld Sync tab** — convert-on-copy only the games missing from an SD
  card, preview the storage estimate, optionally keep the RetroAchievements
  edition when duplicate titles exist, and verify every output before deleting
  a source.

### 🔎 ROM Hasher & Identification
- **Streaming hashes** — CRC32, MD5, SHA-1 and SHA-256 in a single pass over a 1 MiB buffer, even for multi-GB ISOs (`--hash`).
- **Hasheous lookup** — optional, key-free game identification by hash (`--identify`); off by default and only the file hash is sent.
- **GUI tab** — drag-and-drop, per-field copy buttons, and an illustrated Hasheous result card.

### 🖥️ UI & Workflow
- **Qt Widgets UI** — a dark, responsive interface with a slim icon rail, ROMeo mascot drop zone, ROM cards, platform badges, and real-time progress.
- **Themeable** — Swap between built-in themes (Gaming Dashboard, Cyberpunk, Terminal, Minimal) or create your own via JSON.
- **Real-time Terminal Log** — Live process output with timestamps, slides up during conversion.
- **Drag & Drop** — Native drag and drop for files and folders.
- **Full Headless CLI** — `openrom` for scripting and automation; the GUI links the same C++ engine directly.
- **12 Languages** — English, Arabic, German, Spanish, French, Italian, Japanese, Portuguese, Russian, Turkish, Chinese (Simplified) and Chinese (Traditional).
- **Privacy-first** — No telemetry, no analytics, no accounts. Optional online features (update checks, RetroAchievements) are opt-in and clearly disclosed.

### 🧩 Plugins & Extensions
- **`.orplug` extensions** — community routes and tools (XISO, WUD/WUX/WUA, NKit, SSP, CCI/ZAR) install without rebuilding the core.
- **Plugin Store** — live catalogue with search, categories, verified publishers and one-click install.
- **Visual Builder Studio** — scaffold, validate and pack `.orplug` projects from the GUI (`--plugin-init`, `--plugin-validate`, `--plugin-pack` in the CLI).
- **`openrom://` deep links** — `openrom://install/<id>` opens the store with a confirmation dialog; downloads are SHA-256 verified.

### 🌐 Online Features (Optional)
- **Auto-update check** — Checks GitHub on startup for a newer version. Disabled by default, enable in Settings.
- **RetroAchievements hash check** — Verifies if your ROM is supported before converting. Requires a free retroachievements.org account. Disabled by default.
- **Anonymous crash reports (Sentry)** — Strictly opt-in and off by default. Sends only the OpenROM version, OS/architecture, and anonymized stack traces. File paths, ROM names, usernames, and command-line arguments are scrubbed before sending. Enable or disable any time in Settings → Privacy. See [SECURITY.md](SECURITY.md) for the full policy.
- All online features are opt-in. No data is ever collected without explicit user consent.

---

## 🔁 Conversion Matrix

| Input | Output | Tool | Notes |
|-------|--------|------|-------|
| ISO | CHD | chdman | `createcd` for PS1/Dreamcast/Saturn/Sega CD, `createdvd` for PS2/GC/Wii/Xbox |
| ISO | CSO | maxcso | PSP / PS2 — always `--block=2048` for PSP/PSVita hardware |
| ISO | CISO | maxcso / nintool | PSP/PS2 via maxcso (2048-byte blocks); GameCube/Wii via `nintool convert` (2 MiB blocks) |
| ISO | ZSO | maxcso | PSP / PSVita — `--format=zso --block=2048 --use-lz4brute` |
| ISO | ECM | ecm | |
| ISO | RVZ | nintool | GameCube / Wii |
| BIN | CHD | chdman | Auto CUE if missing |
| BIN | ECM | ecm | |
| CUE | CHD | chdman | |
| GDI | CHD | chdman | Dreamcast |
| IMG | CHD | chdman | |
| CHD | ISO | chdman | |
| CHD | BIN/CUE | chdman | |
| CSO | ISO | maxcso | |
| CISO | ISO | maxcso / nintool | Detects PSP/PS2 vs GameCube/Wii from the CISO header |
| ZSO | ISO | maxcso | |
| ECM | ISO / BIN | unecm | Auto-detects output format |
| RVZ | ISO | nintool | GameCube / Wii |
| WIA | ISO | nintool | GameCube / Wii |
| WBFS | ISO | nintool | Wii |
| GCZ | ISO | nintool | GameCube / Wii |

---

## 🩹 Supported Patch Formats

| Format | Systems |
|--------|---------|
| IPS / IPS32 | NES, SNES, GBA, and most retro systems |
| UPS | Universal — any ROM |
| BPS | Universal — any ROM |
| PPF | PS1 / PS2 disc patches |
| APS (GBA) | Game Boy Advance |
| APS (N64) | Nintendo 64 |
| EBP | EarthBound / SNES |
| DPS | DOS / PC |
| xdelta3 / VCDIFF | Large ROMs, disc images, PS2, PSP |
| SSP (Sega Saturn Patcher) | Sega Saturn disc patches |

---

## 💻 CLI Usage

```bash
# Show all options
openrom --help

# Detect file format and platform
openrom --detect game.iso

# Convert a single file
openrom --input game.iso --format CHD

# Batch convert a folder
openrom --folder /roms/ --format CHD --compression Max

# Convert with verification
openrom --input game.iso --format CHD --verify

# One-click presets (GUI and CLI share the same rules)
openrom --list-presets
openrom --convert "PS2 Game.iso" --preset pcsx2 --output /roms/ps2
openrom --convert "PS1 Game.cue" --preset duckstation --output /roms/ps1

# Convert-on-copy only the missing games to an SD card
openrom --sync-handheld /roms /media/sd --frontend emudeck --preset emudeck --dry-run
openrom --sync-handheld /roms /media/sd --frontend emudeck --preset emudeck --verify-after

# Convert to ZSO (PSP / PS Vita Adrenaline-safe)
openrom --input game.iso --format ZSO

# Convert to CISO (PSP/PS2 or GameCube/Wii, chosen from the ISO header)
openrom --input game.iso --format CISO

# Force CD/DVD routing for an unrecognized image
openrom --input unknown.img --format CHD --media cd

# Choose the CD-audio codec for CHD
openrom --input game.cue --format CHD --audio-codec flac

# Use the optional x86_64 chdman-simd accelerator (falls back safely)
openrom --input game.iso --format CHD --simd
openrom --input game.iso --format CHD --no-simd   # force standard chdman

# Audit a MAME / Logiqx collection (BIOS, parent and CHD checks)
openrom --audit-mame --dat mame.xml --folder /roms --json

# Watch a folder and convert new files automatically
openrom --watch /inbox --output /out --format CHD --settle-seconds 10

# Build a 1G1R set with a regional priority order
openrom --1g1r /roms --priority "USA,Europe,Japan"

# Generic ROM patching (IPS, BPS, UPS, etc.) is supported via the OpenROM GUI
# Dreamcast DCP/IP.BIN/GDI tooling is available in the dctool Store plugin.

# Compress to ZIP
openrom --compress game.iso --format zip --level ultra

# Remove ROM header
openrom --remove-header game.smc

# Generate M3U for multi-disc game
openrom --m3u /roms/Metal\ Gear\ Solid/

# Generate a CUE for a BIN, or merge a multi-track CUE
openrom --generate-cue game.bin
openrom --merge-bins game.cue

# DAT library and renamer
openrom --import-dat nointro.dat
openrom --list-dats
openrom --scan-roms /roms
openrom --rename-roms /roms --dry-run

# Plugin management
openrom --list-plugins
openrom --install-plugin ./my-tool.orplug
openrom --remove-plugin my-tool

# Verify a CHD
openrom --input game.chd --verify-only

# Hash a ROM (CRC32 / MD5 / SHA-1 / SHA-256)
openrom --hash game.iso
openrom --json --hash game.iso
openrom --json --hash game.iso --identify

# Plugin developer tooling (orplug-builder)
openrom --plugin-init ./my-tool --name "My Tool" --id my-tool --category Utility
openrom --plugin-validate ./my-tool
openrom --plugin-pack ./my-tool --out ./my-tool-1.0.0.orplug

# Resolve an openrom:// deep link (store install links)
openrom --deeplink "openrom://install/my-tool"

# JSON output (for scripting and integrations)
openrom --json --detect game.iso
```

### 🛠️ Visual Plugin Builder (GUI)

The Plugins screen ships a **Create / Studio** tab that wraps the same
`orplug-builder` engine: scaffold a plugin, fill in the manifest, attach a
binary per platform (SHA-256 is computed automatically), validate, then pack
to `.orplug` and copy the marketplace JSON entry — all without leaving the app.
Projects are plain folders, so a plugin started in the GUI can be finished
from the CLI (and vice versa).

The `plugin.json` and `skin.json` formats — JSON Schemas, reference docs and
working examples — are specified in
[**OpenROMs/manifests**](https://github.com/OpenROMs/manifests).

### 🔗 `openrom://` links

OpenROM registers the `openrom://` URL scheme on Windows (NSIS registry),
Linux (Flatpak `.desktop` `x-scheme-handler`), and macOS (`CFBundleURLTypes`).
`openrom://install/<plugin-id>` opens the storefront with a confirmation
dialog; the download is still verified against the published SHA-256 before
anything is installed.

---

## 🎨 Themes

OpenROM ships with 4 built-in themes and supports fully custom themes via JSON files in the `themes/` folder:

| Theme | Description |
|-------|-------------|
| `default.json` | Gaming Dashboard — dark navy, red accent |
| `cyberpunk.json` | Neon on black |
| `terminal.json` | Green on black, monospace |
| `minimal.json` | Clean light mode |

Create your own theme by copying any JSON file and editing the color values.

---

## 🛠️ Bundled Tools

All tools are open source and verifiable. See [SECURITY.md](SECURITY.md) for SHA256 checksums.

| Tool | Purpose | License |
|------|---------|---------| 
| **chdman** | CHD conversion (MAME) | GPL v2 |
| **maxcso** | CSO/ZSO compression | ISC |
| **ecm / unecm** | ECM compression | GPL v2 |
| **nintool** | GameCube / Wii formats | GPL v2 |
| **xdelta3** | xdelta/VCDIFF patching | Apache 2.0 |

> Xbox (XISO), Wii U (WUD/WUX/WUA), NKit and Sega Saturn SSP support ship as
> community **`.orplug` extensions** from the OpenROM Extension Store.

---

## 🚀 Building from Source

### Requirements
- **C++17 compiler** and **CMake 3.16+**
- **Qt 5.15 or Qt 6** with Widgets, Network, LinguistTools and Test modules
- **Sentry transport (Linux):** `libcurl4-openssl-dev`
- **Linux headless tests:** `xvfb`
- **7Z support (optional):** `p7zip-full` (`7z`) on Linux, `sevenzip` (`7zz`) on macOS, or 7-Zip on Windows

### Build and run the Qt UI from source
```bash
git clone https://github.com/M5Devs/OpenROM
cd OpenROM

# Configure and build the Qt Widgets app and linked C++ core
cmake -S gui -B gui/build -DCMAKE_BUILD_TYPE=Release -DOPENROM_QT_MAJOR=5
cmake --build gui/build --parallel

# Run (Linux)
./gui/build/OpenROM-GUI
```

Use `-DOPENROM_QT_MAJOR=6` to build with Qt 6. The GUI links directly to the
core library and keeps conversion work off the UI thread.

The build fetches `getsentry/sentry-native` (0.17.8) for opt-in crash
reporting. `OPENROM_SENTRY_DSN` defaults to empty, so local builds never
initialize Sentry and make no network calls. Release builds pass the DSN at
configure time, for example
`-DOPENROM_SENTRY_DSN="https://<key>@<org>.ingest.sentry.io/<project>"`.

### Build release packages
```bash
# Windows
build_windows.bat

# Linux
./build_linux.sh

# macOS
./build_mac.sh
```

---

## 🗺️ Roadmap

- [x] Flutter UI rewrite (v2.5.0)
- [x] Magic byte platform detection
- [x] CHD header parsing
- [x] Theme system
- [x] ROM Patcher — IPS, BPS, UPS, xdelta3, PPF, SSP and more (v2.5.5)
- [x] ZIP compression & extraction (no external tools needed)
- [x] 7Z compression & extraction (requires an installed 7-Zip — `7zz`/`7z`, or `OPENROM_7Z`; not bundled)
- [x] ROM header removal — NES, SNES, GB/GBC
- [x] M3U playlist generator
- [x] NKit / WUD / WUX support (v3.0.0; now a community `.orplug` extension)
- [x] SSP Sega Saturn Patcher (v3.0.0; SSP builder in v3.7.0)
- [x] Linux ARM64 builds (v2.8.0)
- [x] CUE Sheet Editor (v3.0.0)
- [x] Queue Manager + Compression Preview (v3.0.0)
- [x] ROM Renamer — No-Intro + Redump DAT support (v3.0.0)
- [x] Dreamcast IP.BIN/GDI/DCP tooling (v3.0.0–v3.7.0; now the `dctool` Store plugin)
- [x] maxcso ARM64 build
- [x] RetroAchievements hash verification (v3.8.0)
- [x] WUA support, CHD audio codec selection and 1G1R filter (v3.9.0)
- [x] Plugins (`.orplug` engine + Store) (v3.9.5)
- [x] Streamed ROM Hasher + `orplug-builder` CLI (v3.9.9)
- [x] Desktop-only build, `.orskin` bundles, Plugin Builder Studio and `openrom://` links (v4.0.0)
- [x] Hasheous lookup, Watch Folder, space-saved metrics and `.orskin` v2 (v4.1.0)
- [x] MAME / arcade auditor (BIOS/parent/CHD) and ZSO output (v4.1.1)

---

## 🤝 Contributing

Contributions are welcome! Read [CONTRIBUTING.md](CONTRIBUTING.md) for guidelines on bug reports, feature requests, and pull requests.

---

## 🙏 Third-party Credits

Parts of OpenROM are inspired by or derived from the following third-party projects:

- **DevYukine/rom-converto** (MIT License) — magic-byte detection patterns, matchers/converters, `--verify-after` and `--delete-source` CLI semantics, and platform-specific output naming. See [DevYukine/rom-converto](https://github.com/DevYukine/rom-converto).
- **marcrobledo/RomPatcher.js** (GPL-3.0) — reference for the RUP (Ninja2), PMSR, classic XDelta1 and BSDiff patch formats. See [marcrobledo/RomPatcher.js](https://github.com/marcrobledo/RomPatcher.js).
- **btimofeev/UniPatcher** (GPL-3.0) — reference for checksum fixers (SNES/GB/GBA/Mega Drive/SMS/N64) and header injection. See [btimofeev/UniPatcher](https://github.com/btimofeev/UniPatcher).
- **bzip2 1.0.8** (BSD-style) — bundled decompressor/compressor used by the BSDiff patcher, vendored under `core/third_party/bz2/`. See [bzip2](https://sourceware.org/bzip2/).

Package repository hosting is graciously provided by [Cloudsmith](https://cloudsmith.com).

## 🧪 Testing

This project is tested with BrowserStack.

Cross-browser and real-device testing is provided by [BrowserStack](https://browserstack.com).



## 📄 License

OpenROM is licensed under the **GNU General Public License v3.0 (GPL v3)** — a free, copyleft license approved by the Open Source Initiative.

| | |
|---|---|
| ✅ | Free to use personally and commercially |
| ✅ | Free to study, modify, and distribute |
| ✅ | Forks must remain open source under GPL v3 |
| ✅ | Listed on Flathub, Linux distros, and OSI-compliant repos |

See [LICENSE](LICENSE) for the full license text.
