// OpenROM — Universal ROM Compression Suite
// M5 Dev | GPL v3

import 'dart:ffi';

import 'package:ffi/ffi.dart';

final class OpenRomHashResult extends Struct {
  @Array(9)
  external Array<Uint8> crc32;
  @Array(33)
  external Array<Uint8> md5;
  @Array(41)
  external Array<Uint8> sha1;
  @Array(65)
  external Array<Uint8> sha256;
  @Int64()
  external int size;
  @Array(32)
  external Array<Uint8> sizeHuman;
}

final class OpenRomBinMergeResult extends Struct {
  @Array(1024)
  external Array<Uint8> mergedBinPath;
  @Array(1024)
  external Array<Uint8> mergedCuePath;
}

final class OpenRomConversionOptions extends Struct {
  external Pointer<Utf8> targetFormat;
  external Pointer<Utf8> compression;
  @Int32()
  external int verify;
  @Int32()
  external int verifyAfter;
  @Int32()
  external int deleteSource;
  @Int32()
  external int simd;
  external Pointer<Utf8> forcePlatform;
  external Pointer<Utf8> media;
  external Pointer<Utf8> audioCodec;
}

final class OpenRomConversionResult extends Struct {
  @Int32()
  external int success;
  @Int64()
  external int originalSize;
  @Int64()
  external int outputSize;
  @Array(512)
  external Array<Uint8> error;
}

final class OpenRomPatchResult extends Struct {
  @Int32()
  external int success;
  @Array(32)
  external Array<Uint8> format;
  @Array(512)
  external Array<Uint8> error;
}

final class OpenRomPatchBuildResult extends Struct {
  @Int32()
  external int success;
  @Array(32)
  external Array<Uint8> format;
  @Array(1024)
  external Array<Uint8> outputPath;
  @Array(1024)
  external Array<Uint8> manifestPath;
  @Int64()
  external int outputSize;
  @Array(512)
  external Array<Uint8> error;
}

final class OpenRomChecksumResult extends Struct {
  @Int32()
  external int fixed;
  @Int32()
  external int changed;
  @Array(16)
  external Array<Uint8> system;
  @Array(512)
  external Array<Uint8> error;
}

final class OpenRomPatchChainOptions extends Struct {
  @Int32()
  external int ignoreChecksum;
  @Int32()
  external int overwrite;
  @Int32()
  external int fixChecksum;
  external Pointer<Utf8> headerMode;
  external Pointer<Utf8> checksumSystem;
}

final class OpenRomPatchChainResult extends Struct {
  @Int32()
  external int success;
  @Array(32)
  external Array<Uint8> format;
  @Array(1024)
  external Array<Uint8> outputPath;
  @Array(512)
  external Array<Uint8> error;
}

final class OpenRomPluginActionResult extends Struct {
  @Int32()
  external int success;
  @Int32()
  external int exitCode;
  @Array(1024)
  external Array<Uint8> outputPath;
  @Array(512)
  external Array<Uint8> error;
}

final class OpenRomCompressionResult extends Struct {
  @Int32()
  external int success;
  @Array(512)
  external Array<Uint8> error;
}

final class OpenRomHeaderInfo extends Struct {
  @Array(16)
  external Array<Uint8> system;
  @Int32()
  external int headerSize;
  @Int32()
  external int hasHeader;
  @Array(16)
  external Array<Uint8> confidence;
}

final class OpenRomPresetPlan extends Struct {
  @Int32()
  external int known;
  @Array(16)
  external Array<Uint8> targetFormat;
  @Array(32)
  external Array<Uint8> compression;
  @Array(8)
  external Array<Uint8> media;
  @Array(32)
  external Array<Uint8> frontend;
  @Int32()
  external int autoM3u;
  @Int32()
  external int copyOriginal;
  @Array(512)
  external Array<Uint8> explanation;
}

final class OpenRomSyncOptions extends Struct {
  external Pointer<Utf8> sourceFolder;
  external Pointer<Utf8> targetFolder;
  external Pointer<Utf8> frontend;
  external Pointer<Utf8> preset;
  @Int32()
  external int preferRetroachievements;
  @Int32()
  external int verifyAfter;
  @Int32()
  external int deleteSource;
  @Int32()
  external int dryRun;
  external Pointer<Pointer<Utf8>> preferredPaths;
  @Int32()
  external int preferredPathCount;
}

typedef _VoidC = Void Function();
typedef _VoidD = void Function();
typedef _StrC = Pointer<Utf8> Function();
typedef _StrD = Pointer<Utf8> Function();
typedef _FreeC = Void Function(Pointer<Utf8>);
typedef _FreeD = void Function(Pointer<Utf8>);
typedef _StrArgC = Pointer<Utf8> Function(Pointer<Utf8>);
typedef _StrArgD = Pointer<Utf8> Function(Pointer<Utf8>);

/// Returned by [OpenRomBindings.semverCompare] when a version is unparseable.
const int openRomSemverInvalid = -2147483648;

