// SPDX-License-Identifier: GPL-3.0-or-later
// OpenROM — Universal ROM Compression Suite
// M5 Dev | GPL v3

import 'dart:io';
import 'dart:typed_data';

import 'package:archive/archive.dart';
import 'package:flutter_test/flutter_test.dart';
import 'package:gui/patcher/patcher_factory.dart';
import 'package:gui/services/patch_builder_service.dart';
import 'package:gui/services/patcher_service.dart';
import 'package:path/path.dart' as p;

Uint8List _original(int size) =>
    Uint8List.fromList(List.generate(size, (i) => (i * 31 + 7) & 0xFF));

Uint8List _modify(Uint8List original, int offset, int length) {
  final modified = Uint8List.fromList(original);
  for (var i = 0; i < length; i++) {
    modified[offset + i] ^= 0x5A;
  }
  return modified;
}

Future<String> _buildBps(
  Directory dir,
  Uint8List original,
  Uint8List modified,
) async {
  final originalFile = File(p.join(dir.path, 'orig.bin'));
  final modifiedFile = File(p.join(dir.path, 'mod.bin'));
  final patchFile = File(p.join(dir.path, 'fix.bps'));
  await originalFile.writeAsBytes(original);
  await modifiedFile.writeAsBytes(modified);
  await PatchBuilderService().buildPatch(
    originalPath: originalFile.path,
    modifiedPath: modifiedFile.path,
    outputPath: patchFile.path,
    format: 'BPS',
  );
  return patchFile.path;
}

Future<File> _writeZip(Directory dir, String name, Uint8List rom) async {
  final archive = Archive()..addFile(ArchiveFile('game.bin', rom.length, rom));
  final file = File(p.join(dir.path, name));
  await file.writeAsBytes(ZipEncoder().encode(archive)!);
  return file;
}

Uint8List _readZipEntry(File zip, String entry) {
  final decoded = ZipDecoder().decodeBytes(zip.readAsBytesSync());
  final file = decoded.files.firstWhere((f) => f.name == entry);
  return Uint8List.fromList(file.content as List<int>);
}

void main() {
  late Directory tempDir;

  setUp(() async {
    tempDir = await Directory.systemTemp.createTemp('openrom_patch_archive_');
  });

  tearDown(() async {
    if (await tempDir.exists()) {
      await tempDir.delete(recursive: true);
    }
  });

  test('PatcherFactory recognises archive and new patch formats', () {
    expect(PatcherFactory.isSupportedPatch('game.rup'), isTrue);
    expect(PatcherFactory.isSupportedPatch('game.bdf'), isTrue);
    expect(PatcherFactory.isSupportedPatch('game.pmsr'), isTrue);
    expect(PatcherFactory.isArchiveRom('game.ZIP'), isTrue);
    expect(PatcherFactory.isArchiveRom('game.7z'), isTrue);
    expect(PatcherFactory.isArchiveRom('game.bin'), isFalse);
    expect(PatcherFactory.formatName('patch.bdf'), 'BSDiff');
    expect(PatcherFactory.formatName('patch.rup'), 'RUP');
    expect(PatcherFactory.formatName('patch.zip'), 'Archive');
  });

  test('PatcherFactory.outputName honours naming modes', () {
    final rom = p.join('roms', 'Game.sfc');
    final patch = p.join('patches', 'fix.ips');
    expect(
      PatcherFactory.outputName(rom, patch, 'suffix'),
      p.join('roms', 'Game_patched.sfc'),
    );
    expect(
      PatcherFactory.outputName(rom, patch, 'patched'),
      p.join('roms', 'Game (patched).sfc'),
    );
    expect(
      PatcherFactory.outputName(rom, patch, 'patch'),
      p.join('roms', 'fix.sfc'),
    );
  });

  test('buildPatchBatch builds one patch per modified ROM', () async {
    final original = _original(4096);
    final first = _modify(original, 100, 40);
    final second = _modify(original, 300, 60);

    final originalFile = File(p.join(tempDir.path, 'orig.bin'));
    final firstFile = File(p.join(tempDir.path, 'hack_a.bin'));
    final secondFile = File(p.join(tempDir.path, 'hack_b.bin'));
    await originalFile.writeAsBytes(original);
    await firstFile.writeAsBytes(first);
    await secondFile.writeAsBytes(second);

    final outDir = Directory(p.join(tempDir.path, 'patches'));
    final report = await PatchBuilderService().buildPatchBatch(
      originalPath: originalFile.path,
      modifiedPaths: [firstFile.path, secondFile.path],
      outputDir: outDir.path,
      format: 'BPS',
    );

    expect(report.built, 2);
    expect(report.failed, 0);
    expect(report.items.length, 2);
    final patchA = File(p.join(outDir.path, 'hack_a.bps'));
    final patchB = File(p.join(outDir.path, 'hack_b.bps'));
    expect(patchA.existsSync(), isTrue);
    expect(patchB.existsSync(), isTrue);

    final output = File(p.join(tempDir.path, 'patched.bin'));
    await PatcherService().applyPatch(
      romPath: originalFile.path,
      patchPath: patchA.path,
      outputPath: output.path,
    );
    expect(await output.readAsBytes(), equals(first));
  });

  test('applyPatch patches a ROM inside a .zip', () async {
    final original = _original(4096);
    final modified = _modify(original, 100, 40);
    final patch = await _buildBps(tempDir, original, modified);
    final romZip = await _writeZip(tempDir, 'rom.zip', original);

    final output = File(p.join(tempDir.path, 'patched.zip'));
    await PatcherService().applyPatch(
      romPath: romZip.path,
      patchPath: patch,
      outputPath: output.path,
    );

    expect(_readZipEntry(output, 'game.bin'), equals(modified));
  });

  test('applyPatchChain patches a ROM inside a .zip', () async {
    final original = _original(4096);
    final modified = _modify(original, 200, 40);
    final patch = await _buildBps(tempDir, original, modified);
    final romZip = await _writeZip(tempDir, 'rom.zip', original);

    final output = File(p.join(tempDir.path, 'chained.zip'));
    await PatcherService().applyPatchChain(
      romPath: romZip.path,
      patchPaths: [patch],
      outputPath: output.path,
    );

    expect(_readZipEntry(output, 'game.bin'), equals(modified));
  });
}
