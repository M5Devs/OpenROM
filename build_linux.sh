#!/usr/bin/env bash
set -e

if [ -d "bins" ]; then
  echo "=== Verifying OpenROM-bins checksums ==="
  (cd bins && tr -d '\r' < checksums.sha256 | sha256sum -c -)
fi

echo "=== Building OpenROM C++ Core ==="
cmake -S core -B core/build -DCMAKE_BUILD_TYPE=Release
cmake --build core/build --parallel
export OPENROM_CORE_LIB="$PWD/core/build/libopenrom.so"

echo "=== Building OpenROM Flutter UI ==="
cd gui
flutter pub get
flutter build linux --release
cd ..

echo "=== Build Complete ==="
