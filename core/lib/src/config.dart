// OpenROM — Universal ROM Compression Suite
// M5 Dev | GPL v3

import 'dart:convert';
import 'dart:ffi' show Abi;
import 'dart:io';

import 'package:path/path.dart' as p;

const String appName = 'OpenROM';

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

Map<String, dynamic>? _configCache;

void ensureExecutable(String filePath) {
  if ((Platform.isLinux || Platform.isMacOS) && File(filePath).existsSync()) {
    try {
      Process.runSync('chmod', ['+x', filePath]);
    } catch (_) {}
  }
}

String getDefaultBundledPath(String tool) {
  final String baseDir;
  final exeDir = File(Platform.resolvedExecutable).parent.path;

  if (Directory(p.join(exeDir, 'assets')).existsSync()) {
    baseDir = exeDir;
  } else if (Directory(p.join(Directory.current.path, 'assets')).existsSync()) {
    baseDir = Directory.current.path;
  } else {
    var current = Directory(exeDir);
    String? found;
    for (int i = 0; i < 3; i++) {
      if (Directory(p.join(current.path, 'assets')).existsSync()) {
        found = current.path;
        break;
      }
      current = current.parent;
    }
    baseDir = found ?? Directory.current.path;
  }

  final String archFolder;
  final archStr =
      '${Platform.version} ${Platform.operatingSystem}'.toLowerCase();
  if (archStr.contains('aarch64') || archStr.contains('arm64')) {
    archFolder = 'arm64';
  } else {
    archFolder = 'x86_64';
  }

  final winNames = {
    'chdman': 'chdman.exe',
    'chdman-simd': 'chdman-simd.exe',
    'ecm': 'ecm.exe',
    'unecm': 'unecm.exe',
    'maxcso': 'maxcso.exe',
    'nintool': 'nintool.exe',
    'xdelta3': 'xdelta3.exe',
  };

  final unixNames = {
    'chdman': 'chdman',
    'chdman-simd': 'chdman-simd',
    'ecm': 'ecm',
    'unecm': 'unecm',
    'maxcso': 'maxcso',
    'nintool': 'nintool',
    'xdelta3': 'xdelta3',
  };

  String bundled;
  if (Platform.isWindows) {
    final fname = winNames[tool] ?? '$tool.exe';
    bundled = p.join(baseDir, 'assets', 'windows', archFolder, fname);
    if (!File(bundled).existsSync()) {
      bundled = p.join(baseDir, 'assets', 'windows', fname);
    }
  } else if (Platform.isMacOS) {
    final fname = unixNames[tool] ?? tool;
    bundled = p.join(baseDir, 'assets', 'macos', archFolder, fname);
    if (!File(bundled).existsSync()) {
      bundled = p.join(baseDir, 'assets', 'macos', fname);
    }
  } else {
    final fname = unixNames[tool] ?? tool;
    bundled = p.join(baseDir, 'assets', 'linux', archFolder, fname);
    if (!File(bundled).existsSync()) {
      bundled = p.join(baseDir, 'assets', 'linux', fname);
    }
  }

  if (File(bundled).existsSync()) {
    ensureExecutable(bundled);
    return bundled;
  }

  final fallback =
      Platform.isWindows ? (winNames[tool] ?? tool) : (unixNames[tool] ?? tool);
  ensureExecutable(fallback);
  return fallback;
}

const Map<String, dynamic> defaultConfig = {
  'chdman': '',
  'chdman-simd': '',
  'maxcso': '',
  'ecm': '',
  'unecm': '',
  'nintool': '',
  'xdelta3': '',
  'simd': false,
};

Map<String, dynamic> loadConfig() {
  if (_configCache != null) return _configCache!;
  final file = File(configFile);
  if (file.existsSync()) {
    try {
      final content = file.readAsStringSync();
      final Map<String, dynamic> config = jsonDecode(content);
      for (final entry in defaultConfig.entries) {
        if (!config.containsKey(entry.key)) {
          config[entry.key] = entry.value;
        }
      }
      _configCache = config;
      return _configCache!;
    } catch (_) {}
  }
  _configCache = Map<String, dynamic>.from(defaultConfig);
  return _configCache!;
}

bool saveConfig(Map<String, dynamic> config) {
  try {
    final file = File(configFile);
    file.writeAsStringSync(
      const JsonEncoder.withIndent('    ').convert(config),
    );
    _configCache = null;
    return true;
  } catch (e) {
    stderr.writeln('[OpenROM] Warning: Could not save config: $e');
    return false;
  }
}

String getToolPath(String tool) {
  final config = loadConfig();
  final val = config[tool] as String? ?? '';
  if (val.isNotEmpty && (File(val).existsSync() || p.isAbsolute(val))) {
    ensureExecutable(val);
    return val;
  }
  return getDefaultBundledPath(tool);
}

/// True when the ABI string names an x86-64 host. Kept pure so tests can
/// exercise ARM64 and unusual targets without a real device.
bool isX86_64Abi(String abi) {
  final value = abi.toLowerCase();
  return value.contains('x64') ||
      value.contains('x86_64') ||
      value.contains('amd64');
}

bool get isX86_64Host {
  try {
    return isX86_64Abi(Abi.current().toString());
  } catch (_) {
    return false;
  }
}

bool _hasPathSeparator(String value) =>
    value.contains('/') || value.contains('\\');

/// Resolves a tool path and reports whether it actually exists. Unlike
/// [getToolPath], a bare name is searched on `PATH` instead of being returned
/// optimistically.
String? getAvailableToolPath(String tool) {
  final path = getToolPath(tool);
  if (path.trim().isEmpty) return null;

  if (p.isAbsolute(path) || _hasPathSeparator(path)) {
    if (!File(path).existsSync()) return null;
    ensureExecutable(path);
    return path;
  }

  final extensions =
      Platform.isWindows ? const ['', '.exe', '.cmd', '.bat'] : const [''];
  final pathEnv = Platform.environment['PATH'] ?? '';
  for (final dir in pathEnv.split(Platform.isWindows ? ';' : ':')) {
    if (dir.trim().isEmpty) continue;
    for (final ext in extensions) {
      final candidate = p.join(dir, '$path$ext');
      if (File(candidate).existsSync()) {
        ensureExecutable(candidate);
        return candidate;
      }
    }
  }
  return null;
}
