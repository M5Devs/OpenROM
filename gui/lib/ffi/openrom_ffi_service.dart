// OpenROM — Universal ROM Compression Suite
// M5 Dev | GPL v3

import 'dart:async';
import 'dart:convert';
import 'dart:ffi';
import 'dart:io';
import 'dart:isolate';

import 'package:ffi/ffi.dart';

import 'openrom_bindings.dart';

typedef FfiProgress = void Function(double percent);
typedef FfiLog = void Function(String line);

/// Loads the C++ core and executes each native operation in a worker isolate.
///
/// The shared library is never touched from the Flutter UI isolate. Every
/// operation that can block (hashing, conversion, compression, DAT scans,
/// plugin archives) is sent to a short-lived isolate; progress is streamed
/// back over a SendPort.
class OpenRomFfiService {
  OpenRomFfiService._();
  static final OpenRomFfiService instance = OpenRomFfiService._();

  String? _cachedPath;

  static String get _libName => Platform.isWindows
      ? 'openrom.dll'
      : (Platform.isMacOS ? 'libopenrom.dylib' : 'libopenrom.so');

  /// Resolves the shared library next to the executable, inside `lib/`, or in
  /// a development build tree. `OPENROM_LIB_PATH` overrides everything.
  String resolveLibraryPath() {
    if (_cachedPath != null && File(_cachedPath!).existsSync())
      return _cachedPath!;
    final env = Platform.environment['OPENROM_LIB_PATH'];
    final exeDir = File(Platform.resolvedExecutable).parent.path;
    final candidates = <String>[
      if (env != null && env.isNotEmpty) env,
      '$exeDir${Platform.pathSeparator}$_libName',
      '$exeDir${Platform.pathSeparator}lib${Platform.pathSeparator}$_libName',
      '$exeDir${Platform.pathSeparator}..${Platform.pathSeparator}lib${Platform.pathSeparator}$_libName',
      '$exeDir${Platform.pathSeparator}..${Platform.pathSeparator}Frameworks${Platform.pathSeparator}$_libName',
      '${Directory.current.path}${Platform.pathSeparator}$_libName',
      '${Directory.current.path}${Platform.pathSeparator}lib${Platform.pathSeparator}$_libName',
      '${Directory.current.path}${Platform.pathSeparator}..${Platform.pathSeparator}core${Platform.pathSeparator}build${Platform.pathSeparator}$_libName',
      '${Directory.current.path}${Platform.pathSeparator}..${Platform.pathSeparator}core${Platform.pathSeparator}build${Platform.pathSeparator}Release${Platform.pathSeparator}$_libName',
      '${Directory.current.path}${Platform.pathSeparator}..${Platform.pathSeparator}build${Platform.pathSeparator}$_libName',
    ];
    for (final candidate in candidates) {
      if (File(candidate).existsSync()) {
        _cachedPath = candidate;
        return candidate;
      }
    }
    throw StateError(
      'C++ core library not found. Looked for $_libName next to the app and '
      'in core/build. Set OPENROM_LIB_PATH to override.',
    );
  }

  Future<String> _path() async => resolveLibraryPath();

  String versionSync() {
    final b = OpenRomBindings.open(resolveLibraryPath());
    return b.version;
  }

  String toolPathSync(String tool) {
    final b = OpenRomBindings.open(resolveLibraryPath());
    final path = b.toolPath(tool);
    if (path.isEmpty) throw StateError('Tool not found: $tool');
    return path;
  }

  Future<Map<String, dynamic>> detectFile(String path) =>
      _run<Map<String, dynamic>>('detect', {'path': path});

  Future<List<dynamic>> detectFolder(String path) =>
      _run<List<dynamic>>('detectFolder', {'path': path});

  Future<Map<String, dynamic>> hashFile(String path,
          {FfiProgress? onProgress}) =>
      _run<Map<String, dynamic>>('hash', {'path': path},
          onProgress: onProgress);

  Future<Map<String, dynamic>> hashFileJson(String path) =>
      _run<Map<String, dynamic>>('hashJson', {'path': path});

