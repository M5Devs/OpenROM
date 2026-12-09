// OpenROM — Universal ROM Compression Suite
// M5 Dev | GPL v3

import 'dart:async';
import 'dart:convert';
import 'dart:io';

import '../core/config.dart';
import '../ffi/openrom_ffi_service.dart';
import '../models/errors.dart';
import 'core_bridge.dart';

class HeaderInfo {
  final String system;
  final int headerSize;
  final bool hasHeader;
  final String confidence;

  HeaderInfo({
    required this.system,
    required this.headerSize,
    required this.hasHeader,
    required this.confidence,
  });

  factory HeaderInfo.fromJson(Map<String, dynamic> json) {
    return HeaderInfo(
      system: json['system'] ?? '',
      headerSize: (json['header_size'] as num?)?.toInt() ?? 0,
      hasHeader: json['has_header'] ?? false,
      confidence: json['confidence'] ?? 'unlikely',
    );
  }
}

class CueResult {
  final String cuePath;
  final String detectedMode;

  CueResult({required this.cuePath, required this.detectedMode});
}

class BinMergeResult {
  final String mergedBinPath;
  final String mergedCuePath;
  final int tracksCount;

  BinMergeResult({
    required this.mergedBinPath,
    required this.mergedCuePath,
    required this.tracksCount,
  });
}

/// One missing / mismatched chip or disk reported by the MAME auditor.
class ArcadeMissingEntry {
  final String kind; // 'rom' | 'disk'
  final String name;
  final int expectedSize;
  final String expectedCrc;
  final String reason; // 'missing' | 'crc_mismatch'
  final String actualCrc;
  final String? fromSet;

  ArcadeMissingEntry({
    required this.kind,
    required this.name,
    this.expectedSize = 0,
    this.expectedCrc = '',
    this.reason = 'missing',
    this.actualCrc = '',
    this.fromSet,
  });

  factory ArcadeMissingEntry.fromJson(Map<String, dynamic> json) {
    return ArcadeMissingEntry(
      kind: json['kind'] as String? ?? 'rom',
      name: json['name'] as String? ?? '',
      expectedSize: (json['expected_size'] as num?)?.toInt() ?? 0,
      expectedCrc: json['expected_crc'] as String? ?? '',
      reason: json['reason'] as String? ?? 'missing',
      actualCrc: json['actual_crc'] as String? ?? '',
      fromSet: json['from_set'] as String?,
    );
  }
}

/// Audit result for a single arcade machine.
class ArcadeGameAudit {
  final String name;
  final String description;
  final String status; // complete | missing_bios | missing_parent | ...
  final String statusLabel;
  final String detail;
  final bool isClone;
  final bool isBios;
  final int romsChecked;
  final int romsPresent;
  final int disksChecked;
  final int disksPresent;
  final List<String> missingBios;
  final List<String> missingParents;
  final List<ArcadeMissingEntry> missingRoms;
  final List<ArcadeMissingEntry> missingDisks;

  ArcadeGameAudit({
    required this.name,
    required this.description,
    required this.status,
    required this.statusLabel,
    required this.detail,
    this.isClone = false,
    this.isBios = false,
    this.romsChecked = 0,
    this.romsPresent = 0,
    this.disksChecked = 0,
    this.disksPresent = 0,
    this.missingBios = const [],
    this.missingParents = const [],
    this.missingRoms = const [],
    this.missingDisks = const [],
  });

  bool get isComplete => status == 'complete';

  factory ArcadeGameAudit.fromJson(Map<String, dynamic> json) {
    List<T> listOf<T>(String key, T Function(Map<String, dynamic>) f) =>
        (json[key] as List<dynamic>? ?? [])
            .cast<Map<String, dynamic>>()
            .map(f)
            .toList();
    return ArcadeGameAudit(
      name: json['name'] as String? ?? '',
      description: json['description'] as String? ?? '',
      status: json['status'] as String? ?? 'incomplete',
      statusLabel: json['status_label'] as String? ?? '',
      detail: json['detail'] as String? ?? '',
      isClone: json['is_clone'] as bool? ?? false,
      isBios: json['is_bios'] as bool? ?? false,
      romsChecked: (json['roms_checked'] as num?)?.toInt() ?? 0,
      romsPresent: (json['roms_present'] as num?)?.toInt() ?? 0,
      disksChecked: (json['disks_checked'] as num?)?.toInt() ?? 0,
      disksPresent: (json['disks_present'] as num?)?.toInt() ?? 0,
      missingBios: (json['missing_bios'] as List<dynamic>? ?? [])
          .map((e) => e.toString())
          .toList(),
      missingParents: (json['missing_parents'] as List<dynamic>? ?? [])
          .map((e) => e.toString())
          .toList(),
      missingRoms: listOf('missing_roms', ArcadeMissingEntry.fromJson),
      missingDisks: listOf('missing_disks', ArcadeMissingEntry.fromJson),
    );
  }
}

