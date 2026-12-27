# Contributing to OpenROM

Thanks for helping improve OpenROM. Bug reports, documentation fixes,
translations and code contributions are welcome.

## Reporting issues

Include your operating system/version, OpenROM version, reproducible steps,
expected and actual behavior, and relevant logs. Search existing issues first.

## Pull requests

1. Create a focused branch from `main`.
2. Keep changes scoped and add regression coverage for behavior changes.
3. Run the core and/or Qt checks documented in [AGENTS.md](AGENTS.md).
4. Open a pull request against `main` with a clear description and test notes.

## Where to make changes

| Area | Location |
|---|---|
| Format detection and conversion | `core/src/detector.cpp`, `core/src/converter.cpp` |
| Native API and CLI | `core/src/c_api.cpp`, `core/src/cli.cpp` |
| Qt desktop UI | `gui/src/` |
| Qt widgets tests | `gui/tests/` |
| Core tests | `core/tests/` |
| Translation catalogs | `gui/i18n/openrom_<locale>.ts` |
| Build and release workflows | `.github/workflows/` |

Keep the core independent of GUI libraries. The Qt app links to the C++ core
library directly; long-running operations belong on worker threads. Preserve
Windows 7 SP1 support and Qt 5.15/Qt 6 compatibility. See
[DEVELOPER_ONBOARDING.md](docs/DEVELOPER_ONBOARDING.md) for build instructions
and [TRANSLATORS.md](TRANSLATORS.md) for localization.

## Adding a conversion format

Update the relevant C++ detector/converter modules and add focused tests in
`core/tests/`. Preserve media routing, format-specific compression options,
and existing regression guarantees documented in [AGENTS.md](AGENTS.md).

## Code and safety

- Keep archive extraction traversal-safe.
- Keep plugin actions shell-free, contained and integrity-verified.
- Do not add secrets or generated build artifacts.
- Update translations consistently and run
  `python3 scripts/check_qt_translations.py`.
