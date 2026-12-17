// OpenROM — Universal ROM Compression Suite
// M5 Dev | GPL v3

import 'dart:io';

/// True when this process runs inside a Flatpak sandbox.
bool get isFlatpak => Platform.isLinux && File('/.flatpak-info').existsSync();

/// Whether [path] can be resolved and read by the current process.
///
/// Inside Flatpak, a path hidden by the sandbox is indistinguishable from a
/// missing path, so callers use this to offer Flatseal guidance instead of
/// failing silently.
bool isPathReadable(String path) {
  final type = FileSystemEntity.typeSync(path, followLinks: true);
  if (type == FileSystemEntityType.notFound) return false;
  try {
    if (type == FileSystemEntityType.directory) {
      Directory(path).listSync().take(1).toList();
    } else if (type == FileSystemEntityType.file) {
      File(path).openSync().closeSync();
    }
    return true;
  } on FileSystemException {
    return false;
  }
}

/// Paths from [paths] that the sandbox cannot read.
List<String> sandboxBlockedPaths(List<String> paths, {bool? flatpak}) {
  if (!(flatpak ?? isFlatpak)) return const [];
  return paths.where((path) => !isPathReadable(path)).toList();
}