typedef _TwoStrC = Pointer<Utf8> Function(Pointer<Utf8>, Pointer<Utf8>);
typedef _TwoStrD = Pointer<Utf8> Function(Pointer<Utf8>, Pointer<Utf8>);
typedef _TwoStrIntC = Int32 Function(Pointer<Utf8>, Pointer<Utf8>);
typedef _TwoStrIntD = int Function(Pointer<Utf8>, Pointer<Utf8>);
typedef _StrIntC = Pointer<Utf8> Function(Pointer<Utf8>, Int32);
typedef _StrIntD = Pointer<Utf8> Function(Pointer<Utf8>, int);
typedef _ThreeStrC = Pointer<Utf8> Function(
    Pointer<Utf8>, Pointer<Utf8>, Pointer<Utf8>);
typedef _ThreeStrD = Pointer<Utf8> Function(
    Pointer<Utf8>, Pointer<Utf8>, Pointer<Utf8>);
typedef _FiveStrC = Pointer<Utf8> Function(
    Pointer<Utf8>, Pointer<Utf8>, Pointer<Utf8>, Pointer<Utf8>, Pointer<Utf8>);
typedef _FiveStrD = Pointer<Utf8> Function(
    Pointer<Utf8>, Pointer<Utf8>, Pointer<Utf8>, Pointer<Utf8>, Pointer<Utf8>);
typedef _SixStrC = Pointer<Utf8> Function(Pointer<Utf8>, Pointer<Utf8>,
    Pointer<Utf8>, Pointer<Utf8>, Pointer<Utf8>, Pointer<Utf8>);
typedef _SixStrD = Pointer<Utf8> Function(Pointer<Utf8>, Pointer<Utf8>,
    Pointer<Utf8>, Pointer<Utf8>, Pointer<Utf8>, Pointer<Utf8>);
typedef _SevenStrC = Pointer<Utf8> Function(Pointer<Utf8>, Pointer<Utf8>,
    Pointer<Utf8>, Pointer<Utf8>, Pointer<Utf8>, Pointer<Utf8>, Pointer<Utf8>);
typedef _SevenStrD = Pointer<Utf8> Function(Pointer<Utf8>, Pointer<Utf8>,
    Pointer<Utf8>, Pointer<Utf8>, Pointer<Utf8>, Pointer<Utf8>, Pointer<Utf8>);
typedef _ProgressC
    = Pointer<NativeFunction<Void Function(Double, Pointer<Void>)>>;
typedef _LogC
    = Pointer<NativeFunction<Void Function(Pointer<Utf8>, Pointer<Void>)>>;
typedef _PluginRunActionC = Int32 Function(
    Pointer<Utf8>,
    Pointer<Utf8>,
    Pointer<Utf8>,
    Pointer<Utf8>,
    Pointer<Utf8>,
    Pointer<OpenRomPluginActionResult>,
    _ProgressC,
    _LogC,
    Pointer<Void>);
typedef _PluginRunActionD = int Function(
    Pointer<Utf8>,
    Pointer<Utf8>,
    Pointer<Utf8>,
    Pointer<Utf8>,
    Pointer<Utf8>,
    Pointer<OpenRomPluginActionResult>,
    _ProgressC,
    _LogC,
    Pointer<Void>);
typedef _HashExC = Int32 Function(
    Pointer<Utf8>, Pointer<OpenRomHashResult>, _ProgressC, Pointer<Void>);
typedef _HashExD = int Function(
    Pointer<Utf8>, Pointer<OpenRomHashResult>, _ProgressC, Pointer<Void>);
typedef _ConvertC = Int32 Function(
    Pointer<Utf8>,
    Pointer<Utf8>,
    Pointer<OpenRomConversionOptions>,
    Pointer<OpenRomConversionResult>,
    _ProgressC,
    Pointer<Void>);
typedef _ConvertD = int Function(
    Pointer<Utf8>,
    Pointer<Utf8>,
    Pointer<OpenRomConversionOptions>,
    Pointer<OpenRomConversionResult>,
    _ProgressC,
    Pointer<Void>);
typedef _PresetsC = Pointer<Utf8> Function();
typedef _PresetsD = Pointer<Utf8> Function();
typedef _PresetPlanC = Pointer<Utf8> Function(
    Pointer<Utf8>, Pointer<Utf8>, Pointer<Utf8>, Int32);
typedef _PresetPlanD = Pointer<Utf8> Function(
    Pointer<Utf8>, Pointer<Utf8>, Pointer<Utf8>, int);
typedef _SyncC = Pointer<Utf8> Function(Pointer<OpenRomSyncOptions>);
typedef _SyncD = Pointer<Utf8> Function(Pointer<OpenRomSyncOptions>);

typedef _CompressC = Int32 Function(
    Pointer<Utf8>,
    Pointer<Utf8>,
    Pointer<Utf8>,
    Pointer<Utf8>,
    Int32,
    Pointer<OpenRomCompressionResult>,
    _ProgressC,
    Pointer<Void>);
