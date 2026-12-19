// OpenROM — Universal ROM Compression Suite
// M5 Dev | GPL v3

import 'dart:io';
import 'dart:typed_data';

import 'package:flutter_test/flutter_test.dart';
import 'package:gui/services/core_bridge.dart';

void main() {
  test('presets are exposed through the C ABI', () async {
    final presets = await CoreBridge.presets();
    expect(presets.length, greaterThanOrEqualTo(7));
    expect(presets.any((p) => p['id'] == 'pcsx2'), isTrue);
    expect(presets.any((p) => p['id'] == 'duckstation'), isTrue);
  });

  test('PCSX2 preset resolves to CHD in DVD mode', () async {
    final plan = await CoreBridge.presetPlan(
      preset: 'pcsx2',
      platform: 'PS2',
      inputFormat: 'ISO',
    );
    expect(plan['known'], isTrue);
    expect(plan['target_format'], 'CHD');
    expect(plan['media'], 'dvd');
  });

  test('handheld sync dry-run plans a PS2 conversion', () async {
    final root = Directory.systemTemp.createTempSync('openrom_sync_ffi');
    addTearDown(() => root.deleteSync(recursive: true));
    final source = Directory('${root.path}/source')..createSync();
    final target = Directory('${root.path}/target')..createSync();
    final iso = File('${source.path}/ps2_game.iso');
    final bytes = Uint8List(0x9000);
    final magic = 'PLAYSTATION'.codeUnits;
    bytes.setRange(0x8000, 0x8000 + magic.length, magic);
    iso.writeAsBytesSync(bytes);

    final plan = await CoreBridge.syncHandheld(
      sourceFolder: source.path,
      targetFolder: target.path,
      preset: 'pcsx2',
      frontend: 'emudeck',
      dryRun: true,
    );
    expect(plan['success'], isTrue);
    expect(plan['scanned'], 1);
    final items = plan['items'] as List;
    expect(items, hasLength(1));
    final item = (items.first as Map).cast<String, dynamic>();
    expect(item['format'], 'CHD');
    expect(item['action'], 'convert');
    expect(item['destination'], contains('ps2_game.chd'));
    expect(Directory('${target.path}/ps2').existsSync(), isFalse);
  });
}
