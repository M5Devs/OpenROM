// OpenROM — Universal ROM Compression Suite
// M5 Dev | GPL v3

import 'dart:io';
import 'dart:typed_data';

import 'package:path/path.dart' as p;

import 'config.dart' as config;
import 'plugin/plugin_manifest.dart';
import 'plugin/plugin_registry.dart';

const Map<String, String> builtinSupportedInput = {
  '.iso': 'ISO',
  '.bin': 'BIN',
  '.cue': 'CUE',
  '.gdi': 'GDI',
  '.cdi': 'CDI',
  '.img': 'IMG',
  '.ecm': 'ECM',
  '.chd': 'CHD',
  '.cso': 'CSO',
  '.zso': 'ZSO',
  '.rvz': 'RVZ',
  '.wia': 'WIA',
  '.wbfs': 'WBFS',
  '.wud': 'WUD',
  '.wux': 'WUX',
  '.wua': 'WUA',
  '.nkit.iso': 'NKIT',
  '.gcz': 'GCZ',
  '.cci': 'CCI',
  '.zar': 'ZAR',
};

const Map<String, String> builtinPlatformMap = {
  'ISO': 'ISO Image',
  'BIN': 'CD Image',
  'CUE': 'CD Cue Sheet',
  'GDI': 'Dreamcast GDI',
  'CDI': 'Dreamcast CDI',
  'IMG': 'Disk Image',
  'ECM': 'ECM Compressed',
  'CHD': 'CHD Archive',
  'CSO': 'Compressed ISO',
  'ZSO': 'Compressed ISO',
  'XISO': 'Xbox ISO',
  'CCI': 'Xbox 360 CCI',
  'ZAR': 'Xbox 360 ZAR',
  'RVZ': 'GameCube / Wii',
  'WIA': 'GameCube / Wii',
  'WBFS': 'Wii',
  'GCZ': 'GameCube / Wii',
  'WUD': 'Wii U',
  'WUX': 'Wii U',
  'WUA': 'Wii U (ZArchive)',
  'NKIT': 'GameCube / Wii',
  'Saturn': 'Sega Saturn',
  'Sega CD': 'Sega CD / Mega-CD',
  'PC-Engine CD': 'PC-Engine CD / TurboGrafx-CD',
  'Neo Geo CD': 'Neo Geo CD',
};

const Map<String, String> builtinFormatColors = {
  'ISO': '#e94560',
  'BIN': '#f9a825',
  'CUE': '#f9a825',
  'GDI': '#9c27b0',
  'CDI': '#7b1fa2',
  'IMG': '#673ab7',
  'CHD': '#00bcd4',
  'CSO': '#4caf50',
  'ZSO': '#4caf50',
  'ECM': '#ff9800',
  'XISO': '#e91e63',
  'CCI': '#4caf50',
  'ZAR': '#388e3c',
  'RVZ': '#3f51b5',
  'WIA': '#5c6bc0',
  'WBFS': '#7986cb',
  'GCZ': '#9fa8da',
  'WUD': '#e65100',
  'WUX': '#ef6c00',
  'WUA': '#e65100',
  'NKIT': '#1a237e',
  'UNKNOWN': '#7a8a9a',
  'Saturn': '#1565c0',
  'Sega CD': '#4a148c',
  'PC-Engine CD': '#bf360c',
  'Neo Geo CD': '#b71c1c',
};

// Routes handled natively by the bundled core utilities. XISO, Xbox 360
// (CCI/ZAR), NKit and Wii U (WUD/WUX/WUA) routes were decoupled in v4.0.0 and
// are served by community `.orplug` extensions, so they are absent here.
const Map<String, List<String>> builtinConversionMap = {
  'ISO': ['CHD', 'CSO', 'ZSO', 'ECM', 'RVZ'],
  'BIN': ['CHD', 'ECM'],
  'CUE': ['CHD'],
  'GDI': ['CHD'],
  'CDI': ['CHD'],
  'IMG': ['CHD'],
  'CHD': ['ISO', 'BIN/CUE'],
  'CSO': ['ISO'],
  'ZSO': ['ISO'],
  'ECM': ['ISO', 'BIN'],
  'RVZ': ['ISO'],
  'WIA': ['ISO'],
  'WBFS': ['ISO'],
  'GCZ': ['ISO'],
};