typedef _CompressD = int Function(
    Pointer<Utf8>,
    Pointer<Utf8>,
    Pointer<Utf8>,
    Pointer<Utf8>,
    int,
    Pointer<OpenRomCompressionResult>,
    _ProgressC,
    Pointer<Void>);
typedef _ExtractC = Int32 Function(Pointer<Utf8>, Pointer<Utf8>, Int32,
    Pointer<OpenRomCompressionResult>, _ProgressC, Pointer<Void>);
typedef _ExtractD = int Function(Pointer<Utf8>, Pointer<Utf8>, int,
    Pointer<OpenRomCompressionResult>, _ProgressC, Pointer<Void>);
typedef _PatchC = Int32 Function(Pointer<Utf8>, Pointer<Utf8>, Pointer<Utf8>,
    Int32, Pointer<OpenRomPatchResult>);
typedef _PatchD = int Function(Pointer<Utf8>, Pointer<Utf8>, Pointer<Utf8>, int,
    Pointer<OpenRomPatchResult>);
typedef _BuildPatchC = Int32 Function(
    Pointer<Utf8>,
    Pointer<Utf8>,
    Pointer<Utf8>,
    Pointer<Utf8>,
    Pointer<Utf8>,
    Int32,
    Pointer<OpenRomPatchBuildResult>,
    _ProgressC,
    Pointer<Void>);
typedef _BuildPatchD = int Function(
    Pointer<Utf8>,
    Pointer<Utf8>,
    Pointer<Utf8>,
    Pointer<Utf8>,
    Pointer<Utf8>,
    int,
    Pointer<OpenRomPatchBuildResult>,
    _ProgressC,
    Pointer<Void>);
typedef _BuildPatchBatchC = Pointer<Utf8> Function(
    Pointer<Utf8>,
    Pointer<Pointer<Utf8>>,
    Int32,
    Pointer<Utf8>,
    Pointer<Utf8>,
    Pointer<Utf8>,
    Int32,
    _ProgressC,
    Pointer<Void>);
typedef _BuildPatchBatchD = Pointer<Utf8> Function(
    Pointer<Utf8>,
    Pointer<Pointer<Utf8>>,
    int,
    Pointer<Utf8>,
    Pointer<Utf8>,
    Pointer<Utf8>,
    int,
    _ProgressC,
    Pointer<Void>);
typedef _I32StrC = Int32 Function(Pointer<Utf8>, Pointer<OpenRomHeaderInfo>);
typedef _I32StrD = int Function(Pointer<Utf8>, Pointer<OpenRomHeaderInfo>);
typedef _CueC = Int32 Function(
    Pointer<Utf8>, Pointer<Utf8>, Pointer<Utf8>, Size);
typedef _CueD = int Function(Pointer<Utf8>, Pointer<Utf8>, Pointer<Utf8>, int);
typedef _MergeC = Int32 Function(Pointer<Utf8>, Pointer<Utf8>,
    Pointer<OpenRomBinMergeResult>, _ProgressC, Pointer<Void>);
typedef _MergeD = int Function(Pointer<Utf8>, Pointer<Utf8>,
    Pointer<OpenRomBinMergeResult>, _ProgressC, Pointer<Void>);
typedef _RemoveHeaderC = Int32 Function(
    Pointer<Utf8>, Pointer<Utf8>, Int32, Pointer<Utf8>, Size);
typedef _RemoveHeaderD = int Function(
    Pointer<Utf8>, Pointer<Utf8>, int, Pointer<Utf8>, int);
typedef _AddHeaderC = Int32 Function(
    Pointer<Utf8>, Pointer<Utf8>, Pointer<Utf8>, Int32, Pointer<Utf8>, Size);
typedef _AddHeaderD = int Function(
    Pointer<Utf8>, Pointer<Utf8>, Pointer<Utf8>, int, Pointer<Utf8>, int);
typedef _FixChecksumC = Int32 Function(Pointer<Utf8>, Pointer<Utf8>,
    Pointer<Utf8>, Int32, Pointer<OpenRomChecksumResult>);
typedef _FixChecksumD = int Function(Pointer<Utf8>, Pointer<Utf8>,
    Pointer<Utf8>, int, Pointer<OpenRomChecksumResult>);
typedef _PatchChainC = Int32 Function(
    Pointer<Utf8>,
    Pointer<Pointer<Utf8>>,
    Int32,
    Pointer<Utf8>,
    Pointer<OpenRomPatchChainOptions>,
    Pointer<OpenRomPatchChainResult>);
typedef _PatchChainD = int Function(
    Pointer<Utf8>,
    Pointer<Pointer<Utf8>>,
    int,
    Pointer<Utf8>,
    Pointer<OpenRomPatchChainOptions>,
    Pointer<OpenRomPatchChainResult>);
