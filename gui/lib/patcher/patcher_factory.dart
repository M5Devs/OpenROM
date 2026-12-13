// SPDX-License-Identifier: GPL-3.0-or-later
// Ported from Final ROM (https://github.com/Yasome/FinalRom) and
// UniPatcher (https://github.com/btimofeev/UniPatcher) — both GPL v3.
// Adapted for OpenROM by M5 Dev.

import 'package:path/path.dart' as p;

/// Patch-format recognition used by the UI. Actual patching is performed by
/// libopenrom through the FFI service.
class PatcherFactory {
  /// All patch-file extensions the app recognises (without the leading dot).
  static const Set<String> supportedExtensions = {
    'ips',
    'ips32',
    'ups',
    'bps',
    'ppf',
    'aps',
    'ebp',
    'dps',
    'xdelta',
    'xdelta3',
    'xd',
    'vcdiff',
    'ssp',
    'rup',
    'bdf',
    'bspatch',
    'pmsr',
    'mod',
  };

  /// Archive containers that can hold a ROM (patched in place) or a patch.
  static const Set<String> archiveExtensions = {'zip', '7z'};

  /// Extensions offered by the patch picker: real patches plus .zip/.7z
  /// bundles (the core extracts the contained patch).
  static final Set<String> patchPickerExtensions = {
    ...supportedExtensions,
    ...archiveExtensions,
  };

  /// Patched-output naming modes surfaced in the UI.
  static const List<String> outputNamingModes = ['suffix', 'patched', 'patch'];

  static String _extension(String path) =>
      p.extension(path).toLowerCase().replaceFirst('.', '');

  /// Returns true if [path] is an archive that may contain a ROM.
  static bool isArchiveRom(String path) =>
      archiveExtensions.contains(_extension(path));

  /// Returns true if [path] is a .zip/.7z that may contain a patch.
  static bool isPatchBundle(String path) =>
      archiveExtensions.contains(_extension(path));

  /// Computes the patched output path for [romPath] using [mode]:
  ///   suffix  -> `<rom>_patched<ext>`
  ///   patched -> `<rom> (patched)<ext>`
  ///   patch   -> `<patch name><ext>`
  static String outputName(String romPath, String patchPath, String mode) {
    final dir = p.dirname(romPath);
    final ext = p.extension(romPath);
    final stem = p.basenameWithoutExtension(romPath);
    switch (mode) {
      case 'patch':
        final patchStem = p.basenameWithoutExtension(patchPath);
        return p.join(dir, '${patchStem.isEmpty ? stem : patchStem}$ext');
      case 'patched':
        return p.join(dir, '$stem (patched)$ext');
      case 'suffix':
      default:
        return p.join(dir, '${stem}_patched$ext');
    }
  }

  /// Returns true if [path] is an SSP patch (requires external binary).
  static bool isSspPatch(String path) => _extension(path) == 'ssp';

  /// Returns true if [path] has a recognised patch extension.
  static bool isSupportedPatch(String path) =>
      supportedExtensions.contains(_extension(path));

  /// Returns a short, human-readable format label for [path] based on its
  /// extension, or null if the extension is not a recognised patch format.
  static String? formatName(String path) {
    switch (_extension(path)) {
      case 'ips':
        return 'IPS';
      case 'ips32':
        return 'IPS32';
      case 'ups':
        return 'UPS';
      case 'bps':
        return 'BPS';
      case 'ppf':
        return 'PPF';
      case 'aps':
        return 'APS';
      case 'ebp':
        return 'EBP';
      case 'dps':
        return 'DPS';
      case 'xdelta':
      case 'xdelta3':
      case 'xd':
      case 'vcdiff':
        return 'xdelta';
      case 'rup':
        return 'RUP';
      case 'bdf':
      case 'bspatch':
        return 'BSDiff';
      case 'pmsr':
        return 'PMSR';
      case 'mod':
        return 'MOD';
      case 'zip':
      case '7z':
        return 'Archive';
      case 'ssp':
        return 'SSP (Saturn)';
      default:
        return null;
    }
  }
}
