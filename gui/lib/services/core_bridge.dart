// OpenROM — Universal ROM Compression Suite
// M5 Dev | GPL v3

import 'dart:convert';
import 'dart:io';

import 'package:path/path.dart' as p;

import '../ffi/openrom_ffi_service.dart';
import '../models/batch_stats.dart';
import '../models/errors.dart';
import '../models/conversion_job.dart';
import '../models/rom_file.dart';
import '../utils/app_version.dart';

typedef ProgressCallback = void Function(double percent);
typedef LogCallback = void Function(String log);
typedef DoneCallback = void Function(bool success, String? error);
typedef BatchDoneCallback = void Function(BatchStats stats);

class OpenROMException implements Exception {
  final OpenROMError error;
  final String? details;

  OpenROMException(this.error, {this.details});

  @override
  String toString() => 'OpenROMException($error, details: $details)';
}

/// Compatibility facade over the C++ core. All heavy work is executed through
/// [OpenRomFfiService] in worker isolates; no `openrom-core` subprocess is
/// spawned by the Flutter app.
class CoreBridge {
  static final OpenRomFfiService _ffi = OpenRomFfiService.instance;

  /// Resolves the headless CLI used for long-running watch sessions.
  ///
  /// Prefer an explicit override, then the bundled CLI, then a local C++ build.
  static Future<String> getCoreExecutablePath() async {
    final override = Platform.environment['OPENROM_CLI_PATH'];
    final exeDir = File(Platform.resolvedExecutable).parent.path;
    final name = Platform.isWindows ? 'openrom.exe' : 'openrom';
    final candidates = <String>[
      if (override != null && override.isNotEmpty) override,
      '$exeDir${Platform.pathSeparator}$name',
      '$exeDir${Platform.pathSeparator}..${Platform.pathSeparator}core'
          '${Platform.pathSeparator}build${Platform.pathSeparator}$name',
      '${Directory.current.path}${Platform.pathSeparator}..${Platform.pathSeparator}core'
          '${Platform.pathSeparator}build${Platform.pathSeparator}$name',
    ];
    for (final candidate in candidates) {
      if (File(candidate).existsSync()) return candidate;
    }
    return name;
  }

  static Future<bool> coreExists() async {
    try {
      _ffi.resolveLibraryPath();
      return true;
    } catch (_) {
      return false;
    }
  }

  static Future<RomFile?> detectFile(String filepath) async {
    if (!await coreExists()) throw OpenROMException(OpenROMError.coreNotFound);
    if (!File(filepath).existsSync()) {
      throw OpenROMException(OpenROMError.fileNotFound,
          details: 'Input file not found: $filepath');
    }
    try {
      final json = await _ffi.detectFile(filepath);
      if (json['error'] != null) {
        throw OpenROMException(OpenROMError.unsupportedFormat,
            details: json['error'].toString());
      }
      json['filepath'] ??= filepath;
      return RomFile.fromJson(json);
    } on OpenROMException {
      rethrow;
    } catch (e) {
      throw OpenROMException(_errorFor(e), details: e.toString());
    }
  }

