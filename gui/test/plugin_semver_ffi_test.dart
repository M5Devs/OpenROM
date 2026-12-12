// OpenROM — Universal ROM Compression Suite
// M5 Dev | GPL v3

import 'package:flutter_test/flutter_test.dart';
import 'package:gui/ffi/openrom_ffi_service.dart';

/// The GUI owns no version arithmetic: ordering and compatibility are answered
/// by the core. These tests pin that contract from the Dart side.
void main() {
  final ffi = OpenRomFfiService.instance;

  test('semverCompare orders versions with the core', () {
    expect(ffi.semverCompare('1.2.3', '1.2.4'), -1);
    expect(ffi.semverCompare('1.2.4', '1.2.3'), 1);
    expect(ffi.semverCompare('1.2.3', '1.2.3'), 0);
    expect(ffi.semverCompare('1.0.0-rc.1', '1.0.0'), -1);
  });

  test('semverCompare reports unparseable input as null', () {
    expect(ffi.semverCompare('not-a-version', '1.0.0'), isNull);
    expect(ffi.semverCompare('', '1.0.0'), isNull);
  });

  test('pluginIsCompatible applies the core minimum-version rule', () {
    expect(ffi.pluginIsCompatible('4.3.1', '3.9.0'), isTrue);
    expect(ffi.pluginIsCompatible('4.3.1', '4.3.1'), isTrue);
    expect(ffi.pluginIsCompatible('4.3.1', '4.3.2'), isFalse);
    expect(ffi.pluginIsCompatible('4.3.1', ''), isTrue);
  });
}
