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
    'dcp',
  };

  static String _extension(String path) =>
      p.extension(path).toLowerCase().replaceFirst('.', '');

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
      case 'ssp':
        return 'SSP (Saturn)';
      case 'dcp':
        return 'DCP (Dreamcast)';
      default:
        return null;
    }
  }
}