  static Future<void> runConversion({
    required ConversionJob job,
    required String outputDir,
    required ProgressCallback onProgress,
    required LogCallback onLog,
    required DoneCallback onDone,
    BatchDoneCallback? onBatchStats,
  }) async {
    if (!await coreExists()) {
      onDone(false, 'C++ core library missing');
      throw OpenROMException(OpenROMError.coreNotFound);
    }
    if (!File(job.romFile.filepath).existsSync()) {
      onDone(false, 'Input file not found: ${job.romFile.filepath}');
      throw OpenROMException(OpenROMError.fileNotFound,
          details: 'File not found: ${job.romFile.filepath}');
    }
    final out = outputDir.isNotEmpty
        ? outputDir
        : File(job.romFile.filepath).parent.path;
    if (!Directory(out).existsSync()) {
      onDone(false, 'Output directory does not exist: $out');
      throw OpenROMException(OpenROMError.outputDirNotFound,
          details: 'Output directory not found: $out');
    }
    try {
      final result = await _ffi.convert(
        input: job.romFile.filepath,
        outputDir: out,
        targetFormat: job.targetFormat,
        compression: job.compression,
        verify: job.verify,
        simd: job.simdMode,
        media: job.media,
        audioCodec: job.audioCodec,
        onProgress: (pct) {
          job.progress = pct;
          onProgress(pct);
        },
      );
      final original = (result['original_size'] as num?)?.toInt() ?? 0;
      final output = (result['output_size'] as num?)?.toInt() ?? 0;
      if (original > 0) {
        onBatchStats?.call(BatchStats(
          jobsCompleted: 1,
          totalOriginalBytes: original,
          totalOutputBytes: output,
        ));
      }
      onDone(true, null);
    } catch (e) {
      onDone(false, e.toString());
      throw OpenROMException(_errorFor(e), details: e.toString());
    }
  }

  static Future<void> runCompress({
    required List<String> files,
    required String format,
    required String level,
    required bool deleteSource,
    String? outputDir,
    ProgressCallback? onProgress,
    LogCallback? onLog,
    DoneCallback? onDone,
  }) async {
    if (!await coreExists()) {
      onDone?.call(false, 'C++ core library missing');
      throw OpenROMException(OpenROMError.coreNotFound);
    }
    try {
      for (var i = 0; i < files.length; i++) {
        final file = files[i];
        if (!File(file).existsSync()) {
          throw OpenROMException(OpenROMError.fileNotFound,
              details: 'File not found: $file');
        }
        final out = (outputDir != null && outputDir.isNotEmpty)
            ? outputDir
            : File(file).parent.path;
        await _ffi.compress(
          input: file,
          outputDir: out,
          format: format,
          level: level,
          deleteSource: deleteSource,
          onProgress: (pct) =>
              onProgress?.call((i + pct / 100.0) / files.length * 100.0),
        );
        onLog?.call('[${format.toUpperCase()}] ${p.basename(file)}');
      }
      onDone?.call(true, null);
    } catch (e) {
      onDone?.call(false, e.toString());
      throw OpenROMException(_errorFor(e), details: e.toString());
    }
  }

  static Future<void> runExtract({
    required List<String> files,
    required bool deleteSource,
    String? outputDir,
    ProgressCallback? onProgress,
    LogCallback? onLog,
    DoneCallback? onDone,
  }) async {
    if (!await coreExists()) {
      onDone?.call(false, 'C++ core library missing');
      throw OpenROMException(OpenROMError.coreNotFound);
    }
    try {
      for (var i = 0; i < files.length; i++) {
        final file = files[i];
        final out = (outputDir != null && outputDir.isNotEmpty)
            ? outputDir
            : File(file).parent.path;
        await _ffi.extract(
          archive: file,
          outputDir: out,
          deleteSource: deleteSource,
          onProgress: (pct) =>
              onProgress?.call((i + pct / 100.0) / files.length * 100.0),
        );
        onLog?.call('[EXTRACT] ${p.basename(file)}');
      }
      onDone?.call(true, null);
    } catch (e) {
      onDone?.call(false, e.toString());
      throw OpenROMException(_errorFor(e), details: e.toString());
    }
  }

  static Future<String> generateM3u({
    required List<String> discFiles,
    required String outputDir,
    bool relative = true,
  }) async {
    if (discFiles.isEmpty) {
      throw OpenROMException(OpenROMError.conversionFailed,
          details: 'No disc files provided for M3U playlist.');
    }
    for (final f in discFiles) {
      if (!File(f).existsSync()) {
        throw OpenROMException(OpenROMError.fileNotFound,
            details: 'Disc file not found: $f');
      }
    }
    final ordered = _orderDiscs(discFiles);
    final target = Directory(outputDir)..createSync(recursive: true);
    final clean = p.basename(ordered.first).replaceAll(
        RegExp(r'\s*\((?:Disc|cd|disk)\s*\d+\)', caseSensitive: false), '');
    final ext = clean.lastIndexOf('.');
    final stem = ext == -1 ? clean : clean.substring(0, ext);
    final m3uPath = p.join(target.path, '$stem.m3u');
    final m3uDir = p.dirname(p.canonicalize(m3uPath));
    final buffer = StringBuffer();
    for (final disc in ordered) {
      buffer.writeln(relative
          ? p.relative(p.canonicalize(disc), from: m3uDir)
          : p.canonicalize(disc));
    }
    File(m3uPath).writeAsStringSync(buffer.toString());
    return m3uPath;
  }

