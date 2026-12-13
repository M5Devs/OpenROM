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

class PatchBatchItemReport {
  final String modifiedPath;
  final bool success;
  final PatchBuildReport? report;
  final String error;

  const PatchBatchItemReport({
    required this.modifiedPath,
    required this.success,
    this.report,
    this.error = '',
  });
}

class PatchBatchBuildReport {
  final int built;
  final int failed;
  final List<PatchBatchItemReport> items;

  const PatchBatchBuildReport({
    required this.built,
    required this.failed,
    required this.items,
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

  /// Builds one patch per modified ROM into [outputDir].
  Future<PatchBatchBuildReport> buildPatchBatch({
    required String originalPath,
    required List<String> modifiedPaths,
    required String outputDir,
    required String format,
    String description = 'Created with OpenROM',
  }) async {
    try {
      final result = await OpenRomFfiService.instance.buildPatchBatch(
        originalPath: originalPath,
        modifiedPaths: modifiedPaths,
        outputDir: outputDir,
        format: format,
        description: description,
      );
      final items = <PatchBatchItemReport>[];
      for (final raw in (result['items'] as List? ?? const [])) {
        final map = raw as Map<String, dynamic>;
        final success = map['success'] == true;
        final manifestPath = map['manifest_path'] as String? ?? '';
        items.add(
          PatchBatchItemReport(
            modifiedPath: map['modified_path'] as String? ?? '',
            success: success,
            error: map['error'] as String? ?? '',
            report: success
                ? PatchBuildReport(
                    format: map['format'] as String? ?? format.toUpperCase(),
                    outputSizeBytes: (map['output_size'] as num?)?.toInt() ?? 0,
                    outputPath: map['output_path'] as String? ?? '',
                    manifestPath: manifestPath.isEmpty ? null : manifestPath,
                  )
                : null,
          ),
        );
      }
      return PatchBatchBuildReport(
        built: (result['built'] as num?)?.toInt() ?? 0,
        failed: (result['failed'] as num?)?.toInt() ?? 0,
        items: items,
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
