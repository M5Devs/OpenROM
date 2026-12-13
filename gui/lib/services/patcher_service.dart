// OpenROM — Universal ROM Compression Suite
// M5 Dev | GPL v3

import 'dart:io';

import '../ffi/openrom_ffi_service.dart';
import '../models/errors.dart';
import '../patcher/patcher.dart';
import 'core_bridge.dart';

class PatcherService {
  Future<PatchReport> applyPatch({
    required String romPath,
    required String patchPath,
    required String outputPath,
    bool ignoreChecksum = false,
  }) async {
    try {
      final result = await OpenRomFfiService.instance.patch(
        patchPath: patchPath,
        romPath: romPath,
        outputPath: outputPath,
        ignoreChecksum: ignoreChecksum,
      );
      return PatchReport(format: result['format'] as String? ?? '');
    } catch (e) {
      if (e is OpenROMException) rethrow;
      throw OpenROMException(
        OpenROMError.conversionFailed,
        details: e.toString(),
      );
    }
  }

  /// Applies several patches to one ROM in order, writing a single output.
  Future<PatchChainReport> applyPatchChain({
    required String romPath,
    required List<String> patchPaths,
    required String outputPath,
    bool ignoreChecksum = false,
    bool overwrite = false,
    bool fixChecksum = false,
    String headerMode = '',
    String checksumSystem = '',
  }) async {
    try {
      final result = await OpenRomFfiService.instance.patchChain(
        romPath: romPath,
        patchPaths: patchPaths,
        outputPath: outputPath,
        ignoreChecksum: ignoreChecksum,
        overwrite: overwrite,
        fixChecksum: fixChecksum,
        headerMode: headerMode,
        checksumSystem: checksumSystem,
      );
      return PatchChainReport(
        format: result['format'] as String? ?? '',
        outputPath: result['output_path'] as String? ?? outputPath,
      );
    } catch (e) {
      if (e is OpenROMException) rethrow;
      throw OpenROMException(
        OpenROMError.conversionFailed,
        details: e.toString(),
      );
    }
  }

  /// Apply an SSP patch via the `saturn-patcher` tool.
  ///
  /// SSP patches the BIN file in-place — no output file is created.
  /// [binPath] must be the Track 1 BIN file of the Saturn disc image.
  ///
  /// `saturn-patcher` was decoupled from OpenROM Core in v4.0.0; it is supplied
  /// by the "Sega Saturn SSP Patcher" community extension.
  Future<String> applySspPatch({
    required String sspPath,
    required String binPath,
  }) async {
    final saturnPatcher = await CoreBridge.getToolPath('saturn-patcher');
    if (saturnPatcher == null ||
        saturnPatcher.isEmpty ||
        !File(saturnPatcher).existsSync()) {
      throw OpenROMException(
        OpenROMError.toolFailed,
        details: 'SSP patching requires the community extension '
            '(e.g. NKit or Xbox Suite). '
            'Please install it from the OpenROM Extension Store.',
      );
    }

    if (!File(sspPath).existsSync()) {
      throw OpenROMException(
        OpenROMError.fileNotFound,
        details: 'SSP file not found: $sspPath',
      );
    }
    if (!File(binPath).existsSync()) {
      throw OpenROMException(
        OpenROMError.fileNotFound,
        details: 'BIN file not found: $binPath',
      );
    }

    try {
      final result = await Process.run(saturnPatcher, [sspPath, binPath]);

      if (result.exitCode == 0) {
        return result.stdout.toString().trim();
      }

      final err = result.stderr.toString().trim();
      throw OpenROMException(
        OpenROMError.conversionFailed,
        details: err.isNotEmpty
            ? err
            : 'saturn-patcher exited with code ${result.exitCode}',
      );
    } on ProcessException catch (e) {
      throw OpenROMException(OpenROMError.toolFailed, details: e.toString());
    } catch (e) {
      if (e is OpenROMException) rethrow;
      throw OpenROMException(OpenROMError.unknownError, details: e.toString());
    }
  }
}
