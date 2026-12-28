#!/usr/bin/env bash
set -euo pipefail

if [[ -d bins ]]; then
  echo "=== Verifying OpenROM-bins checksums ==="
  (cd bins && tr -d '\r' < checksums.sha256 | shasum -a 256 -c -)
fi

echo "=== Building OpenROM Qt Widgets UI and C++ Core ==="
cmake -S gui -B gui/build -DCMAKE_BUILD_TYPE=Release -DOPENROM_QT_MAJOR="${OPENROM_QT_MAJOR:-5}"
cmake --build gui/build --parallel

echo "=== Build complete: gui/build/OpenROM-GUI.app ==="