const Map<String, String> builtinCommandTemplates = {
  'ISO->CHD': 'chdman createdvd -i "{in}" -o "{out}"',
  'ISO->CSO': 'maxcso --block=2048 "{in}" -o "{out}"',
  'ISO->ZSO':
      'maxcso --format=zso --block=2048 --use-lz4brute "{in}" -o "{out}"',
  'ISO->ECM': 'ecm "{in}" "{out}"',
  'ISO->RVZ': 'nodtool convert "{in}" "{out}"',
  'BIN->CHD': 'chdman createcd -i "{cue}" -o "{out}"',
  'BIN->ECM': 'ecm "{in}" "{out}"',
  'CUE->CHD': 'chdman createcd -i "{in}" -o "{out}"',
  'GDI->CHD': 'chdman createcd -i "{in}" -o "{out}"',
  'CDI->CHD': 'chdman createcd -i "{in}" -o "{out}"',
  'IMG->CHD': 'chdman createdvd -i "{in}" -o "{out}"',
  'CHD->ISO': 'chdman extractdvd -i "{in}" -o "{out}"',
  'CHD->BIN/CUE': 'chdman extractcd -i "{in}" -o "{out_cue}"',
  'CHD->BIN': 'chdman extractcd -i "{in}" -o "{out_cue}"',
  'CSO->ISO': 'maxcso --decompress "{in}" -o "{out}"',
  'ZSO->ISO': 'maxcso --decompress "{in}" -o "{out}"',
  'ECM->ISO': 'unecm "{in}" "{out}"',
  'ECM->BIN': 'unecm "{in}" "{out}"',
  'RVZ->ISO': 'nodtool convert "{in}" "{out}"',
  'WIA->ISO': 'nodtool convert "{in}" "{out}"',
  'WBFS->ISO': 'nodtool convert "{in}" "{out}"',
  'GCZ->ISO': 'nodtool convert "{in}" "{out}"',
};

// Merged dynamic getters
Map<String, String> get supportedInput {
  final map = Map<String, String>.from(builtinSupportedInput);
  map.addAll(PluginRegistry.instance.supportedInput);
  return map;
}

Map<String, String> get platformMap {
  final map = Map<String, String>.from(builtinPlatformMap);
  map.addAll(PluginRegistry.instance.platformMap);
  return map;
}

Map<String, String> get formatColors {
  final map = Map<String, String>.from(builtinFormatColors);
  map.addAll(PluginRegistry.instance.formatColors);
  return map;
}

Map<String, List<String>> get conversionMap {
  final map = Map<String, List<String>>.from(
    builtinConversionMap.map((k, v) => MapEntry(k, List<String>.from(v))),
  );
  final pluginConvs = PluginRegistry.instance.conversionMap;
  pluginConvs.forEach((from, targets) {
    final list = map.putIfAbsent(from, () => []);
    for (final t in targets) {
      if (!list.contains(t)) list.add(t);
    }
  });
  return map;
}

Map<String, String> get commandTemplates {
  final map = Map<String, String>.from(builtinCommandTemplates);
  for (final plugin in PluginRegistry.instance.activePlugins) {
    for (final route in plugin.routes) {
      final routeKey = '${route.from.toUpperCase()}->${route.to.toUpperCase()}';
      // Preview-only rendering of the structured argument vector. This string
      // is shown in the UI; it is never parsed or executed.
      map[routeKey] = _renderArgsPreview(plugin.execution.args);
    }
  }
  return map;
}