  Future<Map<String, dynamic>> detectHeader(String path) =>
      _run<Map<String, dynamic>>('header', {'path': path});

  Future<Map<String, dynamic>> convert({
    required String input,
    required String outputDir,
    required String targetFormat,
    String compression = 'Normal',
    bool verify = false,
    bool simd = false,
    String? forcePlatform,
    String? media,
    String? audioCodec,
    FfiProgress? onProgress,
  }) =>
      _run<Map<String, dynamic>>(
          'convert',
          {
            'input': input,
            'outputDir': outputDir,
            'targetFormat': targetFormat,
            'compression': compression,
            'verify': verify,
            'simd': simd,
            'forcePlatform': forcePlatform ?? '',
            'media': media ?? '',
            'audioCodec': audioCodec ?? '',
          },
          onProgress: onProgress);

  Future<Map<String, dynamic>> compress({
    required String input,
    required String outputDir,
    required String format,
    String level = 'normal',
    bool deleteSource = false,
    FfiProgress? onProgress,
  }) =>
      _run<Map<String, dynamic>>(
          'compress',
          {
            'input': input,
            'outputDir': outputDir,
            'format': format,
            'level': level,
            'deleteSource': deleteSource,
          },
          onProgress: onProgress);

  Future<Map<String, dynamic>> extract({
    required String archive,
    required String outputDir,
    bool deleteSource = false,
    FfiProgress? onProgress,
  }) =>
      _run<Map<String, dynamic>>(
          'extract',
          {
            'archive': archive,
            'outputDir': outputDir,
            'deleteSource': deleteSource,
          },
          onProgress: onProgress);

  Future<Map<String, dynamic>> patch({
    required String patchPath,
    required String romPath,
    required String outputPath,
    bool ignoreChecksum = false,
  }) =>
      _run<Map<String, dynamic>>('patch', {
        'patchPath': patchPath,
        'romPath': romPath,
        'outputPath': outputPath,
        'ignoreChecksum': ignoreChecksum,
      });

  Future<Map<String, dynamic>> buildPatch({
    required String originalPath,
    required String modifiedPath,
    required String outputPath,
    required String format,
    String description = 'Created with OpenROM',
    int imageType = 0,
    FfiProgress? onProgress,
  }) =>
      _run<Map<String, dynamic>>(
          'buildPatch',
          {
            'originalPath': originalPath,
            'modifiedPath': modifiedPath,
            'outputPath': outputPath,
            'format': format,
            'description': description,
            'imageType': imageType,
          },
          onProgress: onProgress);

  Future<Map<String, dynamic>> dcpBuild({
    required String originalDir,
    required String modifiedDir,
    required String outputPath,
    bool useXdelta = true,
  }) =>
      _run<Map<String, dynamic>>('dcpBuild', {
        'originalDir': originalDir,
        'modifiedDir': modifiedDir,
        'outputPath': outputPath,
        'useXdelta': useXdelta,
      });

  Future<Map<String, dynamic>> dcpApply({
    required String dcpPath,
    required String discDir,
    required String outputDir,
    bool ignoreChecksum = false,
  }) =>
      _run<Map<String, dynamic>>('dcpApply', {
        'dcpPath': dcpPath,
        'discDir': discDir,
        'outputDir': outputDir,
        'ignoreChecksum': ignoreChecksum,
      });

  Future<Map<String, dynamic>> mameAudit({
    required String datPath,
    required String folder,
    bool verifyCrc = false,
    bool reportMissingSets = true,
    bool onlyPresent = false,
    bool includeBios = false,
  }) =>
      _run<Map<String, dynamic>>('mameAudit', {
        'datPath': datPath,
        'folder': folder,
        'verifyCrc': verifyCrc,
        'reportMissingSets': reportMissingSets,
        'onlyPresent': onlyPresent,
        'includeBios': includeBios,
      });

  Future<Map<String, dynamic>> romScan(String folder, List<String> datPaths) =>
      _run<Map<String, dynamic>>(
          'romScan', {'folder': folder, 'datPaths': datPaths});

