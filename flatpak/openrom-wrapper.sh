#!/bin/bash
# OpenROM Flatpak launcher
export PATH="/app/bin:$PATH"
exec /app/bin/OpenROM-GUI "$@"