typedef _MameC = Pointer<Utf8> Function(
    Pointer<Utf8>, Pointer<Utf8>, Int32, Int32, Int32, Int32);
typedef _MameD = Pointer<Utf8> Function(
    Pointer<Utf8>, Pointer<Utf8>, int, int, int, int);
typedef _ScanC = Pointer<Utf8> Function(
    Pointer<Utf8>, Pointer<Pointer<Utf8>>, Int32);
typedef _ScanD = Pointer<Utf8> Function(
    Pointer<Utf8>, Pointer<Pointer<Utf8>>, int);
typedef _G1RC = Pointer<Utf8> Function(
    Pointer<Utf8>, Pointer<Utf8>, Int32, Int32);
typedef _G1RD = Pointer<Utf8> Function(Pointer<Utf8>, Pointer<Utf8>, int, int);
typedef _WatchC = Int32 Function(Pointer<Utf8>, Pointer<Utf8>, Pointer<Utf8>,
    Pointer<Utf8>, Int32, Int32, Int32, Int32);
typedef _WatchD = int Function(Pointer<Utf8>, Pointer<Utf8>, Pointer<Utf8>,
    Pointer<Utf8>, int, int, int, int);

class OpenRomBindings {
  final DynamicLibrary _lib;
  late final _VoidD _clear =
      _lib.lookupFunction<_VoidC, _VoidD>('openrom_clear_error');
  late final _StrD _version =
      _lib.lookupFunction<_StrC, _StrD>('openrom_version');
  late final _StrD _lastError =
      _lib.lookupFunction<_StrC, _StrD>('openrom_last_error');
  late final _FreeD _free =
      _lib.lookupFunction<_FreeC, _FreeD>('openrom_free_string');
  late final _StrArgD _detect =
      _lib.lookupFunction<_StrArgC, _StrArgD>('openrom_detect_file_json');
  late final _StrArgD _detectFolder =
      _lib.lookupFunction<_StrArgC, _StrArgD>('openrom_detect_folder_json');
  late final _StrArgD _hash =
      _lib.lookupFunction<_StrArgC, _StrArgD>('openrom_hash_file_json');
  late final _StrArgD _tool =
      _lib.lookupFunction<_StrArgC, _StrArgD>('openrom_tool_path');
  late final _StrArgD _datHeader =
      _lib.lookupFunction<_StrArgC, _StrArgD>('openrom_dat_header_json');
  late final _HashExD _hashEx =
      _lib.lookupFunction<_HashExC, _HashExD>('openrom_hash_file_ex');
  late final _I32StrD _header =
      _lib.lookupFunction<_I32StrC, _I32StrD>('openrom_detect_header');
  late final _ConvertD _convert =
      _lib.lookupFunction<_ConvertC, _ConvertD>('openrom_convert');
  late final _PresetsD _presets =
      _lib.lookupFunction<_PresetsC, _PresetsD>('openrom_presets_json');
  late final _PresetPlanD _presetPlan = _lib
      .lookupFunction<_PresetPlanC, _PresetPlanD>('openrom_preset_plan_json');
  late final _SyncD _sync =
      _lib.lookupFunction<_SyncC, _SyncD>('openrom_sync_handheld_json');
  late final _CompressD _compress =
      _lib.lookupFunction<_CompressC, _CompressD>('openrom_compress');
  late final _ExtractD _extract =
      _lib.lookupFunction<_ExtractC, _ExtractD>('openrom_extract_archive');
  late final _PatchD _patch =
      _lib.lookupFunction<_PatchC, _PatchD>('openrom_patch');
  late final _BuildPatchD _buildPatch =
      _lib.lookupFunction<_BuildPatchC, _BuildPatchD>('openrom_build_patch');
  late final _BuildPatchBatchD _buildPatchBatch =
      _lib.lookupFunction<_BuildPatchBatchC, _BuildPatchBatchD>(
          'openrom_build_patch_batch');
  late final _MameD _mame =
      _lib.lookupFunction<_MameC, _MameD>('openrom_mame_audit_json');
  late final _ScanD _scan =
      _lib.lookupFunction<_ScanC, _ScanD>('openrom_rom_scan_json');
  late final _StrIntD _rename =
      _lib.lookupFunction<_StrIntC, _StrIntD>('openrom_rename_roms_json');
  late final _G1RD _g1r =
      _lib.lookupFunction<_G1RC, _G1RD>('openrom_1g1r_json');
  late final _WatchD _watch =
      _lib.lookupFunction<_WatchC, _WatchD>('openrom_watch_folder_run');
  late final _CueD _cue =
      _lib.lookupFunction<_CueC, _CueD>('openrom_generate_cue');
  late final _MergeD _merge =
      _lib.lookupFunction<_MergeC, _MergeD>('openrom_merge_bins_ex');
  late final _RemoveHeaderD _removeHeader = _lib
      .lookupFunction<_RemoveHeaderC, _RemoveHeaderD>('openrom_remove_header');
  late final _AddHeaderD _addHeader =
      _lib.lookupFunction<_AddHeaderC, _AddHeaderD>('openrom_add_header');
  late final _FixChecksumD _fixChecksum =
      _lib.lookupFunction<_FixChecksumC, _FixChecksumD>('openrom_fix_checksum');
  late final _PatchChainD _patchChain =
      _lib.lookupFunction<_PatchChainC, _PatchChainD>('openrom_patch_chain');
  late final _FiveStrD _pluginInit =
      _lib.lookupFunction<_FiveStrC, _FiveStrD>('openrom_plugin_init_json');
  late final _TwoStrD _pluginValidate =
      _lib.lookupFunction<_TwoStrC, _TwoStrD>('openrom_plugin_validate_json');
  late final _ThreeStrD _pluginPack =
      _lib.lookupFunction<_ThreeStrC, _ThreeStrD>('openrom_plugin_pack_json');
  late final _TwoStrD _pluginList =
      _lib.lookupFunction<_TwoStrC, _TwoStrD>('openrom_plugin_list_json');
  late final _SixStrD _pluginInstall =
      _lib.lookupFunction<_SixStrC, _SixStrD>('openrom_plugin_install_json');
  late final _TwoStrD _pluginUninstall =
      _lib.lookupFunction<_TwoStrC, _TwoStrD>('openrom_plugin_uninstall_json');
  late final _SevenStrD _pluginRun =
      _lib.lookupFunction<_SevenStrC, _SevenStrD>('openrom_plugin_run_json');
  late final _TwoStrD _pluginInspect =
      _lib.lookupFunction<_TwoStrC, _TwoStrD>('openrom_plugin_inspect_json');
  late final _TwoStrIntD _semverCompare =
      _lib.lookupFunction<_TwoStrIntC, _TwoStrIntD>('openrom_semver_compare');
  late final _TwoStrIntD _pluginIsCompatible = _lib
      .lookupFunction<_TwoStrIntC, _TwoStrIntD>('openrom_plugin_is_compatible');
  late final _PluginRunActionD _pluginRunAction =
      _lib.lookupFunction<_PluginRunActionC, _PluginRunActionD>(
          'openrom_run_plugin_action');