  Future<Map<String, dynamic>> renameRoms(String scanJson,
          {bool dryRun = true}) =>
      _run<Map<String, dynamic>>(
          'renameRoms', {'scanJson': scanJson, 'dryRun': dryRun});

  Future<Map<String, dynamic>> oneG1R({
    required String folder,
    List<String>? regionPriority,
    bool dryRun = true,
    bool moveDuplicates = false,
  }) =>
      _run<Map<String, dynamic>>('oneG1R', {
        'folder': folder,
        'priority': (regionPriority ?? []).join(','),
        'dryRun': dryRun,
        'moveDuplicates': moveDuplicates,
      });

  Future<Map<String, dynamic>> mergeBins(String cuePath,
          {String? outputDir, FfiProgress? onProgress}) =>
      _run<Map<String, dynamic>>(
          'mergeBins',
          {
            'cuePath': cuePath,
            'outputDir': outputDir ?? '',
          },
          onProgress: onProgress);

  Future<String> removeHeader(String path,
          {String? outputDir, bool backup = true}) =>
      _run<String>('removeHeader', {
        'path': path,
        'outputDir': outputDir ?? '',
        'backup': backup,
      });

  Future<Map<String, dynamic>> gdi(String path) =>
      _run<Map<String, dynamic>>('gdi', {'path': path});

  Future<Map<String, dynamic>> datHeader(String path) =>
      _run<Map<String, dynamic>>('datHeader', {'path': path});

  Future<Map<String, dynamic>> readIpbin(String path) =>
      _run<Map<String, dynamic>>('readIpbin', {'path': path});

  Future<Map<String, dynamic>> writeIpbin({
    required String path,
    String? title,
    String? region,
    bool? vga,
  }) =>
      _run<Map<String, dynamic>>('writeIpbin', {
        'path': path,
        'title': title ?? '',
        'region': region ?? '',
        'vga': vga ?? false,
      });

  Future<String> generateCue({required String binPath, String? outputDir}) =>
      _run<String>(
          'generateCue', {'binPath': binPath, 'outputDir': outputDir ?? ''});

  Future<Map<String, dynamic>> pluginInit({
    required String targetDir,
    String name = '',
    String id = '',
    String category = '',
    String coreVersion = '3.9.0',
  }) =>
      _run<Map<String, dynamic>>('pluginInit', {
        'targetDir': targetDir,
        'name': name,
        'id': id,
        'category': category,
        'coreVersion': coreVersion,
      });

  Future<Map<String, dynamic>> pluginValidate(String path,
          {String coreVersion = '3.9.0'}) =>
      _run<Map<String, dynamic>>(
          'pluginValidate', {'path': path, 'coreVersion': coreVersion});

  Future<Map<String, dynamic>> pluginInspect(String dir, String id) =>
      _run<Map<String, dynamic>>('pluginInspect', {'dir': dir, 'id': id});

  Future<Map<String, dynamic>> pluginRunAction({
    required String dir,
    required String id,
    required String action,
    required Map<String, dynamic> fields,
    required String outputDir,
    FfiProgress? onProgress,
    FfiLog? onLog,
  }) =>
      _run<Map<String, dynamic>>(
        'pluginRunAction',
        {
          'dir': dir,
          'id': id,
          'action': action,
          'fields': fields,
          'outputDir': outputDir,
        },
        onProgress: onProgress,
        onLog: onLog,
      );

  Future<Map<String, dynamic>> pluginPack(String dir,
          {String? outputPath, String coreVersion = '3.9.0'}) =>
      _run<Map<String, dynamic>>('pluginPack', {
        'dir': dir,
        'outputPath': outputPath ?? '',
        'coreVersion': coreVersion,
      });

  List<dynamic> pluginListSync(String dir, {String coreVersion = '3.9.0'}) {
    final b = OpenRomBindings.open(resolveLibraryPath());
    final json = _jsonMap(b.pluginList(dir, coreVersion));
    return (json['plugins'] as List?) ?? <dynamic>[];
  }

  Future<List<dynamic>> pluginList(String dir,
          {String coreVersion = '3.9.0'}) async =>
      pluginListSync(dir, coreVersion: coreVersion);

