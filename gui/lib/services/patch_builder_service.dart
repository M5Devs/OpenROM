// SPDX-License-Identifier: GPL-3.0-or-later
// OpenROM — Universal ROM Compression Suite
// M5 Dev | GPL v3

import 'dart:io';

import '../ffi/openrom_ffi_service.dart';
import '../models/errors.dart';
import 'core_bridge.dart';

class PatchBuildReport {
  final String format;
  final int outputSizeBytes;
  final String outputPath;
  final String? manifestPath;

  const PatchBuildReport({
    required this.format,
    required this.outputSizeBytes,
    required this.outputPath,
    this.manifestPath,
  });
}

class PatchBuilderService {
  Future<PatchBuildReport> buildPatch({
    required String originalPath,
    required String modifiedPath,
    required String outputPath,
    required String format,
  }) async {
    try {
      final result = await OpenRomFfiService.instance.buildPatch(
        originalPath: originalPath,
        modifiedPath: modifiedPath,
        outputPath: outputPath,
        format: format,
      );
      final manifestPath = result['manifest_path'] as String? ?? '';
      return PatchBuildReport(
        format: result['format'] as String? ?? format.toUpperCase(),
        outputSizeBytes: (result['output_size'] as num?)?.toInt() ??
            await File(outputPath).length(),
        outputPath: result['output_path'] as String? ?? outputPath,
        manifestPath: manifestPath.isEmpty ? null : manifestPath,
      );
    } catch (e) {
      if (e is OpenROMException) rethrow;
      throw OpenROMException(
        OpenROMError.conversionFailed,
        details: e.toString(),
      );
    }
  }
}
