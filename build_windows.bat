@echo off
if exist bins (
    echo === Verifying OpenROM-bins checksums ===
    pushd bins
    powershell -Command "Get-Content checksums.sha256 | ForEach-Object { $line = $_; $parts = $line -split '  '; if ($parts.Length -eq 2) { $hash = $parts[0].Trim(); $file = $parts[1].Trim(); if (Test-Path $file) { $actual = (Get-FileHash -Algorithm SHA256 $file).Hash.ToLower(); if ($actual -ne $hash) { Write-Error 'Checksum mismatch'; throw 'Checksum error' } } } }"
    popd
    if errorlevel 1 goto fail
)
echo === Building OpenROM C++ Core ===
cmake -S core -B core\build -DCMAKE_BUILD_TYPE=Release
cmake --build core\build --config Release --parallel
set OPENROM_CORE_LIB=%CD%\core\build\Release\openrom.dll

echo === Building OpenROM Flutter UI ===
cd gui
call flutter pub get
call flutter build windows --release
cd ..

echo === Build Complete ===

goto ok
:fail
call
:ok
