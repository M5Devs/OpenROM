// OpenROM — Universal ROM Compression Suite
// M5 Dev | GPL v3

import 'dart:io';

import 'package:path/path.dart' as p;

import '../../ffi/openrom_ffi_service.dart';
import '../version.dart';
import 'plugin_manifest.dart';
import 'plugin_results.dart';
import 'plugin_version.dart';

class PluginManager {
  static final PluginManager instance = PluginManager._();
  PluginManager._();

  final OpenRomFfiService _ffi = OpenRomFfiService.instance;
  String? _customPluginsDir;
  SemVer? _coreVersionOverride;
  List<PluginManifest> _installed = const [];

  void setCustomPluginsDir(String? dirPath) => _customPluginsDir = dirPath;

  void setCoreVersionOverride(SemVer? version) =>
      _coreVersionOverride = version;

  String get pluginsDir {
    if (_customPluginsDir != null && _customPluginsDir!.isNotEmpty) {
      return _customPluginsDir!;
    }
    if (Platform.isWindows) {
      final appData = Platform.environment['APPDATA'];
      if (appData != null && appData.isNotEmpty) {
        return p.join(appData, 'OpenROM', 'plugins');
      }
    } else {
      final home = Platform.environment['HOME'] ?? '';
      if (home.isNotEmpty) {
        final localShare =
            p.join(home, '.local', 'share', 'openrom', 'plugins');
        if (Directory(p.join(home, '.local', 'share')).existsSync() ||
            Directory(localShare).existsSync()) {
          return localShare;
        }
        return p.join(home, '.openrom', 'plugins');
      }
    }
    return p.join(Directory.current.path, 'plugins');
  }

  SemVer get coreVersion =>
      _coreVersionOverride ??
      SemVer.tryParseLoose(readAppVersion()) ??
      const SemVer(0, 0, 0);

  Future<void> loadInstalledPlugins() async {
    Directory(pluginsDir).createSync(recursive: true);
    try {
      final list = _ffi.pluginListSync(pluginsDir, coreVersion: '$coreVersion');
      _installed = list
          .whereType<Map>()
          .map((e) => PluginManifest.fromJson(e.cast<String, dynamic>()))
          .toList();
    } catch (_) {
      _installed = const [];
    }
  }

  List<PluginManifest> get installedPlugins => List.unmodifiable(_installed);

  Future<bool> installPlugin(String path,
      {String? expectedSha256,
      String? expectedId,
      SemVer? expectedVersion}) async {
    final result = await installPluginDetailed(path,
        expectedSha256: expectedSha256,
        expectedId: expectedId,
        expectedVersion: expectedVersion);
    return result.success;
  }

  Future<PluginInstallResult> installPluginDetailed(String path,
      {String? expectedSha256,
      String? expectedId,
      SemVer? expectedVersion}) async {
    Directory(pluginsDir).createSync(recursive: true);
    try {
      final json = await _ffi.pluginInstall(
        path,
        pluginsDir,
        expectedSha256: expectedSha256 ?? '',
        expectedId: expectedId ?? '',
        expectedVersion: expectedVersion?.toString() ?? '',
        coreVersion: '$coreVersion',
      );
      if (json['success'] != true) {
        return PluginInstallResult.failure(json['error']?.toString());
      }
      final manifest = json['manifest'] is Map
          ? PluginManifest.fromJson(
              (json['manifest'] as Map).cast<String, dynamic>())
          : null;
      await loadInstalledPlugins();
      return PluginInstallResult.success(manifest);
    } catch (e) {
      return PluginInstallResult.failure(e.toString());
    }
  }

  Future<PluginInstallResult> installPluginFromBytes(
    List<int> bytes, {
    String? expectedSha256,
    String? expectedId,
    SemVer? expectedVersion,
  }) async {
    final dir = Directory(pluginsDir)..createSync(recursive: true);
    final temp = File(p.join(
        dir.path, '.incoming-${DateTime.now().microsecondsSinceEpoch}.orplug'));
    try {
      await temp.writeAsBytes(bytes);
      return await installPluginDetailed(temp.path,
          expectedSha256: expectedSha256,
          expectedId: expectedId,
          expectedVersion: expectedVersion);
    } finally {
      if (temp.existsSync()) temp.deleteSync();
    }
  }

  /// Loads the full V3 inspection payload for an installed plugin, including
  /// the resolved inline/sidecar UI and actions.
  Future<Map<String, dynamic>?> inspectPlugin(String pluginId) async {
    try {
      final json = await _ffi.pluginInspect(pluginsDir, pluginId);
      return json['success'] == true ? json : null;
    } catch (_) {
      return null;
    }
  }

  /// Runs one V3 action with the supplied UI field values.
  Future<Map<String, dynamic>> runPluginAction({
    required String pluginId,
    required String actionId,
    required Map<String, dynamic> fields,
    String outputDir = '',
    void Function(double percent)? onProgress,
    void Function(String line)? onLog,
  }) =>
      _ffi.pluginRunAction(
        dir: pluginsDir,
        id: pluginId,
        action: actionId,
        fields: fields,
        outputDir: outputDir,
        onProgress: onProgress,
        onLog: onLog,
      );

  Future<bool> uninstallPlugin(String pluginId) async {
    try {
      final json = await _ffi.pluginUninstall(pluginsDir, pluginId);
      if (json['success'] == true) await loadInstalledPlugins();
      return json['success'] == true;
    } catch (_) {
      return false;
    }
  }
}
