// SPDX-License-Identifier: GPL-3.0-or-later
// Ported from Final ROM (https://github.com/Yasome/FinalRom) and
// UniPatcher (https://github.com/btimofeev/UniPatcher) — both GPL v3.
// Adapted for OpenROM by M5 Dev.

class PatchException implements Exception {
  final String message;
  PatchException(this.message);

  @override
  String toString() => message;
}

/// Outcome of a single integrity check performed while patching.
enum CheckOutcome {
  /// The check ran and the data matched.
  passed,

  /// The check was bypassed because the user chose to ignore checksums.
  skipped,
}

/// One integrity check a patcher performed (or deliberately skipped).
class PatchCheck {
  /// Human-readable description of what was checked,
  /// e.g. "Source ROM (CRC32)".
  final String label;
  final CheckOutcome outcome;

  const PatchCheck(this.label, this.outcome);
}

/// Summary of a completed patch operation, surfaced to the UI.
class PatchReport {
  /// Short, human-readable format label, e.g. "BPS", "IPS32", "xdelta".
  final String format;

  /// Integrity checks that ran during patching. Empty when the format carries
  /// no embedded checksums to verify.
  final List<PatchCheck> checks;

  const PatchReport({required this.format, this.checks = const []});
}

/// Outcome of applying a sequence of patches to a single ROM.
class PatchChainReport {
  /// Format label of the last patch that was applied.
  final String format;

  /// Path of the file written by the chain.
  final String outputPath;

  const PatchChainReport({required this.format, required this.outputPath});
}
