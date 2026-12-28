# OpenROM Developer Onboarding

OpenROM is a ROM conversion, patching, auditing and management toolkit. The
desktop frontend is a native Qt Widgets application linked directly to the
C++17 core library.

## Repository layout

| Path | Purpose |
|---|---|
| `core/` | C++17 shared library, C ABI, CLI and core tests. |
| `gui/` | Qt Widgets application, CMake project, resources and QTest suite. |
| `gui/src/` | Main window, core bridge and workers, tools, patcher, plugins, settings and themes. |
| `gui/i18n/` | Canonical Qt TS catalogs for twelve supported locales. |
| `scripts/check_qt_translations.py` | Verifies locale and placeholder parity. |
| `themes/`, `assets/` | Theme definitions, icons and app assets. |
| `.github/workflows/` | Quality, cross-platform package and release workflows. |

`gui/CMakeLists.txt` adds `core/` as a CMake subdirectory and links to the
`openrom` library directly. CPU-heavy operations run on worker threads so
widgets stay responsive. Do not route GUI operations through a CLI subprocess.

## Build prerequisites

Install a C++17 compiler, CMake 3.16+, and Qt Widgets, Network,
LinguistTools and Test modules. Both Qt 5.15 and Qt 6 are supported. Linux
headless tests additionally need `xvfb`.

## Build and test

```bash
# Core library, CLI and tests
cmake -S core -B core/build -DCMAKE_BUILD_TYPE=Release
cmake --build core/build --parallel
ctest --test-dir core/build --output-on-failure

# Qt 5 GUI and QTests
python3 scripts/check_qt_translations.py
cmake -S gui -B gui/build -DCMAKE_BUILD_TYPE=Release -DOPENROM_QT_MAJOR=5
cmake --build gui/build --parallel
xvfb-run -a ctest --test-dir gui/build --output-on-failure
```

Set `-DOPENROM_QT_MAJOR=6` to configure against Qt 6. The quality workflow
builds and tests both Qt majors. Windows builds target Windows 7 SP1 using
`_WIN32_WINNT=0x0601`; the frontend is Widgets/QSS-only for legacy GPU support.

Local convenience scripts are `build_linux.sh`, `build_mac.sh` and
`build_windows.bat`. They configure and build the Qt application and its core
dependency; they do not produce release packages.

## Qt UI and translations

The main shell and pages are in `gui/src/`. Reuse existing core bridge and
worker patterns for long-running work. Use `tr(...)` for visible UI strings.
The canonical translations live in `gui/i18n/openrom_<locale>.ts` for `en`,
`ar`, `de`, `es`, `fr`, `it`, `ja`, `pt`, `ru`, `tr`, `zh` and `zh_TW`. Run the translation checker
after updating catalogs; it enforces 469 shared strings and placeholder
consistency. Arabic selection enables RTL layout.

## Core development guardrails

- Keep `core/` headless and independent of Qt.
- Preserve `--block=2048` for CSO/ZSO output and keep their format-specific
  compression options separate.
- CUE `INDEX` timestamps are relative to their own `FILE`; preserve indexes
  when merging multi-BIN sets.
- Route CD and DVD media accurately; unknown media requires an explicit
  override.
- Plugin execution must be shell-free, directory-contained and SHA-256
  verified. Archive extraction must reject path traversal.

See [AGENTS.md](../AGENTS.md) for additional domain invariants and repository
change/release safety rules.
