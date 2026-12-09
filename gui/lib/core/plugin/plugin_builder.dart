// OpenROM — Universal ROM Compression Suite
// M5 Dev | GPL v3

import 'dart:convert';

import 'package:path/path.dart' as p;

import '../../ffi/openrom_bindings.dart';
import '../../ffi/openrom_ffi_service.dart';
import 'plugin_manifest.dart';
import 'plugin_results.dart';
import 'plugin_version.dart';

/// Maps a `bin/<os>/<arch>/…` executable path to the manifest platform key.
String? platformKeyFromExecutable(String relPath) {
  final parts = p.split(relPath.replaceAll('\\', '/'));
  if (parts.length < 4 || parts[0] != 'bin') return null;
  final os = parts[1].toLowerCase();
  final arch = parts[2].toLowerCase();
  final osKey = switch (os) {
    'windows' || 'win' => 'windows',
    'linux' => 'linux',
    'macos' || 'darwin' || 'osx' => 'macos',
    _ => null,
  };
  if (osKey == null) return null;
  final archKey = switch (arch) {
    'x86_64' || 'x64' || 'amd64' => 'x64',
    'arm64' || 'aarch64' => 'arm64',
    _ => null,
  };
  return archKey == null ? null : '${osKey}_$archKey';
}

/// Thin synchronous facade over the C++ plugin builder.
class OrplugBuilder {
  final SemVer coreVersion;
  final void Function(String message) log;

  OrplugBuilder({SemVer? coreVersion, void Function(String message)? log})
      : coreVersion = coreVersion ?? const SemVer(3, 9, 0),
        log = log ?? ((_) {});

  OpenRomBindings get _b =>
      OpenRomBindings.open(OpenRomFfiService.instance.resolveLibraryPath());

  PluginBuildResult init(
    String targetDir, {
    String? name,
    String? id,
    String? category,
  }) {
    final raw = _b.pluginInit(targetDir, name ?? '', id ?? '', category ?? '',
        coreVersion.toString());
    final json = jsonDecode(raw) as Map<String, dynamic>;
    if (json['error'] != null && json['success'] != true) {
      return PluginBuildResult.failure(json['error'].toString());
    }
    return _buildResult(json);
  }

  PluginValidationResult validate(String path) {
    final raw = _b.pluginValidate(path, coreVersion.toString());
    final json = jsonDecode(raw) as Map<String, dynamic>;
    if (json['error'] != null && json['valid'] == null) {
      return PluginValidationResult(
        success: false,
        errors: [json['error'].toString()],
      );
    }
    final manifest = json['manifest'] is Map<String, dynamic>
        ? PluginManifest.fromJson(
            (json['manifest'] as Map).cast<String, dynamic>())
        : null;
    return PluginValidationResult(
      success: json['valid'] == true,
      errors: (json['errors'] as List? ?? const []).map((e) => '$e').toList(),
      warnings:
          (json['warnings'] as List? ?? const []).map((e) => '$e').toList(),
      manifest: manifest,
    );
  }

  PluginBuildResult pack(String sourceDir, {String? outputPath}) {
    final raw =
        _b.pluginPack(sourceDir, outputPath ?? '', coreVersion.toString());
    final json = jsonDecode(raw) as Map<String, dynamic>;
    if (json['error'] != null && json['success'] != true) {
      return PluginBuildResult.failure(json['error'].toString());
    }
    return _buildResult(json);
  }

  PluginBuildResult _buildResult(Map<String, dynamic> json) {
    final manifest = json['manifest'] is Map<String, dynamic>
        ? PluginManifest.fromJson(
            (json['manifest'] as Map).cast<String, dynamic>())
        : null;
    return PluginBuildResult(
      success: json['success'] == true,
      error: json['error'] as String?,
      warnings:
          (json['warnings'] as List? ?? const []).map((e) => '$e').toList(),
      outputPath: json['output_path'] as String?,
      archiveSha256: json['archive_sha256'] as String?,
      archiveSize: (json['archive_size'] as num?)?.toInt() ?? 0,
      manifest: manifest,
      marketplaceEntry: json['marketplace_entry'] is Map
          ? (json['marketplace_entry'] as Map).cast<String, dynamic>()
          : null,
    );
  }
}