  OpenRomBindings._(this._lib);
  factory OpenRomBindings.open(String path) =>
      OpenRomBindings._(DynamicLibrary.open(path));

  String get version => _version().toDartString();
  String lastError() => _lastError().toDartString();
  String _take(Pointer<Utf8> p) {
    try {
      return p.toDartString();
    } finally {
      _free(p);
    }
  }

  String detectFileJson(String path) {
    _clear();
    final p = path.toNativeUtf8();
    try {
      return _take(_detect(p));
    } finally {
      malloc.free(p);
    }
  }

  String detectFolderJson(String path) {
    _clear();
    final p = path.toNativeUtf8();
    try {
      return _take(_detectFolder(p));
    } finally {
      malloc.free(p);
    }
  }

  String presetsJson() {
    _clear();
    return _take(_presets());
  }

  String presetPlanJson(
      String preset, String platform, String inputFormat, int discCount) {
    _clear();
    final a = preset.toNativeUtf8();
    final b = platform.toNativeUtf8();
    final c = inputFormat.toNativeUtf8();
    try {
      return _take(_presetPlan(a, b, c, discCount));
    } finally {
      malloc.free(a);
      malloc.free(b);
      malloc.free(c);
    }
  }

  String syncHandheldJson({
    required String sourceFolder,
    required String targetFolder,
    required String frontend,
    required String preset,
    required bool preferRetroachievements,
    required bool verifyAfter,
    required bool deleteSource,
    required bool dryRun,
    required List<String> preferredPaths,
  }) {
    _clear();
    final opts = calloc<OpenRomSyncOptions>();
    final strings = <Pointer<Utf8>>[];
    Pointer<Utf8> s(String value) {
      final p = value.toNativeUtf8();
      strings.add(p);
      return p;
    }

    Pointer<Pointer<Utf8>> preferred = nullptr;
    try {
      if (preferredPaths.isNotEmpty) {
        preferred = calloc<Pointer<Utf8>>(preferredPaths.length);
        for (var i = 0; i < preferredPaths.length; i++) {
          preferred[i] = s(preferredPaths[i]);
        }
      }
      opts.ref
        ..sourceFolder = s(sourceFolder)
        ..targetFolder = s(targetFolder)
        ..frontend = s(frontend)
        ..preset = s(preset)
        ..preferRetroachievements = preferRetroachievements ? 1 : 0
        ..verifyAfter = verifyAfter ? 1 : 0
        ..deleteSource = deleteSource ? 1 : 0
        ..dryRun = dryRun ? 1 : 0
        ..preferredPaths = preferred
        ..preferredPathCount = preferredPaths.length;
      return _take(_sync(opts));
    } finally {
      for (final p in strings) {
        malloc.free(p);
      }
      if (preferred != nullptr) calloc.free(preferred);
      calloc.free(opts);
    }
  }

