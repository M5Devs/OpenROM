@echo off
setlocal

if exist bins (
    echo === Verifying OpenROM-bins checksums ===
    pushd bins
    powershell -NoProfile -Command "$ErrorActionPreference = 'Stop'; Get-Content checksums.sha256 | ForEach-Object { $parts = $_ -split '  '; if ($parts.Length -eq 2) { $expected = $parts[0].Trim(); $file = $parts[1].Trim(); if (-not (Test-Path $file)) { throw \"Missing $file\" }; if ((Get-FileHash -Algorithm SHA256 $file).Hash.ToLower() -ne $expected) { throw \"Checksum mismatch: $file\" } } }"
    if errorlevel 1 (
        popd
        exit /b 1
    )
    popd
)

echo === Building OpenROM Qt Widgets UI and C++ Core ===
if "%OPENROM_QT_MAJOR%"=="" set OPENROM_QT_MAJOR=5
cmake -S gui -B gui\build -DCMAKE_BUILD_TYPE=Release -DOPENROM_QT_MAJOR=%OPENROM_QT_MAJOR%
if errorlevel 1 exit /b 1
cmake --build gui\build --config Release --parallel
if errorlevel 1 exit /b 1

echo === Build complete: gui\build\Release\OpenROM-GUI.exe ===
endlocal
