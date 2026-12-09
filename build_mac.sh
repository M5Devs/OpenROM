#!/usr/bin/env bash
set -e

if [ -d "bins" ]; then
  echo "=== Verifying OpenROM-bins checksums ==="
  (cd bins && (tr -d '\r' < checksums.sha256 | sha256sum -c - || tr -d '\r' < checksums.sha256 | shasum -a 256 -c -))
fi

echo "=== Building OpenROM C++ Core ==="
cmake -S core -B core/build -DCMAKE_BUILD_TYPE=Release
cmake --build core/build --parallel
export OPENROM_CORE_LIB="$PWD/core/build/libopenrom.dylib"

echo "=== Building OpenROM Flutter UI ==="
cd gui
flutter pub get
flutter build macos --release
cd ..

echo "=== Build Complete ==="