  Future<Map<String, dynamic>> pluginInstall(String archive, String dir,
          {String expectedSha256 = '',
          String expectedId = '',
          String expectedVersion = '',
          String coreVersion = '3.9.0'}) =>
      _run<Map<String, dynamic>>('pluginInstall', {
        'archive': archive,
        'dir': dir,
        'sha': expectedSha256,
        'id': expectedId,
        'version': expectedVersion,
        'coreVersion': coreVersion,
      });

  Future<Map<String, dynamic>> pluginUninstall(String dir, String id) =>
      _run<Map<String, dynamic>>('pluginUninstall', {'dir': dir, 'id': id});

  Future<Map<String, dynamic>> pluginRun({
    required String dir,
    required String id,
    required String from,
    required String to,
    required String input,
    required String outputDir,
    String cuePath = '',
  }) =>
      _run<Map<String, dynamic>>('pluginRun', {
        'dir': dir,
        'id': id,
        'from': from,
        'to': to,
        'input': input,
        'outputDir': outputDir,
        'cue': cuePath,
      });

  Future<T> _run<T>(String op, Map<String, Object?> args,
      {FfiProgress? onProgress, FfiLog? onLog}) async {
    final libPath = await _path();
    final receive = ReceivePort();
    final errors = ReceivePort();
    final completer = Completer<T>();
    final isolate = await Isolate.spawn(
      _ffiWorker,
      <String, Object?>{
        'op': op,
        'args': args,
        'libPath': libPath,
        'send': receive.sendPort
      },
      onError: errors.sendPort,
    );
    late StreamSubscription<dynamic> sub;
    late StreamSubscription<dynamic> errSub;
    sub = receive.listen((message) {
      if (message is Map && message['type'] == 'progress') {
        onProgress?.call((message['value'] as num).toDouble());
        return;
      }
      if (message is Map && message['type'] == 'log') {
        onLog?.call(message['value'] as String);
        return;
      }
      if (message is Map && message['type'] == 'error') {
        if (!completer.isCompleted)
          completer.completeError(StateError(message['error'] as String));
      } else if (message is Map && message['type'] == 'result') {
        if (!completer.isCompleted) completer.complete(message['data'] as T);
      }
      receive.close();
    });
    errSub = errors.listen((message) {
      if (!completer.isCompleted) {
        completer.completeError(StateError('FFI worker failed: $message'));
      }
      errors.close();
    });
    try {
      return await completer.future;
    } finally {
      sub.cancel();
      errSub.cancel();
      receive.close();
      errors.close();
      isolate.kill(priority: Isolate.immediate);
    }
  }
}

void _ffiWorker(Map<String, Object?> message) {
  final send = message['send'] as SendPort;
  try {
    final data = _dispatch(
      message['op'] as String,
      (message['args'] as Map).cast<String, Object?>(),
      OpenRomBindings.open(message['libPath'] as String),
      send,
    );
    send.send(<String, Object?>{'type': 'result', 'data': data});
  } catch (e) {
    send.send(<String, Object?>{'type': 'error', 'error': e.toString()});
  }
}