/// Renders a plugin's structured argument vector into a human-readable
/// placeholder string for command previews (display only).
String _renderArgsPreview(List<PluginArg> args) {
  String token(PluginArg arg) {
    switch (arg.kind) {
      case PluginArgKind.executable:
        return '"{bin}"';
      case PluginArgKind.input:
        return '"{in}"';
      case PluginArgKind.output:
        return '"{out}"';
      case PluginArgKind.outputDir:
        return '"{outdir}"';
      case PluginArgKind.cue:
        return '"{cue}"';
      case PluginArgKind.inputName:
        return '"{in_name}"';
      case PluginArgKind.outputName:
        return '"{out_name}"';
      case PluginArgKind.literal:
        return arg.value.contains(' ') ? '"${arg.value}"' : arg.value;
    }
  }

  return args.map(token).join(' ');
}

// Magic bytes
final Uint8List chdMagic = Uint8List.fromList([
  0x4D,
  0x43,
  0x6F,
  0x6D,
  0x70,
  0x72,
  0x48,
  0x44,
]); // MComprHD
final Uint8List ps2Magic = Uint8List.fromList('PLAYSTATION'.codeUnits);
final Uint8List ps1Magic = Uint8List.fromList('PlayStation'.codeUnits);
final Uint8List ps1MagicUpper = Uint8List.fromList('PLAYSTATION'.codeUnits);
const int gcMagic = 0xC2339F3D;
const int wiiMagic = 0x5D1C9EA3;

final Uint8List saturnMagic1 = Uint8List.fromList('SEGA SEGASATURN'.codeUnits);
final Uint8List saturnMagic2 = Uint8List.fromList('SEGA SATURN '.codeUnits);
final Uint8List dreamcastMagic = Uint8List.fromList(
  'SEGA SEGAKATANA'.codeUnits,
);
final Uint8List segacdMagic1 = Uint8List.fromList('SEGADISCSYSTEM'.codeUnits);
final Uint8List segacdMagic2 = Uint8List.fromList('SEGA_CD'.codeUnits);
final Uint8List pcecdMagic = Uint8List.fromList(
  'PC Engine CD-ROM SYSTEM'.codeUnits,
);
final Uint8List neogeocdMagic = Uint8List.fromList('NEO-GEO CD'.codeUnits);

final Uint8List xboxMagic = Uint8List.fromList(
  'MICROSOFT*XBOX*MEDIA'.codeUnits,
);
const int xboxOffset1 = 0x10000;
const int xboxOffset2 = 0x2090000;

String getExtension(String filename) {
  final nameLower = filename.toLowerCase();

  // Check known longer extensions first (both built-in and plugin registered)
  final allKnownExts = supportedInput.keys.toList()
    ..sort((a, b) => b.length.compareTo(a.length));

  for (final extKey in allKnownExts) {
    if (nameLower.endsWith(extKey)) {
      return extKey.startsWith('.') ? extKey.substring(1) : extKey;
    }
  }

  final parts = nameLower.split('.');
  return parts.length > 1 ? parts.last : '';
}

String getOutputName(String inputFile, String newExt) {
  final cleanExt = newExt.startsWith('.') ? newExt.substring(1) : newExt;
  final String base;
  final currentExt = getExtension(inputFile);
  final extWithDot = '.$currentExt';

  if (inputFile.toLowerCase().endsWith(extWithDot.toLowerCase())) {
    base = inputFile.substring(0, inputFile.length - extWithDot.length);
  } else {
    final idx = inputFile.lastIndexOf('.');
    base = idx != -1 ? inputFile.substring(0, idx) : inputFile;
  }
  if (base.toLowerCase().endsWith('.${cleanExt.toLowerCase()}')) {
    return base;
  }
  return '$base.$cleanExt';
}

String getBadgeColor(String fmt) {
  return formatColors[fmt.toUpperCase()] ?? formatColors['UNKNOWN']!;
}

