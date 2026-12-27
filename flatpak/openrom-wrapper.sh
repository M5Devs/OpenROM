#!/bin/bash
# OpenROM Flatpak launcher
export PATH="/app/bin:$PATH"
export LD_LIBRARY_PATH="/app/lib:/app/bin${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
export QT_QPA_PLATFORM_PLUGIN_PATH="/app/plugins"
exec /app/bin/OpenROM-GUI "$@"
