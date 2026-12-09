// OpenROM — Universal ROM Compression Suite
// M5 Dev | GPL v3

import 'dart:io';

import 'package:path/path.dart' as p;

import '../ffi/openrom_ffi_service.dart';

const String appName = 'OpenROM';

/// Resolves the per-user OpenROM configuration directory.
String getDirectoryConfig() {
  String path;
  if (Platform.isWindows) {
    final base = Platform.environment['APPDATA'] ??
        Platform.environment['USERPROFILE'] ??
        '';
    path = p.join(base, appName);
  } else if (Platform.isMacOS) {
    final home = Platform.environment['HOME'] ?? '';
    path = p.join(home, 'Library', 'Application Support', appName);
  } else {
    final xdg = Platform.environment['XDG_CONFIG_HOME'];
    final base = (xdg != null && xdg.isNotEmpty)
        ? xdg
        : p.join(Platform.environment['HOME'] ?? '', '.config');
    path = p.join(base, appName.toLowerCase());
  }
  Directory(path).createSync(recursive: true);
  return path;
}

String get configFile => p.join(getDirectoryConfig(), 'config.json');

void ensureExecutable(String filePath) {
  if ((Platform.isLinux || Platform.isMacOS) && File(filePath).existsSync()) {
    try {
      Process.runSync('chmod', ['+x', filePath]);
    } catch (_) {}
  }
}

/// Resolves a tool binary using the C++ core's bundled-tool lookup.
///
/// The C++ implementation applies the same precedence as the former Dart
/// core: config override, bundled `assets/<os>[/<arch>]`, then PATH.
String getToolPath(String tool) =>
    OpenRomFfiService.instance.toolPathSync(tool);