  static List<String> _orderDiscs(List<String> files) {
    final indexed = files.asMap().entries.toList();
    int number(String path) {
      final m = RegExp(r'(?:disc|disk|cd)[\s\-_]*(\d+)', caseSensitive: false)
          .firstMatch(p.basename(path));
      return m == null ? 1 << 30 : int.tryParse(m.group(1)!) ?? 1 << 30;
    }

    indexed.sort((a, b) {
      final c = number(a.value).compareTo(number(b.value));
      return c != 0 ? c : a.key.compareTo(b.key);
    });
    return indexed.map((e) => e.value).toList();
  }

  static Future<String?> getToolPath(String tool) async {
    try {
      final path = _ffi.toolPathSync(tool);
      return path.isEmpty ? null : path;
    } catch (_) {
      return null;
    }
  }

  /// Compatibility entry point for the small set of Dreamcast operations that
  /// used to build an argv. These now hit the C ABI directly.
  static Future<ProcessResult> runCore(List<String> args) async {
    try {
      if (args.contains('--read-gdi')) {
        final path = args[args.indexOf('--read-gdi') + 1];
        return ProcessResult(0, 0, jsonEncode(await _ffi.gdi(path)), '');
      }
      if (args.contains('--read-ipbin')) {
        final path = args[args.indexOf('--read-ipbin') + 1];
        return ProcessResult(0, 0, jsonEncode(await _ffi.readIpbin(path)), '');
      }
      if (args.contains('--write-ipbin')) {
        final path = args[args.indexOf('--write-ipbin') + 1];
        String? title;
        String? region;
        var vga = false;
        for (var i = 0; i < args.length; i++) {
          if (args[i] == '--set-title' && i + 1 < args.length) {
            title = args[i + 1];
          }
          if (args[i] == '--set-region' && i + 1 < args.length) {
            region = args[i + 1];
          }
          if (args[i] == '--set-vga') vga = true;
        }
        final result = await _ffi.writeIpbin(
            path: path, title: title, region: region, vga: vga);
        return ProcessResult(0, 0, jsonEncode(result), '');
      }
      if (args.contains('--dcp')) {
        final dcp = args[args.indexOf('--dcp') + 1];
        final disc = args[args.indexOf('--disc-dir') + 1];
        final out = args[args.indexOf('--output') + 1];
        final result = await _ffi.dcpApply(
          dcpPath: dcp,
          discDir: disc,
          outputDir: out,
          ignoreChecksum: args.contains('--ignore-checksum'),
        );
        return ProcessResult(0, 0, jsonEncode(result), '');
      }
      throw StateError('Unsupported core operation: ${args.join(' ')}');
    } catch (e) {
      return ProcessResult(0, 1, '', e.toString());
    }
  }

  static Future<String> getVersion() async {
    final fallback = 'OpenROM v${AppVersion.current}';
    try {
      return 'OpenROM v${_ffi.versionSync()}';
    } catch (_) {
      return fallback;
    }
  }

  static OpenROMError _errorFor(Object e) {
    final text = e.toString().toLowerCase();
    if (text.contains('permission')) return OpenROMError.permissionDenied;
    if (text.contains('not found') || text.contains('no such file')) {
      return OpenROMError.fileNotFound;
    }
    if (text.contains('unsupported') || text.contains('cannot convert')) {
      return OpenROMError.unsupportedFormat;
    }
    return OpenROMError.conversionFailed;
  }
}
