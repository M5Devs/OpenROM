// SPDX-License-Identifier: GPL-3.0-or-later
// OpenROM — Universal ROM Compression Suite
// M5 Dev | GPL v3

import 'dart:io';
import 'dart:typed_data';

import 'package:flutter_test/flutter_test.dart';
import 'package:gui/ffi/openrom_ffi_service.dart';
import 'package:gui/services/patch_builder_service.dart';
import 'package:gui/services/patcher_service.dart';

Uint8List _original(int size) =>
    Uint8List.fromList(List.generate(size, (i) => (i * 7 + 3) & 0xFF));

Uint8List _modify(Uint8List original, int offset, int length) {
  final modified = Uint8List.fromList(original);
  for (var i = 0; i < length; i++) {
    modified[offset + i] ^= 0x5A;
  }
  return modified;
}

bool _xdeltaAvailable() {
  try {
    final path = OpenRomFfiService.instance.toolPathSync('xdelta3');
    if (path.isEmpty) return false;
    if (File(path).existsSync()) return true;
    return Process.runSync(path, ['-V']).exitCode == 0;
  } catch (_) {
    return false;
  }
}

Future<void> _roundTrip(
  Directory dir,
  String name,
  String format,
  String extension,
  Uint8List original,
  Uint8List modified,
) async {
  final originalFile = File('${dir.path}/${name}_orig.bin');
  final modifiedFile = File('${dir.path}/${name}_mod.bin');
  final patchFile = File('${dir.path}/$name.$extension');
  final outputFile = File('${dir.path}/${name}_out.bin');
  await originalFile.writeAsBytes(original);
  await modifiedFile.writeAsBytes(modified);

  final built = await PatchBuilderService().buildPatch(
    originalPath: originalFile.path,
    modifiedPath: modifiedFile.path,
    outputPath: patchFile.path,
    format: format,
  );
  expect(await patchFile.exists(), isTrue, reason: 'patch not created');
  expect(built.format, isNotEmpty);
  expect(built.outputSizeBytes, greaterThan(0));
  expect(File('${patchFile.path}.json').existsSync(), isTrue);

  final report = await PatcherService().applyPatch(
    romPath: originalFile.path,
    patchPath: patchFile.path,
    outputPath: outputFile.path,
  );
  expect(report.format, isNotEmpty);
  expect(await outputFile.readAsBytes(), equals(modified));
}

void main() {
  late Directory tempDir;

  setUp(() async {
    tempDir = await Directory.systemTemp.createTemp('openrom_patch_builder_');
  });

  tearDown(() async {
    if (await tempDir.exists()) {
      await tempDir.delete(recursive: true);
    }
  });

  test('IPS round-trip', () async {
    final original = _original(1000);
    await _roundTrip(
        tempDir, 'ips', 'IPS', 'ips', original, _modify(original, 100, 10));
  });

  test('IPS32 round-trip', () async {
    final original = _original(1500);
    await _roundTrip(tempDir, 'ips32', 'IPS32', 'ips32', original,
        _modify(original, 300, 15));
  });

  test('BPS round-trip', () async {
    final original = _original(2000);
    await _roundTrip(
        tempDir, 'bps', 'BPS', 'bps', original, _modify(original, 500, 20));
  });

  test('UPS round-trip', () async {
    final original = _original(3000);
    await _roundTrip(
        tempDir, 'ups', 'UPS', 'ups', original, _modify(original, 1200, 25));
  });

  test('PPF3 round-trip', () async {
    final original = _original(2000);
    await _roundTrip(
        tempDir, 'ppf', 'PPF3', 'ppf', original, _modify(original, 200, 15));
  });

  test('EBP round-trip', () async {
    final original = _original(800);
    await _roundTrip(
        tempDir, 'ebp', 'EBP', 'ebp', original, _modify(original, 200, 8));
  });

  test('APS GBA round-trip', () async {
    final original = _original(70000);
    await _roundTrip(tempDir, 'aps_gba', 'APS (GBA)', 'aps', original,
        _modify(original, 1000, 30));
  });

  test('APS N64 round-trip', () async {
    final original = _original(1024);
    original[0] = 0x80;
    original[0x3C] = 0x4E;
    original[0x3D] = 0x36;
    original[0x3E] = 0x45;
    for (var i = 0; i < 8; i++) {
      original[0x10 + i] = i + 1;
    }
    await _roundTrip(tempDir, 'aps_n64', 'APS (N64)', 'aps', original,
        _modify(original, 500, 20));
  });

  test('xdelta round-trip', () async {
    if (!_xdeltaAvailable()) {
      return;
    }
    final original = _original(2000);
    await _roundTrip(tempDir, 'xdelta', 'xdelta', 'xdelta', original,
        _modify(original, 500, 20));
  });

  test('DCP build and apply', () async {
    final originalDir = Directory('${tempDir.path}/dcp_orig');
    final modifiedDir = Directory('${tempDir.path}/dcp_mod');
    final outputDir = Directory('${tempDir.path}/dcp_out');
    await originalDir.create(recursive: true);
    await modifiedDir.create(recursive: true);
    await outputDir.create(recursive: true);
    await File('${originalDir.path}/IP.BIN').writeAsString('ORIG_IPBIN');
    await File('${originalDir.path}/1ST_READ.BIN').writeAsString('ORIG_GAME');
    await File('${modifiedDir.path}/IP.BIN').writeAsString('MOD_IPBIN');
    await File('${modifiedDir.path}/1ST_READ.BIN').writeAsString('MOD_GAME');

    final patchFile = File('${tempDir.path}/patch.dcp');
    final built = await PatchBuilderService().buildPatch(
      originalPath: originalDir.path,
      modifiedPath: modifiedDir.path,
      outputPath: patchFile.path,
      format: 'DCP',
    );
    expect(built.format, 'DCP');
    expect(await patchFile.exists(), isTrue);

    final applied = await PatcherService().applyDcpPatch(
      dcpPath: patchFile.path,
      discDir: originalDir.path,
      outputDir: outputDir.path,
    );
    expect(applied.success, isTrue);
    expect(await File('${outputDir.path}/IP.BIN').readAsString(), 'MOD_IPBIN');
    expect(await File('${outputDir.path}/1ST_READ.BIN').readAsString(),
        'MOD_GAME');
  });
}