/// Aggregate MAME audit report for a whole collection.
class ArcadeAuditReport {
  final String datName;
  final String folder;
  final int totalGames;
  final int skippedDevices;
  final int complete;
  final int missingBios;
  final int missingParent;
  final int incomplete;
  final int missingChd;
  final int missingSet;
  final int errors;
  final double healthPercent;
  final List<ArcadeGameAudit> games;

  ArcadeAuditReport({
    required this.datName,
    required this.folder,
    required this.totalGames,
    this.skippedDevices = 0,
    this.complete = 0,
    this.missingBios = 0,
    this.missingParent = 0,
    this.incomplete = 0,
    this.missingChd = 0,
    this.missingSet = 0,
    this.errors = 0,
    this.healthPercent = 0,
    this.games = const [],
  });

  factory ArcadeAuditReport.fromJson(Map<String, dynamic> json) {
    return ArcadeAuditReport(
      datName: json['dat'] as String? ?? '',
      folder: json['folder'] as String? ?? '',
      totalGames: (json['total_games'] as num?)?.toInt() ?? 0,
      skippedDevices: (json['skipped_devices'] as num?)?.toInt() ?? 0,
      complete: (json['complete'] as num?)?.toInt() ?? 0,
      missingBios: (json['missing_bios'] as num?)?.toInt() ?? 0,
      missingParent: (json['missing_parent'] as num?)?.toInt() ?? 0,
      incomplete: (json['incomplete'] as num?)?.toInt() ?? 0,
      missingChd: (json['missing_chd'] as num?)?.toInt() ?? 0,
      missingSet: (json['missing_set'] as num?)?.toInt() ?? 0,
      errors: (json['errors'] as num?)?.toInt() ?? 0,
      healthPercent: (json['health_percent'] as num?)?.toDouble() ?? 0,
      games: (json['games'] as List<dynamic>? ?? [])
          .cast<Map<String, dynamic>>()
          .map(ArcadeGameAudit.fromJson)
          .toList(),
    );
  }
}

/// A single event emitted by the background watch-folder daemon.
class WatchEvent {
  final String type; // 'log' | 'progress' | 'done' | 'error'
  final String message;
  final String file;
  final double percent;
  final bool success;
  final String? error;

  const WatchEvent({
    required this.type,
    this.message = '',
    this.file = '',
    this.percent = 0,
    this.success = false,
    this.error,
  });

  factory WatchEvent.fromJson(Map<String, dynamic> json) {
    return WatchEvent(
      type: json['type'] as String? ?? 'log',
      message: json['message'] as String? ?? '',
      file: json['file'] as String? ?? '',
      percent: (json['percent'] as num?)?.toDouble() ?? 0,
      success: json['success'] as bool? ?? false,
      error: json['error'] as String?,
    );
  }
}

/// Owns a `openrom-core --watch …` child process for the lifetime of a watch
/// session. Events are forwarded to [onEvent]; [stop] terminates the child.
class WatchFolderSession {
  Process? _process;
  bool _stopping = false;

  bool get isRunning => _process != null;

