// OpenROM — Universal ROM Compression Suite
// M5 Dev | GPL v3

import 'dart:io';

import 'package:openrom_core/openrom_core.dart';
import 'package:path/path.dart' as p;
import 'package:test/test.dart';

void main() {
  test('isX86_64Abi recognises x86 hosts only', () {
    expect(isX86_64Abi('linux_x64'), isTrue);
    expect(isX86_64Abi('macos_x64'), isTrue);
    expect(isX86_64Abi('windows_x64'), isTrue);
    expect(isX86_64Abi('linux_arm64'), isFalse);
    expect(isX86_64Abi('macos_arm64'), isFalse);
    expect(isX86_64Abi('windows_arm64'), isFalse);
  });

  test('resolveChdman_falls_back_when_simd_binary_is_missing', () {
    final tmpDir = Directory.systemTemp.createTempSync('simd_missing_');
    try {
      final standard = p.join(tmpDir.path, 'chdman');
      saveConfig({
        'chdman': standard,
        'chdman-simd': p.join(tmpDir.path, 'missing-chdman-simd'),
      });

      final resolution = resolveChdman(simdMode: true);
      expect(resolution.usingSimd, isFalse);
      expect(resolution.path, standard);
      expect(
        resolution.fallbackReason,
        isX86_64Host ? contains('not found') : contains('x86_64'),
      );
    } finally {
      saveConfig({});
      tmpDir.deleteSync(recursive: true);
    }
  });

  test('resolveChdman_uses_configured_simd_binary_on_x86_64', () {
    if (!isX86_64Host) return;

    final tmpDir = Directory.systemTemp.createTempSync('simd_present_');
    try {
      final standard = p.join(tmpDir.path, 'chdman');
      final simd = p.join(tmpDir.path, 'chdman-simd');
      File(simd).writeAsStringSync('#!/bin/sh\nexit 0\n');
      saveConfig({'chdman': standard, 'chdman-simd': simd});

      final resolution = resolveChdman(simdMode: true);
      expect(resolution.usingSimd, isTrue);
      expect(resolution.path, simd);
      expect(resolution.fallbackReason, isNull);
    } finally {
      saveConfig({});
      tmpDir.deleteSync(recursive: true);
    }
  });

  test('config_option_drives_simd_mode_and_explicit_false_wins', () {
    if (!isX86_64Host) return;

    final tmpDir = Directory.systemTemp.createTempSync('simd_config_');
    try {
      final standard = p.join(tmpDir.path, 'chdman');
      final simd = p.join(tmpDir.path, 'chdman-simd');
      File(simd).writeAsStringSync('#!/bin/sh\nexit 0\n');
      saveConfig({'chdman': standard, 'chdman-simd': simd, 'simd': true});

      expect(resolveChdman().usingSimd, isTrue);
      expect(resolveChdman(simdMode: false).usingSimd, isFalse);
      expect(resolveChdman(simdMode: false).path, standard);
    } finally {
      saveConfig({});
      tmpDir.deleteSync(recursive: true);
    }
  });
}