List<String> getValidTargets(String fmt) {
  return conversionMap[fmt.toUpperCase()] ?? [];
}

String getCommandPreview(
  String fmt,
  String target, [
  String filename = 'game.iso',
]) {
  final key = '${fmt.toUpperCase()}->${target.toUpperCase()}';
  final template = commandTemplates[key];
  if (template == null) {
    return '$fmt -> $target';
  }
  final outName = getOutputName(
    filename,
    target.toLowerCase().replaceAll('/cue', ''),
  );
  final idx = filename.lastIndexOf('.');
  final base = idx != -1 ? filename.substring(0, idx) : filename;
  final cueName = '$base.cue';

  return template
      .replaceAll('{in}', filename)
      .replaceAll('{out}', outName)
      .replaceAll('{cue}', cueName)
      .replaceAll('{out_cue}', cueName);
}

Map<String, dynamic> detectFile(String filepath) {
  final file = File(filepath);
  if (!file.existsSync()) {
    return {'error': 'File not found: $filepath'};
  }

  final name = p.basename(filepath);
  final rawExt = getExtension(name);
  final ext = rawExt.startsWith('.') ? rawExt : '.$rawExt';

  final size = file.lengthSync();
  final fmt = supportedInput[ext] ?? 'UNKNOWN';
  final needsEcm = (fmt == 'ECM');

  final header = _readHeader(filepath, 0x210000);
  final plat = _guessPlatform(filepath, fmt, size, header);
  final chdType = (fmt == 'CHD') ? _readChdType(filepath) : null;

  final result = <String, dynamic>{
    'format': fmt,
    'platform': plat,
    'size_bytes': size,
    'size_str': _humanSize(size),
    'needs_ecm_decode': needsEcm,
    'paired_cue': null,
    'paired_bin': null,
    'chd_type': chdType,
    'valid_targets': getValidTargets(fmt),
    'badge_color': getBadgeColor(fmt),
  };

  if (fmt == 'BIN') {
    result['paired_cue'] = _findPair(filepath, '.cue');
  } else if (fmt == 'CUE') {
    result['paired_bin'] = _findPair(filepath, '.bin');
  }

  return result;
}

List<Map<String, dynamic>> detectFolder(String folderPath) {
  final dir = Directory(folderPath);
  final results = <Map<String, dynamic>>[];
  if (!dir.existsSync()) return results;

  final entries = dir.listSync();
  for (final entry in entries) {
    if (entry is File) {
      final fname = p.basename(entry.path);
      final rawExt = getExtension(fname);
      final ext = rawExt.startsWith('.') ? rawExt : '.$rawExt';
      if (supportedInput.containsKey(ext)) {
        final info = detectFile(entry.path);
        info['filepath'] = entry.path;
        info['filename'] = fname;
        results.add(info);
      }
    }
  }
  return results;
}

class ChdmanResolution {
  final String path;
  final bool usingSimd;

  /// Populated when SIMD Mode was requested but the standard binary is used
  /// instead. Callers can surface this to the user.
  final String? fallbackReason;

  const ChdmanResolution({
    required this.path,
    required this.usingSimd,
    this.fallbackReason,
  });
}

bool _simdEnabledInConfig(Map<String, dynamic> configData) {
  final value = configData['simd'];
  return value == true || (value is String && value.toLowerCase() == 'true');
}