  Future<void> start({
    required String inputDir,
    required String outputDir,
    required String format,
    String compression = 'Normal',
    bool deleteSource = false,
    required void Function(WatchEvent event) onEvent,
    void Function(Object error)? onError,
  }) async {
    if (_process != null) return;
    if (!await CoreBridge.coreExists()) {
      throw OpenROMException(OpenROMError.coreNotFound);
    }

    final corePath = await CoreBridge.getCoreExecutablePath();
    final List<String> args = [];
    if (corePath.endsWith('python3') || corePath.endsWith('python')) {
      args.add('main.py');
    }
    args.addAll([
      '--json',
      '--watch',
      inputDir,
      '--format',
      format,
      '--compression',
      compression,
      '--output',
      outputDir,
    ]);
    if (deleteSource) args.add('--delete-source');

    final process = await Process.start(corePath, args);
    _process = process;
    _stopping = false;

    process.stdout
        .transform(utf8.decoder)
        .transform(const LineSplitter())
        .listen((line) {
      if (line.trim().isEmpty) return;
      try {
        final Map<String, dynamic> event = jsonDecode(line);
        onEvent(WatchEvent.fromJson(Map<String, dynamic>.from(event)));
      } catch (_) {
        onEvent(WatchEvent(type: 'log', message: line));
      }
    });

    process.stderr
        .transform(utf8.decoder)
        .transform(const LineSplitter())
        .listen((line) {
      if (line.trim().isNotEmpty) {
        onEvent(WatchEvent(type: 'log', message: '[stderr] $line'));
      }
    });

    // Reap the child so a crash surfaces instead of leaving a phantom session.
    unawaited(process.exitCode.then((code) {
      _process = null;
      if (!_stopping) {
        onEvent(WatchEvent(
          type: 'error',
          message: 'Watch daemon stopped unexpectedly (exit $code)',
        ));
      }
    }).catchError((Object e) {
      _process = null;
      onError?.call(e);
    }));
  }

  Future<void> stop() async {
    final process = _process;
    if (process == null) return;
    _stopping = true;
    process.kill();
    _process = null;
  }
}

/// Result of hashing a ROM file.
class HashResult {
  final String filePath;
  final int size;
  final String sizeHuman;
  final String crc32;
  final String md5;
  final String sha1;
  final String sha256;

  HashResult({
    required this.filePath,
    required this.size,
    required this.sizeHuman,
    required this.crc32,
    required this.md5,
    required this.sha1,
    required this.sha256,
  });

  factory HashResult.fromJson(String filePath, Map<String, dynamic> json) {
    return HashResult(
      filePath: filePath,
      size: (json['size'] as num?)?.toInt() ?? 0,
      sizeHuman: json['size_human'] as String? ?? '0 B',
      crc32: json['crc32'] as String? ?? '',
      md5: json['md5'] as String? ?? '',
      sha1: json['sha1'] as String? ?? '',
      sha256: json['sha256'] as String? ?? '',
    );
  }
}

class ToolsService {
  final OpenRomFfiService _ffi = OpenRomFfiService.instance;

  Future<CueResult> generateCue({
    required String binPath,
    String? outputDir,
  }) async {
    if (!File(binPath).existsSync()) {
      throw OpenROMException(OpenROMError.fileNotFound,
          details: 'BIN file not found: $binPath');
    }
    try {
      final out = await _ffi.generateCue(
        binPath: binPath,
        outputDir: outputDir ?? '',
      );
      return CueResult(cuePath: out, detectedMode: 'MODE2/2352');
    } catch (e) {
      throw OpenROMException(OpenROMError.conversionFailed,
          details: e.toString());
    }
  }

  Future<BinMergeResult> mergeBins({
    required String cuePath,
    String? outputDir,
    ProgressCallback? onProgress,
  }) async {
    if (!File(cuePath).existsSync()) {
      throw OpenROMException(OpenROMError.fileNotFound,
          details: 'CUE file not found: $cuePath');
    }
    try {
      final r = await _ffi.mergeBins(cuePath,
          outputDir: outputDir, onProgress: onProgress);
      return BinMergeResult(
        mergedBinPath: r['merged_bin'] as String? ?? '',
        mergedCuePath: r['merged_cue'] as String? ?? '',
        tracksCount: 0,
      );
    } catch (e) {
      throw OpenROMException(OpenROMError.conversionFailed,
          details: e.toString());
    }
  }

  Future<HashResult> hashRom(String romPath,
      {ProgressCallback? onProgress}) async {
    if (!File(romPath).existsSync()) {
      throw OpenROMException(OpenROMError.fileNotFound,
          details: 'ROM file not found: $romPath');
    }
    try {
      final r = await _ffi.hashFile(romPath, onProgress: onProgress);
      return HashResult(
        filePath: romPath,
        size: (r['size'] as num?)?.toInt() ?? 0,
        sizeHuman: r['size_human'] as String? ?? '0 B',
        crc32: r['crc32'] as String? ?? '',
        md5: r['md5'] as String? ?? '',
        sha1: r['sha1'] as String? ?? '',
        sha256: r['sha256'] as String? ?? '',
      );
    } catch (e) {
      throw OpenROMException(OpenROMError.conversionFailed,
          details: e.toString());
    }
  }