  String hashFileJson(String path) {
    _clear();
    final p = path.toNativeUtf8();
    try {
      return _take(_hash(p));
    } finally {
      malloc.free(p);
    }
  }

  String toolPath(String tool) {
    _clear();
    final p = tool.toNativeUtf8();
    try {
      return _take(_tool(p));
    } finally {
      malloc.free(p);
    }
  }

  String datHeaderJson(String path) {
    _clear();
    final p = path.toNativeUtf8();
    try {
      return _take(_datHeader(p));
    } finally {
      malloc.free(p);
    }
  }

  int hashFileEx(String path, Pointer<OpenRomHashResult> out, _ProgressC cb,
      Pointer<Void> user) {
    _clear();
    final p = path.toNativeUtf8();
    try {
      return _hashEx(p, out, cb, user);
    } finally {
      malloc.free(p);
    }
  }

  int detectHeader(String path, Pointer<OpenRomHeaderInfo> out) {
    _clear();
    final p = path.toNativeUtf8();
    try {
      return _header(p, out);
    } finally {
      malloc.free(p);
    }
  }

  int convert(
      String input,
      String outDir,
      Pointer<OpenRomConversionOptions> options,
      Pointer<OpenRomConversionResult> out,
      _ProgressC cb,
      Pointer<Void> user) {
    _clear();
    final a = input.toNativeUtf8();
    final b = outDir.toNativeUtf8();
    try {
      return _convert(a, b, options, out, cb, user);
    } finally {
      malloc.free(a);
      malloc.free(b);
    }
  }

  int compress(
      String input,
      String outDir,
      String format,
      String level,
      int deleteSource,
      Pointer<OpenRomCompressionResult> out,
      _ProgressC cb,
      Pointer<Void> user) {
    _clear();
    final a = input.toNativeUtf8();
    final b = outDir.toNativeUtf8();
    final c = format.toNativeUtf8();
    final d = level.toNativeUtf8();
    try {
      return _compress(a, b, c, d, deleteSource, out, cb, user);
    } finally {
      malloc.free(a);
      malloc.free(b);
      malloc.free(c);
      malloc.free(d);
    }
  }

  int extract(
      String archive,
      String outDir,
      int deleteSource,
      Pointer<OpenRomCompressionResult> out,
      _ProgressC cb,
      Pointer<Void> user) {
    _clear();
    final a = archive.toNativeUtf8();
    final b = outDir.toNativeUtf8();
    try {
      return _extract(a, b, deleteSource, out, cb, user);
    } finally {
      malloc.free(a);
      malloc.free(b);
    }
  }

  int patch(String patch, String rom, String out, int ignoreChecksum,
      Pointer<OpenRomPatchResult> result) {
    _clear();
    final a = patch.toNativeUtf8();
    final b = rom.toNativeUtf8();
    final c = out.toNativeUtf8();
    try {
      return _patch(a, b, c, ignoreChecksum, result);
    } finally {
      malloc.free(a);
      malloc.free(b);
      malloc.free(c);
    }
  }

  int buildPatch(
      String original,
      String modified,
      String out,
      String format,
      String description,
      int imageType,
      Pointer<OpenRomPatchBuildResult> result,
      _ProgressC callback,
      Pointer<Void> userData) {
    _clear();
    final a = original.toNativeUtf8();
    final b = modified.toNativeUtf8();
    final c = out.toNativeUtf8();
    final d = format.toNativeUtf8();
    final e = description.toNativeUtf8();
    try {
      return _buildPatch(a, b, c, d, e, imageType, result, callback, userData);
    } finally {
      malloc.free(a);
      malloc.free(b);
      malloc.free(c);
      malloc.free(d);
      malloc.free(e);
    }
  }

  String buildPatchBatch(
      String original,
      List<String> modified,
      String outputDir,
      String format,
      String description,
      int imageType,
      _ProgressC callback,
      Pointer<Void> userData) {
    _clear();
    final a = original.toNativeUtf8();
    final outDir = outputDir.toNativeUtf8();
    final fmt = format.toNativeUtf8();
    final desc = description.toNativeUtf8();
    final pointers = <Pointer<Utf8>>[];
    Pointer<Pointer<Utf8>> array = nullptr;
    try {
      for (final path in modified) {
        pointers.add(path.toNativeUtf8());
      }
      array = calloc<Pointer<Utf8>>(pointers.length);
      for (var i = 0; i < pointers.length; i++) {
        array[i] = pointers[i];
      }
      return _take(_buildPatchBatch(a, array, pointers.length, outDir, fmt,
          desc, imageType, callback, userData));
    } finally {
      for (final pointer in pointers) {
        malloc.free(pointer);
      }
      if (array != nullptr) calloc.free(array);
      malloc.free(a);
      malloc.free(outDir);
      malloc.free(fmt);
      malloc.free(desc);
    }
  }

