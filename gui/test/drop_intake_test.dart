// OpenROM — Universal ROM Compression Suite
// M5 Dev | GPL v3

import 'dart:io';

import 'package:flutter_test/flutter_test.dart';
import 'package:gui/models/rom_file.dart';
import 'package:gui/services/core_bridge.dart';
import 'package:gui/services/file_detector.dart';
import 'package:gui/utils/flatpak.dart';

/// Regression coverage for #224: single-file and folder drops must survive the
/// core omitting `filename`, and Dreamcast images must reach the queue.
void main() {
  late Directory tmp;

  setUp(() {
    tmp = Directory.systemTemp.createTempSync('openrom_drop_');
  });

  tearDown(() {
    if (tmp.existsSync()) tmp.deleteSync(recursive: true);
  });

  void writeDreamcastImage() {
    File('${tmp.path}/Game.gdi').writeAsStringSync(
      '1\n0 0 4 2352 track01.bin 0\n',
    );
    File('${tmp.path}/track01.bin').writeAsBytesSync(List.filled(2352, 0));
  }

  test('RomFile.fromJson derives filename from POSIX and Windows paths', () {
    final posix = RomFile.fromJson({
      'filepath': '/mnt/dreamcast/Game.gdi',
      'format': 'GDI',
      'platform': 'Dreamcast',
      'size_bytes': 123,
      'size_str': '123 B',
      'valid_targets': <String>['CHD'],
      'badge_color': '#9c27b0',
    });
    expect(posix.filename, 'Game.gdi');
    expect(posix.fileSizeBytes, 123);

    final windows = RomFile.fromJson({
      'filepath': r'C:\roms\dreamcast\Game.gdi',
      'format': 'GDI',
      'platform': 'Dreamcast',
    });
    expect(windows.filename, 'Game.gdi');
  });

  test('CoreBridge.detectFile accepts a Dreamcast .gdi', () async {
    writeDreamcastImage();
    final rom = await CoreBridge.detectFile('${tmp.path}/Game.gdi');

    expect(rom, isNotNull);
    expect(rom!.filename, 'Game.gdi');
    expect(rom.format, 'GDI');
    expect(rom.platform, 'Dreamcast');
    expect(rom.validTargets, contains('CHD'));
  });

  test('folder drop intake includes the Dreamcast .gdi', () async {
    writeDreamcastImage();
    final roms = await FileDetector.detectPaths([tmp.path]);

    expect(roms, isNotEmpty);
    expect(roms.map((rom) => rom.filename), contains('Game.gdi'));
    expect(roms.every((rom) => rom.filename.isNotEmpty), isTrue);
  });

  test('sandboxBlockedPaths only flags unreadable paths inside Flatpak', () {
    writeDreamcastImage();
    final readable = '${tmp.path}/Game.gdi';
    final missing = '${tmp.path}/does-not-exist.gdi';

    expect(isPathReadable(readable), isTrue);
    expect(isPathReadable(missing), isFalse);

    expect(sandboxBlockedPaths([readable, missing], flatpak: true), [missing]);
    expect(sandboxBlockedPaths([readable, missing], flatpak: false), isEmpty);
  });
}