  Future<HeaderInfo?> detectHeader(String romPath) async {
    if (!File(romPath).existsSync()) {
      throw OpenROMException(OpenROMError.fileNotFound,
          details: 'ROM file not found: $romPath');
    }
    final r = await _ffi.detectHeader(romPath);
    if ((r['success'] as num?)?.toInt() == 0) return null;
    return HeaderInfo(
      system: r['system'] as String? ?? '',
      headerSize: (r['header_size'] as num?)?.toInt() ?? 0,
      hasHeader: r['has_header'] as bool? ?? false,
      confidence: r['confidence'] as String? ?? 'unlikely',
    );
  }

  Future<String> removeHeader({
    required String romPath,
    String? outputDir,
    bool backup = true,
  }) async {
    if (!File(romPath).existsSync()) {
      throw OpenROMException(OpenROMError.fileNotFound,
          details: 'ROM file not found: $romPath');
    }
    try {
      return await _ffi.removeHeader(romPath,
          outputDir: outputDir, backup: backup);
    } catch (e) {
      throw OpenROMException(OpenROMError.conversionFailed,
          details: e.toString());
    }
  }

  String get _datsDir {
    final dir = Directory('${getDirectoryConfig()}/dats')
      ..createSync(recursive: true);
    return dir.path;
  }

  Future<Map<String, dynamic>> importDat(String datPath) async {
    if (!File(datPath).existsSync()) {
      throw OpenROMException(OpenROMError.fileNotFound,
          details: 'DAT file not found: $datPath');
    }
    final header = await _ffi.datHeader(datPath);
    final name = header['name'] as String? ?? 'DAT';
    final safe = name.replaceAll(RegExp(r'[^a-zA-Z0-9 ._\-\(\)]'), '_');
    final stored = '$_datsDir/$safe.dat';
    await File(datPath).copy(stored);
    return {
      ...header,
      'system': name,
      'stored_path': stored,
    };
  }

  Future<List<Map<String, dynamic>>> listDats() async {
    final result = <Map<String, dynamic>>[];
    final dir = Directory(_datsDir);
    if (!dir.existsSync()) return result;
    final entries = dir.listSync()..sort((a, b) => a.path.compareTo(b.path));
    for (final entry in entries) {
      if (entry is! File || !entry.path.toLowerCase().endsWith('.dat'))
        continue;
      try {
        final header = await _ffi.datHeader(entry.path);
        result.add({
          ...header,
          'system': header['name'] ?? '',
          'stored_path': entry.path
        });
      } catch (_) {}
    }
    return result;
  }

  Future<void> removeDat(String storedPath) async {
    final file = File(storedPath);
    if (file.existsSync()) await file.delete();
  }

  Future<List<Map<String, dynamic>>> scanRoms(
    String folderPath, {
    void Function(String filename, double percent)? onProgress,
  }) async {
    final dats = await listDats();
    final paths = dats.map((d) => d['stored_path'] as String).toList();
    final result = await _ffi.romScan(folderPath, paths);
    final files = (result['files'] as List? ?? const [])
        .whereType<Map>()
        .map((e) => Map<String, dynamic>.from(e))
        .toList();
    return files;
  }

  Future<List<Map<String, dynamic>>> renameRoms(
    String folderPath, {
    bool dryRun = true,
  }) async {
    final scan = await scanRoms(folderPath);
    final result = await _ffi.renameRoms(
      jsonEncode({'files': scan}),
      dryRun: dryRun,
    );
    return (result['renames'] as List? ?? const [])
        .whereType<Map>()
        .map((e) => Map<String, dynamic>.from(e))
        .toList();
  }

  Future<Map<String, dynamic>> filter1G1R({
    required String folderPath,
    List<String>? regionPriority,
    bool dryRun = true,
  }) async {
    return _ffi.oneG1R(
      folder: folderPath,
      regionPriority: regionPriority,
      dryRun: dryRun,
    );
  }

  Future<ArcadeAuditReport> auditMame({
    required String datPath,
    required String folderPath,
    bool onlyPresent = false,
    bool includeBios = false,
    void Function(int done, int total)? onProgress,
  }) async {
    if (!File(datPath).existsSync()) {
      throw OpenROMException(OpenROMError.fileNotFound,
          details: 'DAT file not found: $datPath');
    }
    final result = await _ffi.mameAudit(
      datPath: datPath,
      folder: folderPath,
      onlyPresent: onlyPresent,
      includeBios: includeBios,
    );
    return ArcadeAuditReport.fromJson(result);
  }
}
