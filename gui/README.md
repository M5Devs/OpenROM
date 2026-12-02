# OpenROM GUI (`gui/`)

Flutter desktop frontend for [OpenROM](../README.md). The GUI is a thin
presentation layer over the pure-Dart engine in [`core/`](../core): it detects
files, builds conversion jobs, and streams JSON progress from the compiled
`openrom-core` binary through `lib/services/core_bridge.dart`.

## Run

```bash
flutter pub get
flutter run -d linux    # or windows / macos
```

The GUI looks for `openrom-core` next to its executable, then on `PATH`. For
local development, build it from `core/`:

```bash
cd ../core
dart pub get
dart compile exe bin/openrom.dart -o ../openrom-core
```

## Verify

```bash
dart format --output=none --set-exit-if-changed .
flutter analyze --no-fatal-infos
flutter test
```

On Linux, `flutter test` needs GTK/X11 headers for `window_manager`'s
`cnativeapi` native asset:

```bash
sudo apt-get install -y libgtk-3-dev libx11-dev libxi-dev clang pkg-config
```

See [AGENTS.md](../AGENTS.md) for architecture, localization, and release
conventions, and [docs/DEVELOPER_ONBOARDING.md](../docs/DEVELOPER_ONBOARDING.md)
for the full walkthrough.