dynamic _dispatch(
    String op, Map<String, Object?> a, OpenRomBindings b, SendPort send) {
  switch (op) {
    case 'detect':
      return _jsonMap(b.detectFileJson(a['path'] as String));
    case 'detectFolder':
      return _jsonList(b.detectFolderJson(a['path'] as String));
    case 'hash':
      return _hash(b, a['path'] as String, send);
    case 'hashJson':
      return _jsonMap(b.hashFileJson(a['path'] as String));
    case 'header':
      return _header(b, a['path'] as String);
    case 'convert':
      return _convert(b, a, send);
    case 'compress':
      return _compress(b, a, send);
    case 'extract':
      return _extract(b, a, send);
    case 'patch':
      return _patch(b, a);
    case 'buildPatch':
      return _buildPatch(b, a, send);
    case 'dcpBuild':
      return _dcpCall((out) => b.dcpBuild(
          a['originalDir'] as String,
          a['modifiedDir'] as String,
          a['outputPath'] as String,
          (a['useXdelta'] as bool) ? 1 : 0,
          out));
    case 'dcpApply':
      return _dcpCall((out) => b.dcpApply(
          a['dcpPath'] as String,
          a['discDir'] as String,
          a['outputDir'] as String,
          (a['ignoreChecksum'] as bool) ? 1 : 0,
          out));
    case 'mameAudit':
      return _jsonMap(b.mameAudit(
          a['datPath'] as String,
          a['folder'] as String,
          a['verifyCrc'] as bool,
          a['reportMissingSets'] as bool,
          a['onlyPresent'] as bool,
          a['includeBios'] as bool));
    case 'romScan':
      return _jsonMap(b.romScan(
          a['folder'] as String, (a['datPaths'] as List).cast<String>()));
    case 'renameRoms':
      return _jsonMap(
          b.renameRoms(a['scanJson'] as String, a['dryRun'] as bool));
    case 'oneG1R':
      return _jsonMap(b.oneG1R(a['folder'] as String, a['priority'] as String,
          a['dryRun'] as bool, a['moveDuplicates'] as bool));
    case 'mergeBins':
      return _mergeBins(b, a, send);
    case 'removeHeader':
      return _removeHeader(b, a);
    case 'gdi':
      return _jsonList(b.gdiJson(a['path'] as String));
    case 'datHeader':
      return _jsonMap(b.datHeaderJson(a['path'] as String));
    case 'readIpbin':
      return _readIpbin(b, a['path'] as String);
    case 'writeIpbin':
      return _writeIpbin(b, a);
    case 'generateCue':
      return _generateCue(b, a['binPath'] as String, a['outputDir'] as String);
    case 'pluginInit':
      return _jsonMap(b.pluginInit(
          a['targetDir'] as String,
          a['name'] as String,
          a['id'] as String,
          a['category'] as String,
          a['coreVersion'] as String));
    case 'pluginValidate':
      return _jsonMap(
          b.pluginValidate(a['path'] as String, a['coreVersion'] as String));
    case 'pluginInspect':
      return _jsonMap(b.pluginInspect(a['dir'] as String, a['id'] as String));
    case 'pluginRunAction':
      return _pluginRunAction(b, a, send);
    case 'pluginPack':
      return _jsonMap(b.pluginPack(a['dir'] as String,
          a['outputPath'] as String, a['coreVersion'] as String));
    case 'pluginList':
      final json = _jsonMap(
          b.pluginList(a['dir'] as String, a['coreVersion'] as String));
      return (json['plugins'] as List?) ?? <dynamic>[];
    case 'pluginInstall':
      return _jsonMap(b.pluginInstall(
          a['archive'] as String,
          a['dir'] as String,
          a['sha'] as String,
          a['id'] as String,
          a['version'] as String,
          a['coreVersion'] as String));
    case 'pluginUninstall':
      return _jsonMap(b.pluginUninstall(a['dir'] as String, a['id'] as String));
    case 'pluginRun':
      return _jsonMap(b.pluginRun(
          a['dir'] as String,
          a['id'] as String,
          a['from'] as String,
          a['to'] as String,
          a['input'] as String,
          a['outputDir'] as String,
          a['cue'] as String));
    default:
      throw StateError('Unknown FFI operation: $op');
  }
}

Map<String, dynamic> _jsonMap(String raw) {
  final decoded = jsonDecode(raw);
  if (decoded is Map<String, dynamic>) {
    final error = decoded['error'];
    if (error != null && decoded.length == 1)
      throw StateError(error.toString());
    return decoded;
  }
  throw StateError('Expected JSON object, got: $raw');
}

List<dynamic> _jsonList(String raw) {
  final decoded = jsonDecode(raw);
  if (decoded is List) return decoded;
  if (decoded is Map && decoded['error'] != null)
    throw StateError(decoded['error'].toString());
  throw StateError('Expected JSON list, got: $raw');
}

String _str(Array<Uint8> chars) => _arrayStr(chars, 512);