  String mameAudit(String dat, String folder, bool verify, bool missing,
      bool onlyPresent, bool includeBios) {
    _clear();
    final a = dat.toNativeUtf8();
    final b = folder.toNativeUtf8();
    try {
      return _take(_mame(a, b, verify ? 1 : 0, missing ? 1 : 0,
          onlyPresent ? 1 : 0, includeBios ? 1 : 0));
    } finally {
      malloc.free(a);
      malloc.free(b);
    }
  }

  String romScan(String folder, List<String> dats) {
    _clear();
    final f = folder.toNativeUtf8();
    final arr = malloc<Pointer<Utf8>>(dats.length);
    final ptrs = <Pointer<Utf8>>[];
    try {
      for (var i = 0; i < dats.length; i++) {
        final s = dats[i].toNativeUtf8();
        ptrs.add(s);
        arr[i] = s;
      }
      return _take(_scan(f, arr, dats.length));
    } finally {
      for (final s in ptrs) {
        malloc.free(s);
      }
      malloc.free(arr);
      malloc.free(f);
    }
  }

  String renameRoms(String scanJson, bool dryRun) {
    _clear();
    final p = scanJson.toNativeUtf8();
    try {
      return _take(_rename(p, dryRun ? 1 : 0));
    } finally {
      malloc.free(p);
    }
  }

  String oneG1R(String folder, String? priority, bool dryRun, bool move) {
    _clear();
    final a = folder.toNativeUtf8();
    final b = (priority ?? '').toNativeUtf8();
    try {
      return _take(_g1r(a, b, dryRun ? 1 : 0, move ? 1 : 0));
    } finally {
      malloc.free(a);
      malloc.free(b);
    }
  }

  int generateCue(String bin, String outDir, Pointer<Utf8> out, int len) {
    _clear();
    final a = bin.toNativeUtf8();
    final b = outDir.toNativeUtf8();
    try {
      return _cue(a, b, out, len);
    } finally {
      malloc.free(a);
      malloc.free(b);
    }
  }

  int mergeBins(String cue, String outDir, Pointer<OpenRomBinMergeResult> out,
      _ProgressC cb, Pointer<Void> user) {
    _clear();
    final a = cue.toNativeUtf8();
    final b = outDir.toNativeUtf8();
    try {
      return _merge(a, b, out, cb, user);
    } finally {
      malloc.free(a);
      malloc.free(b);
    }
  }

  int removeHeader(
      String path, String outDir, int backup, Pointer<Utf8> out, int len) {
    _clear();
    final a = path.toNativeUtf8();
    final b = outDir.toNativeUtf8();
    try {
      return _removeHeader(a, b, backup, out, len);
    } finally {
      malloc.free(a);
      malloc.free(b);
    }
  }

  int addHeader(String path, String outDir, String type, int backup,
      Pointer<Utf8> out, int len) {
    _clear();
    final a = path.toNativeUtf8();
    final b = outDir.toNativeUtf8();
    final c = type.toNativeUtf8();
    try {
      return _addHeader(a, b, c, backup, out, len);
    } finally {
      malloc.free(a);
      malloc.free(b);
      malloc.free(c);
    }
  }

  int fixChecksum(String path, String outDir, String system, int backup,
      Pointer<OpenRomChecksumResult> out) {
    _clear();
    final a = path.toNativeUtf8();
    final b = outDir.toNativeUtf8();
    final c = system.toNativeUtf8();
    try {
      return _fixChecksum(a, b, c, backup, out);
    } finally {
      malloc.free(a);
      malloc.free(b);
      malloc.free(c);
    }
  }

  int patchChain(
      String rom,
      List<String> patches,
      String outPath,
      Pointer<OpenRomPatchChainOptions> options,
      Pointer<OpenRomPatchChainResult> result) {
    _clear();
    final r = rom.toNativeUtf8();
    final o = outPath.toNativeUtf8();
    final ptrs = calloc<Pointer<Utf8>>(patches.length);
    final allocated = <Pointer<Utf8>>[];
    try {
      for (var i = 0; i < patches.length; i++) {
        final p = patches[i].toNativeUtf8();
        allocated.add(p);
        ptrs[i] = p;
      }
      return _patchChain(r, ptrs, patches.length, o, options, result);
    } finally {
      for (final p in allocated) {
        malloc.free(p);
      }
      calloc.free(ptrs);
      malloc.free(r);
      malloc.free(o);
    }
  }

  String pluginInit(
      String dir, String name, String id, String category, String ver) {
    _clear();
    final a = dir.toNativeUtf8(),
        b = name.toNativeUtf8(),
        c = id.toNativeUtf8(),
        d = category.toNativeUtf8(),
        e = ver.toNativeUtf8();
    try {
      return _take(_pluginInit(a, b, c, d, e));
    } finally {
      for (final p in [a, b, c, d, e]) {
        malloc.free(p);
      }
    }
  }