/// Resolves the chdman binary for this run.
///
/// A non-null [simdMode] wins over the persisted `simd` config option, so the
/// CLI can force `--simd` / `--no-simd` for a single invocation. SIMD Mode is
/// only used on x86-64 and only when a real `chdman-simd` binary is available;
/// every other case falls back to the standard binary.
ChdmanResolution resolveChdman({bool? simdMode}) {
  final standardPath = config.getToolPath('chdman');
  final requested = simdMode ?? _simdEnabledInConfig(config.loadConfig());
  if (!requested) {
    return ChdmanResolution(path: standardPath, usingSimd: false);
  }

  if (!config.isX86_64Host) {
    return ChdmanResolution(
      path: standardPath,
      usingSimd: false,
      fallbackReason:
          'SIMD Mode requires an x86_64 host; using standard chdman.',
    );
  }

  final simdPath = config.getAvailableToolPath('chdman-simd');
  if (simdPath == null) {
    return ChdmanResolution(
      path: standardPath,
      usingSimd: false,
      fallbackReason: 'chdman-simd was not found; using standard chdman.',
    );
  }

  return ChdmanResolution(path: simdPath, usingSimd: true);
}

String getChdmanPath({bool? simdMode}) =>
    resolveChdman(simdMode: simdMode).path;

Uint8List _readHeader(String filepath, int size) {
  try {
    final file = File(filepath);
    final raf = file.openSync(mode: FileMode.read);
    final bytes = raf.readSync(size);
    raf.closeSync();
    return bytes;
  } catch (_) {
    return Uint8List(0);
  }
}

String _guessPlatform(String filepath, String fmt, int size, Uint8List header) {
  if (fmt == 'CCI') return 'Xbox 360';
  if (fmt == 'ZAR') return 'Xbox 360';
  if (fmt == 'GDI') return 'Dreamcast';
  if (fmt == 'CDI') return 'Dreamcast';
  if (fmt == 'CSO' || fmt == 'ZSO') {
    return (size < 2 * 1024 * 1024 * 1024) ? 'PSP' : 'PSP / PS2';
  }
  if (fmt == 'XISO') return 'Xbox';

  // A CUE sheet carries no platform data of its own: the referenced BIN does.
  if (fmt == 'CUE') {
    return _guessCuePlatform(filepath) ?? 'UNKNOWN';
  }

  if (fmt == 'ISO' || fmt == 'BIN' || fmt == 'IMG') {
    if (fmt == 'ISO' || fmt == 'IMG') {
      if (_headerHasXboxMagic(header) || _fileHasXboxMagicSlow(filepath)) {
        return 'Xbox';
      }
    }

    if ((fmt == 'ISO' || fmt == 'IMG') && _headerHasPspMagic(header)) {
      return 'PSP';
    }

    if ((fmt == 'ISO' || fmt == 'IMG') && _headerHasGcMagic(header)) {
      return 'GameCube';
    }

    if ((fmt == 'ISO' || fmt == 'IMG') && _headerHasWiiMagic(header)) {
      return 'Wii';
    }

    if (_headerHasSaturnMagic(header)) return 'Saturn';
    if (_headerHasSegacdMagic(header)) return 'Sega CD';
    if (_headerHasPcecdMagic(header)) return 'PC-Engine CD';
    if (_headerHasNeogeocdMagic(header)) return 'Neo Geo CD';
    if (_headerHasPs2Magic(header)) return 'PS2';
    if (_headerHasPs1Magic(header)) return 'PS1';

    return 'UNKNOWN';
  }

  return platformMap[fmt] ?? 'ROM File';
}

/// Reads the `FILE` entry from a CUE sheet, resolving the referenced image
/// relative to the directory containing the CUE. Returns `null` when no
/// readable image is referenced.
String? _cueReferencedImage(String cuePath) {
  try {
    final cueDir = p.dirname(p.canonicalize(cuePath));
    var content = File(cuePath).readAsStringSync();
    if (content.startsWith('\uFEFF')) content = content.substring(1);

    // Non-greedy name anchored to the trailing file type so quotes, spaces and
    // apostrophes (e.g. "Tony Hawk's Pro Skater.bin") are preserved.
    final fileRegex = RegExp(
      r'^\s*FILE\s+(.+?)\s+(BINARY|WAVE|MP3|AIFF|MOTOROLA)\s*$',
      caseSensitive: false,
    );

    for (final line in content.split(RegExp(r'\r\n|\r|\n'))) {
      final match = fileRegex.firstMatch(line.trim());
      if (match == null) continue;
      var name = match.group(1)!.trim();
      if (name.length >= 2) {
        final first = name[0];
        final last = name[name.length - 1];
        if ((first == '"' && last == '"') || (first == "'" && last == "'")) {
          name = name.substring(1, name.length - 1);
        }
      }
      if (name.isEmpty) continue;
      final resolved = p.join(cueDir, name);
      if (File(resolved).existsSync()) return resolved;
    }
  } catch (_) {
    // Unreadable CUE or image — fall back to unknown rather than throwing.
  }
  return null;
}