String _arrayStr(Array<Uint8> chars, int capacity) {
  final bytes = <int>[];
  for (var i = 0; i < capacity; i++) {
    if (chars[i] == 0) break;
    bytes.add(chars[i]);
  }
  return utf8.decode(bytes, allowMalformed: true);
}

String _chars(Pointer<Utf8> p, int maxBytes) {
  final bytes = <int>[];
  final raw = p.cast<Uint8>();
  for (var i = 0; i < maxBytes; i++) {
    if (raw[i] == 0) break;
    bytes.add(raw[i]);
  }
  return utf8.decode(bytes, allowMalformed: true);
}

void _setStr(Array<Uint8> chars, String value, int capacity) {
  final bytes = utf8.encode(value);
  final n = bytes.length < capacity - 1 ? bytes.length : capacity - 1;
  for (var i = 0; i < n; i++) {
    chars[i] = bytes[i];
  }
  chars[n] = 0;
}

Map<String, dynamic> _hash(OpenRomBindings b, String path, SendPort send) {
  final out = calloc<OpenRomHashResult>();
  final cb = _callback(send, allocate: true);
  try {
    final ok = b.hashFileEx(path, out, cb.pointer, nullptr);
    if (ok == 0) throw StateError(b.lastError());
    final r = out.ref;
    return {
      'crc32': _str(r.crc32),
      'md5': _str(r.md5),
      'sha1': _str(r.sha1),
      'sha256': _str(r.sha256),
      'size': r.size,
      'size_human': _str(r.sizeHuman),
    };
  } finally {
    cb.close();
    calloc.free(out);
  }
}

Map<String, dynamic> _header(OpenRomBindings b, String path) {
  final out = calloc<OpenRomHeaderInfo>();
  try {
    final ok = b.detectHeader(path, out);
    final r = out.ref;
    return {
      'success': ok,
      'system': _str(r.system),
      'header_size': r.headerSize,
      'has_header': r.hasHeader != 0,
      'confidence': _str(r.confidence),
    };
  } finally {
    calloc.free(out);
  }
}

Map<String, dynamic> _pluginRunAction(
    OpenRomBindings b, Map<String, Object?> a, SendPort send) {
  final out = calloc<OpenRomPluginActionResult>();
  final progress =
      NativeCallable<Void Function(Double, Pointer<Void>)>.isolateLocal(
          (double percent, Pointer<Void> _) {
    send.send(<String, Object?>{'type': 'progress', 'value': percent});
  });
  final log =
      NativeCallable<Void Function(Pointer<Utf8>, Pointer<Void>)>.isolateLocal(
          (Pointer<Utf8> line, Pointer<Void> _) {
    send.send(<String, Object?>{'type': 'log', 'value': line.toDartString()});
  });
  try {
    final ok = b.pluginRunAction(
      a['dir'] as String,
      a['id'] as String,
      a['action'] as String,
      jsonEncode(a['fields']),
      a['outputDir'] as String,
      out,
      progress.nativeFunction,
      log.nativeFunction,
      nullptr,
    );
    final r = out.ref;
    if (ok == 0) throw StateError(_str(r.error));
    return {
      'success': true,
      'exit_code': r.exitCode,
      'output_path': _str(r.outputPath),
    };
  } finally {
    progress.close();
    log.close();
    calloc.free(out);
  }
}

Map<String, dynamic> _convert(
    OpenRomBindings b, Map<String, Object?> a, SendPort send) {
  final opts = calloc<OpenRomConversionOptions>();
  final out = calloc<OpenRomConversionResult>();
  final strings = <Pointer<Utf8>>[];
  final cb = _callback(send, allocate: true);
  try {
    Pointer<Utf8> s(String key) {
      final p = (a[key] as String).toNativeUtf8();
      strings.add(p);
      return p;
    }

    opts.ref
      ..targetFormat = s('targetFormat')
      ..compression = s('compression')
      ..verify = (a['verify'] as bool) ? 1 : 0
      ..simd = (a['simd'] as bool) ? 1 : 0
      ..forcePlatform = s('forcePlatform')
      ..media = s('media')
      ..audioCodec = s('audioCodec');
    final ok = b.convert(a['input'] as String, a['outputDir'] as String, opts,
        out, cb.pointer, nullptr);
    final r = out.ref;
    if (ok == 0) throw StateError(_str(r.error));
    return {
      'success': true,
      'original_size': r.originalSize,
      'output_size': r.outputSize
    };
  } finally {
    cb.close();
    for (final p in strings) {
      malloc.free(p);
    }
    calloc.free(opts);
    calloc.free(out);
  }
}