  String pluginValidate(String path, String ver) {
    _clear();
    final a = path.toNativeUtf8(), b = ver.toNativeUtf8();
    try {
      return _take(_pluginValidate(a, b));
    } finally {
      malloc.free(a);
      malloc.free(b);
    }
  }

  /// SemVer precedence of [a] vs [b] as computed by the C++ core.
  /// Returns [openRomSemverInvalid] when either string is not parseable.
  int semverCompare(String a, String b) {
    _clear();
    final pa = a.toNativeUtf8(), pb = b.toNativeUtf8();
    try {
      return _semverCompare(pa, pb);
    } finally {
      malloc.free(pa);
      malloc.free(pb);
    }
  }

  /// True when [coreVersion] satisfies [minCoreVersion].
  bool pluginIsCompatible(String coreVersion, String minCoreVersion) {
    _clear();
    final a = coreVersion.toNativeUtf8(), b = minCoreVersion.toNativeUtf8();
    try {
      return _pluginIsCompatible(a, b) == 1;
    } finally {
      malloc.free(a);
      malloc.free(b);
    }
  }

  String pluginPack(String dir, String out, String ver) {
    _clear();
    final a = dir.toNativeUtf8(),
        b = out.toNativeUtf8(),
        c = ver.toNativeUtf8();
    try {
      return _take(_pluginPack(a, b, c));
    } finally {
      for (final p in [a, b, c]) {
        malloc.free(p);
      }
    }
  }

  String pluginList(String dir, String ver) {
    _clear();
    final a = dir.toNativeUtf8(), b = ver.toNativeUtf8();
    try {
      return _take(_pluginList(a, b));
    } finally {
      malloc.free(a);
      malloc.free(b);
    }
  }

  String pluginInstall(String archive, String dir, String sha, String id,
      String ver, String coreVer) {
    _clear();
    final a = archive.toNativeUtf8(),
        b = dir.toNativeUtf8(),
        c = sha.toNativeUtf8(),
        d = id.toNativeUtf8(),
        e = ver.toNativeUtf8(),
        f = coreVer.toNativeUtf8();
    try {
      return _take(_pluginInstall(a, b, c, d, e, f));
    } finally {
      for (final p in [a, b, c, d, e, f]) {
        malloc.free(p);
      }
    }
  }

  int watchFolder(String inputDir, String outputDir, String format,
      String compression, int verify, int deleteSource, int settleSeconds,
      {bool simd = false}) {
    _clear();
    final a = inputDir.toNativeUtf8(),
        b = outputDir.toNativeUtf8(),
        c = format.toNativeUtf8(),
        d = compression.toNativeUtf8();
    try {
      return _watch(
          a, b, c, d, verify, deleteSource, settleSeconds, simd ? 1 : 0);
    } finally {
      for (final p in [a, b, c, d]) {
        malloc.free(p);
      }
    }
  }

  String pluginInspect(String dir, String id) {
    _clear();
    final a = dir.toNativeUtf8(), b = id.toNativeUtf8();
    try {
      return _take(_pluginInspect(a, b));
    } finally {
      malloc.free(a);
      malloc.free(b);
    }
  }

  int pluginRunAction(
      String dir,
      String id,
      String action,
      String fieldsJson,
      String outputDir,
      Pointer<OpenRomPluginActionResult> out,
      Pointer<NativeFunction<Void Function(Double, Pointer<Void>)>> progress,
      Pointer<NativeFunction<Void Function(Pointer<Utf8>, Pointer<Void>)>> log,
      Pointer<Void> user) {
    _clear();
    final a = dir.toNativeUtf8(),
        b = id.toNativeUtf8(),
        c = action.toNativeUtf8(),
        d = fieldsJson.toNativeUtf8(),
        e = outputDir.toNativeUtf8();
    try {
      return _pluginRunAction(a, b, c, d, e, out, progress, log, user);
    } finally {
      for (final p in [a, b, c, d, e]) {
        malloc.free(p);
      }
    }
  }

  String pluginUninstall(String dir, String id) {
    _clear();
    final a = dir.toNativeUtf8(), b = id.toNativeUtf8();
    try {
      return _take(_pluginUninstall(a, b));
    } finally {
      malloc.free(a);
      malloc.free(b);
    }
  }

  String pluginRun(String dir, String id, String from, String to, String input,
      String outDir, String cue) {
    _clear();
    final a = dir.toNativeUtf8(),
        b = id.toNativeUtf8(),
        c = from.toNativeUtf8(),
        d = to.toNativeUtf8(),
        e = input.toNativeUtf8(),
        f = outDir.toNativeUtf8(),
        g = cue.toNativeUtf8();
    try {
      return _take(_pluginRun(a, b, c, d, e, f, g));
    } finally {
      for (final p in [a, b, c, d, e, f, g]) {
        malloc.free(p);
      }
    }
  }
}