/// Detects the platform of a CUE sheet by reading magic bytes from its
/// referenced BIN image. Returns `null` when the image cannot be read.
String? _guessCuePlatform(String cuePath) {
  final binPath = _cueReferencedImage(cuePath);
  if (binPath == null) return null;

  // Disc images use 2352-byte raw sectors, so the volume descriptor sits
  // within the first few sectors; a 64 KiB window is comfortably enough.
  final header = _readHeader(binPath, 0x10000);
  if (header.isEmpty) return null;

  if (_headerHasDreamcastMagic(header)) return 'Dreamcast';
  if (_headerHasSaturnMagic(header)) return 'Saturn';
  if (_headerHasSegacdMagic(header)) return 'Sega CD';
  if (_headerHasPcecdMagic(header)) return 'PC-Engine CD';
  if (_headerHasNeogeocdMagic(header)) return 'Neo Geo CD';
  if (_headerHasPs2Magic(header)) return 'PS2';
  if (_headerHasPs1Magic(header)) return 'PS1';

  return null;
}

bool _containsSublist(Uint8List list, Uint8List sublist) {
  if (sublist.isEmpty || list.length < sublist.length) return false;
  for (int i = 0; i <= list.length - sublist.length; i++) {
    bool match = true;
    for (int j = 0; j < sublist.length; j++) {
      if (list[i + j] != sublist[j]) {
        match = false;
        break;
      }
    }
    if (match) return true;
  }
  return false;
}

bool _sublistEquals(Uint8List list, int offset, Uint8List sublist) {
  if (offset < 0 || offset + sublist.length > list.length) return false;
  for (int i = 0; i < sublist.length; i++) {
    if (list[offset + i] != sublist[i]) return false;
  }
  return true;
}

bool _headerHasXboxMagic(Uint8List header) {
  return _sublistEquals(header, xboxOffset1, xboxMagic);
}

bool _fileHasXboxMagicSlow(String filepath) {
  try {
    final file = File(filepath);
    final raf = file.openSync(mode: FileMode.read);
    raf.setPositionSync(xboxOffset2);
    final bytes = raf.readSync(xboxMagic.length);
    raf.closeSync();
    return _sublistEquals(bytes, 0, xboxMagic);
  } catch (_) {
    return false;
  }
}

bool _headerHasPspMagic(Uint8List header) {
  final sliceLen = header.length < 65536 ? header.length : 65536;
  final slice = Uint8List.sublistView(header, 0, sliceLen);
  return _containsSublist(slice, Uint8List.fromList('PSP_GAME'.codeUnits)) ||
      _containsSublist(slice, Uint8List.fromList('UMD_DATA'.codeUnits));
}

bool _headerHasGcMagic(Uint8List header) {
  if (header.length >= 0x20) {
    final bd = ByteData.sublistView(header);
    final word = bd.getUint32(0x1C, Endian.big);
    return word == gcMagic;
  }
  return false;
}

bool _headerHasWiiMagic(Uint8List header) {
  if (header.length >= 0x1C) {
    final bd = ByteData.sublistView(header);
    final word = bd.getUint32(0x18, Endian.big);
    return word == wiiMagic;
  }
  return false;
}