Map<String, dynamic> _extract(
    OpenRomBindings b, Map<String, Object?> a, SendPort send) {
  final out = calloc<OpenRomCompressionResult>();
  final cb = _callback(send, allocate: true);
  try {
    final ok = b.extract(a['archive'] as String, a['outputDir'] as String,
        (a['deleteSource'] as bool) ? 1 : 0, out, cb.pointer, nullptr);
    final err = _str(out.ref.error);
    if (ok == 0) throw StateError(err);
    return {'success': true};
  } finally {
    cb.close();
    calloc.free(out);
  }
}

Map<String, dynamic> _compress(
    OpenRomBindings b, Map<String, Object?> a, SendPort send) {
  final out = calloc<OpenRomCompressionResult>();
  final cb = _callback(send, allocate: true);
  try {
    final ok = b.compress(
        a['input'] as String,
        a['outputDir'] as String,
        a['format'] as String,
        a['level'] as String,
        (a['deleteSource'] as bool) ? 1 : 0,
        out,
        cb.pointer,
        nullptr);
    final err = _str(out.ref.error);
    if (ok == 0) throw StateError(err);
    return {'success': true};
  } finally {
    cb.close();
    calloc.free(out);
  }
}

Map<String, dynamic> _patch(OpenRomBindings b, Map<String, Object?> a) {
  final out = calloc<OpenRomPatchResult>();
  try {
    final ok = b.patch(a['patchPath'] as String, a['romPath'] as String,
        a['outputPath'] as String, (a['ignoreChecksum'] as bool) ? 1 : 0, out);
    final r = out.ref;
    if (ok == 0) throw StateError(_str(r.error));
    return {'success': true, 'format': _str(r.format)};
  } finally {
    calloc.free(out);
  }
}

Map<String, dynamic> _buildPatch(
    OpenRomBindings b, Map<String, Object?> a, SendPort send) {
  final out = calloc<OpenRomPatchBuildResult>();
  final cb = _callback(send, allocate: true);
  try {
    final ok = b.buildPatch(
      a['originalPath'] as String,
      a['modifiedPath'] as String,
      a['outputPath'] as String,
      a['format'] as String,
      a['description'] as String,
      a['imageType'] as int,
      out,
      cb.pointer,
      nullptr,
    );
    final r = out.ref;
    if (ok == 0) throw StateError(_str(r.error));
    return {
      'success': true,
      'format': _str(r.format),
      'output_path': _arrayStr(r.outputPath, 1024),
      'manifest_path': _arrayStr(r.manifestPath, 1024),
      'output_size': r.outputSize,
    };
  } finally {
    cb.close();
    calloc.free(out);
  }
}

Map<String, dynamic> _dcpCall(int Function(Pointer<OpenRomDcpResult>) call) {
  final out = calloc<OpenRomDcpResult>();
  try {
    final ok = call(out);
    final r = out.ref;
    if (ok == 0) throw StateError(_str(r.error));
    return {
      'success': true,
      'files_patched': r.filesPatched,
      'xdelta_applied': r.xdeltaApplied,
      'ipbin_replaced': r.ipbinReplaced
    };
  } finally {
    calloc.free(out);
  }
}

Map<String, dynamic> _mergeBins(
    OpenRomBindings b, Map<String, Object?> a, SendPort send) {
  final out = calloc<OpenRomBinMergeResult>();
  final cb = _callback(send, allocate: true);
  try {
    final ok = b.mergeBins(a['cuePath'] as String, a['outputDir'] as String,
        out, cb.pointer, nullptr);
    if (ok == 0) throw StateError(b.lastError());
    return {
      'merged_bin': _str(out.ref.mergedBinPath),
      'merged_cue': _str(out.ref.mergedCuePath)
    };
  } finally {
    cb.close();
    calloc.free(out);
  }
}

