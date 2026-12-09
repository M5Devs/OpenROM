// OpenROM — Universal ROM Compression Suite
// M5 Dev | GPL v3

import 'plugin_manifest.dart';

/// Result of a `.orplug` installation attempt.
class PluginInstallResult {
  final bool success;
  final PluginManifest? manifest;
  final String? error;

  const PluginInstallResult.success(this.manifest)
      : success = true,
        error = null;

  const PluginInstallResult.failure(this.error)
      : success = false,
        manifest = null;
}

/// Result of an `orplug init` scaffold operation.
class PluginBuildResult {
  final bool success;
  final String? error;
  final List<String> warnings;
  final String? outputPath;
  final String? archiveSha256;
  final int archiveSize;
  final PluginManifest? manifest;
  final Map<String, dynamic>? marketplaceEntry;

  const PluginBuildResult({
    required this.success,
    this.error,
    this.warnings = const [],
    this.outputPath,
    this.archiveSha256,
    this.archiveSize = 0,
    this.manifest,
    this.marketplaceEntry,
  });

  const PluginBuildResult.failure(String this.error)
      : success = false,
        warnings = const [],
        outputPath = null,
        archiveSha256 = null,
        archiveSize = 0,
        manifest = null,
        marketplaceEntry = null;
}

/// Result of `orplug validate`.
class PluginValidationResult {
  final bool success;
  final List<String> errors;
  final List<String> warnings;
  final PluginManifest? manifest;

  const PluginValidationResult({
    required this.success,
    this.errors = const [],
    this.warnings = const [],
    this.manifest,
  });
}
