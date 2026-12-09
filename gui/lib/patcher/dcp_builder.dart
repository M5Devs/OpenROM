// SPDX-License-Identifier: GPL-3.0-or-later
// OpenROM — Universal ROM Compression Suite
// M5 Dev | GPL v3

import 'dart:io';

import '../ffi/openrom_ffi_service.dart';

import 'patcher.dart';

/// DCP (Universal Dreamcast Patcher) patch builder.
class DcpBuilder {
  final Directory originalDir;
  final Directory modifiedDir;
  final File outputFile;
  final bool useXdelta;
  final void Function(String msg)? onLog;
  final void Function(double pct)? onProgress;

  DcpBuilder({
    required this.originalDir,
    required this.modifiedDir,
    required this.outputFile,
    this.useXdelta = true,
    this.onLog,
    this.onProgress,
  });

  Future<void> build() async {
    try {
      final result = await OpenRomFfiService.instance.dcpBuild(
        originalDir: originalDir.path,
        modifiedDir: modifiedDir.path,
        outputPath: outputFile.path,
        useXdelta: useXdelta,
      );
      if (result['success'] != true) {
        throw PatchException(result['error']?.toString() ?? 'DCP build failed');
      }
      onProgress?.call(100);
    } on PatchException {
      rethrow;
    } catch (e) {
      throw PatchException(e.toString());
    }
  }
}