String _removeHeader(OpenRomBindings b, Map<String, Object?> a) {
  final raw = malloc<Uint8>(1024);
  final out = raw.cast<Utf8>();
  try {
    final ok = b.removeHeader(a['path'] as String, a['outputDir'] as String,
        (a['backup'] as bool) ? 1 : 0, out, 1023);
    if (ok == 0) throw StateError(b.lastError());
    return _chars(out, 1023);
  } finally {
    calloc.free(out);
  }
}

Map<String, dynamic> _readIpbin(OpenRomBindings b, String path) {
  final out = calloc<OpenRomIpbinInfo>();
  try {
    final ok = b.readIpbin(path, out);
    if (ok == 0) throw StateError(b.lastError());
    final r = out.ref;
    final regions =
        _str(r.regions).split(',').where((s) => s.isNotEmpty).toList();
    return {
      'product_name': _str(r.productName),
      'product_name_2': _str(r.productName2),
      'product_number': _str(r.productNumber),
      'product_version': _str(r.productVersion),
      'release_date': _str(r.releaseDate),
      'regions': regions,
      'peripherals': _str(r.peripherals),
      'region_code': _str(r.regionCode),
      'hardware_id': _str(r.hardwareId),
      'maker_id': _str(r.makerId),
      'boot_filename': _str(r.bootFilename),
      'software_type': _str(r.softwareType),
    };
  } finally {
    calloc.free(out);
  }
}

Map<String, dynamic> _writeIpbin(OpenRomBindings b, Map<String, Object?> a) {
  final info = calloc<OpenRomIpbinInfo>();
  try {
    final path = a['path'] as String;
    if (b.readIpbin(path, info) == 0) throw StateError(b.lastError());
    info.ref.hasRaw = 0;
    final title = a['title'] as String;
    if (title.isNotEmpty) {
      final split = title.length > 16 ? 16 : title.length;
      _setStr(info.ref.productName, title.substring(0, split), 17);
      _setStr(info.ref.productName2,
          title.length > 16 ? title.substring(16) : '', 17);
    }
    final region = a['region'] as String;
    if (region.isNotEmpty) {
      _setStr(info.ref.regionCode, region, 9);
      _setStr(info.ref.regions, region, 64);
    }
    if (a['vga'] as bool) b.setVga(info);
    if (b.writeIpbin(info, path) == 0) throw StateError(b.lastError());
    return {'success': true};
  } finally {
    calloc.free(info);
  }
}

String _generateCue(OpenRomBindings b, String bin, String outDir) {
  final raw = malloc<Uint8>(1024);
  final out = raw.cast<Utf8>();
  try {
    final ok = b.generateCue(bin, outDir, out, 1023);
    if (ok == 0) throw StateError(b.lastError());
    return _chars(out, 1023);
  } finally {
    malloc.free(raw);
  }
}

class _NativeCallback {
  final NativeCallable<Void Function(Double, Pointer<Void>)> callable;
  _NativeCallback(this.callable);
  Pointer<NativeFunction<Void Function(Double, Pointer<Void>)>> get pointer =>
      callable.nativeFunction;
  void close() => callable.close();
}

_NativeCallback _callback(SendPort send, {bool allocate = false}) {
  // `allocate` exists so the public dispatch code reads naturally; both paths
  // use an isolate-local callback because the native call is synchronous.
  if (!allocate) {
    final c = NativeCallable<Void Function(Double, Pointer<Void>)>.isolateLocal(
        (double _, Pointer<Void> __) {});
    return _NativeCallback(c);
  }
  final c = NativeCallable<Void Function(Double, Pointer<Void>)>.isolateLocal(
    (double percent, Pointer<Void> _) {
      send.send(<String, Object?>{'type': 'progress', 'value': percent});
    },
  );
  return _NativeCallback(c);
}