bool _headerHasPs2Magic(Uint8List header) {
  if (header.length >= 0x8800) {
    final slice = Uint8List.sublistView(header, 0x8000, 0x8800);
    return _containsSublist(slice, ps2Magic);
  }
  return false;
}

bool _headerHasPs1Magic(Uint8List header) {
  final sliceLen = header.length < 65536 ? header.length : 65536;
  final slice = Uint8List.sublistView(header, 0, sliceLen);
  return _containsSublist(slice, ps1Magic) ||
      _containsSublist(slice, ps1MagicUpper);
}

bool _headerHasDreamcastMagic(Uint8List header) {
  final sliceLen = header.length < 65536 ? header.length : 65536;
  final slice = Uint8List.sublistView(header, 0, sliceLen);
  return _containsSublist(slice, dreamcastMagic);
}

bool _headerHasSaturnMagic(Uint8List header) {
  return _sublistEquals(header, 0x10, saturnMagic1) ||
      _sublistEquals(header, 0x00, saturnMagic2);
}

bool _headerHasSegacdMagic(Uint8List header) {
  return _sublistEquals(header, 0x10, segacdMagic1) ||
      _sublistEquals(header, 0x00, segacdMagic2);
}

bool _headerHasPcecdMagic(Uint8List header) {
  final sliceLen = header.length < 2048 ? header.length : 2048;
  final slice = Uint8List.sublistView(header, 0, sliceLen);
  return _containsSublist(slice, pcecdMagic);
}

bool _headerHasNeogeocdMagic(Uint8List header) {
  final sliceLen = header.length < 0x800 ? header.length : 0x800;
  final slice = Uint8List.sublistView(header, 0, sliceLen);
  return _containsSublist(slice, neogeocdMagic);
}

String _readChdType(String filepath) {
  try {
    final file = File(filepath);
    final raf = file.openSync(mode: FileMode.read);
    final raw = raf.readSync(128);
    raf.closeSync();

    if (raw.length < 16 || !_sublistEquals(raw, 0, chdMagic)) {
      return _chdTypeBySize(file.lengthSync());
    }

    final bd = ByteData.sublistView(raw);
    final version = bd.getUint32(12, Endian.big);

    if (version == 5 && raw.length >= 64) {
      final unitbytes = bd.getUint32(60, Endian.big);
      if (unitbytes == 2448) {
        return 'cd';
      } else if (unitbytes == 512 || unitbytes == 2048 || unitbytes == 4096) {
        return 'dvd';
      }
    } else if (version == 4 && raw.length >= 108) {
      final flags = bd.getUint32(16, Endian.big);
      if ((flags & 0x2) != 0) {
        return 'cd';
      }
      return 'dvd';
    }

    return _chdTypeBySize(file.lengthSync());
  } catch (_) {
    try {
      return _chdTypeBySize(File(filepath).lengthSync());
    } catch (_) {
      return 'cd';
    }
  }
}

String _chdTypeBySize(int size) {
  final mb = size / (1024 * 1024);
  return mb < 900 ? 'cd' : 'dvd';
}

String? _findPair(String filepath, String targetExt) {
  final idx = filepath.lastIndexOf('.');
  final base = idx != -1 ? filepath.substring(0, idx) : filepath;
  final candidate =
      base + (targetExt.startsWith('.') ? targetExt : '.$targetExt');
  return File(candidate).existsSync() ? candidate : null;
}

String _humanSize(int size) => humanBytes(size);

/// Formats a byte count using binary (1024-based) units, e.g. `45.0 GB`.
/// Negative values keep their sign so "space expanded" figures read correctly.
String humanBytes(int size) {
  const units = ['B', 'KB', 'MB', 'GB', 'TB'];
  double value = size.abs().toDouble();
  int i = 0;
  while (value >= 1024 && i < units.length - 1) {
    value /= 1024;
    i++;
  }
  final text = '${value.toStringAsFixed(1)} ${units[i]}';
  return size < 0 ? '-$text' : text;
}
