// OpenROM — Universal ROM Compression Suite
// M5 Dev | GPL v3

import 'dart:ffi';

import 'package:ffi/ffi.dart';

import '../ffi/openrom_bindings.dart';
import '../ffi/openrom_ffi_service.dart';

/// Synchronous DCP applier backed by the C ABI (used by the DCP builder tests).
class DcpPatcher {
  Map<String, dynamic> apply({
    required String dcpPath,
    required String discDir,
    required String outputDir,
    bool ignoreChecksum = false,
  }) {
    final b =
        OpenRomBindings.open(OpenRomFfiService.instance.resolveLibraryPath());
    final out = calloc<OpenRomDcpResult>();
    try {
      final ok =
          b.dcpApply(dcpPath, discDir, outputDir, ignoreChecksum ? 1 : 0, out);
      final r = out.ref;
      if (ok == 0) throw StateError(b.lastError());
      return {
        'success': true,
        'files_patched': r.filesPatched,
        'ipbin_replaced': r.ipbinReplaced,
      };
    } finally {
      calloc.free(out);
    }
  }
}
