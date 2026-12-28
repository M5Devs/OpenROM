# OpenROM Qt Widgets UI

The legacy-friendly Qt Widgets client links directly to the C++17 `openrom`
library. Qt 5.15 is the preferred Windows 7 SP1 build; the same CMake project
also supports Qt 6. The interface uses Widgets and QSS rather than QML/OpenGL.

Configure, build, and run the headless tests from the repository root:

```sh
cmake -S gui -B gui/build -DCMAKE_BUILD_TYPE=Release -DOPENROM_QT_MAJOR=5
cmake --build gui/build --parallel
xvfb-run -a ctest --test-dir gui/build --output-on-failure
```

Run the same configure command with `-DOPENROM_QT_MAJOR=6` to use Qt 6.
Qt TS catalogs in `i18n/` are canonical and compile to `.qm` files during the
build. Check all twelve locale catalogs after editing:

```sh
python3 scripts/check_qt_translations.py
```

The `.qm` translations are built with Qt LinguistTools. The optional wallpaper
layer is off by default; animated wallpapers and other heavy effects are not
enabled.

The Tools hub, Handheld Sync and Patcher screens call the `openrom` C ABI from
background Qt workers. Tool operations include archive management, disc
playlist/CUE/BIN utilities, header/checksum and byte-order tools, hashing,
DAT-based cleanup/auditing and watch folders. Handheld Sync supports a dry-run
storage estimate before conversion; patch workflows include ordered patch
queues and batch patch creation.
