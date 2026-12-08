// OpenROM — Universal ROM Compression Suite
// M5 Dev | GPL v3

import 'dart:convert';
import 'dart:io';

import 'package:flutter_test/flutter_test.dart';

/// Locales exposed by `LocaleProvider`. Keep this in sync with the picker.
const _exposedLocales = <String>[
  'en',
  'ar',
  'es',
  'fr',
  'ja',
  'pt',
  'zh',
  'zh_TW',
];

Map<String, dynamic> _load(String locale) {
  final file = File('lib/l10n/app_$locale.arb');
  if (!file.existsSync()) {
    throw StateError('Missing ${file.path}');
  }
  return jsonDecode(file.readAsStringSync()) as Map<String, dynamic>;
}

Set<String> _keys(Map<String, dynamic> arb) =>
    arb.keys.where((key) => !key.startsWith('@')).toSet();

/// Extracts `{placeholders}` while ignoring ICU plural case bodies such as
/// `=1{file}` / `other{files}`. The plural selector itself is kept.
Set<String> _placeholders(String value) {
  final withoutPluralCases = value.replaceAll(
    RegExp(r'(?:=\d+|zero|one|two|few|many|other)\s*\{[^{}]*\}'),
    '',
  );
  final simple = RegExp(r'\{([a-zA-Z_][a-zA-Z0-9_]*)\}')
      .allMatches(withoutPluralCases)
      .map((match) => match.group(1)!)
      .toSet();
  final pluralSelectors = RegExp(r'\{([a-zA-Z_][a-zA-Z0-9_]*),\s*plural')
      .allMatches(value)
      .map((match) => match.group(1)!)
      .toSet();
  return {...simple, ...pluralSelectors};
}

void main() {
  final arbs = {
    for (final locale in _exposedLocales) locale: _load(locale),
  };
  final en = arbs['en']!;
  final enKeys = _keys(en);

  test('all exposed locales have the same ARB keys as en', () {
    for (final locale in _exposedLocales.skip(1)) {
      final keys = _keys(arbs[locale]!);
      final missing = enKeys.difference(keys).toList()..sort();
      final extra = keys.difference(enKeys).toList()..sort();

      expect(
        missing,
        isEmpty,
        reason: '$locale is missing ${missing.length} keys: '
            '${missing.join(', ')}',
      );
      expect(
        extra,
        isEmpty,
        reason: '$locale has ${extra.length} keys not in en: '
            '${extra.join(', ')}',
      );
    }
  });

  test('all exposed locales preserve the same placeholders as en', () {
    for (final key in enKeys) {
      final expected = _placeholders(en[key] as String);
      if (expected.isEmpty) continue;

      for (final locale in _exposedLocales.skip(1)) {
        final value = arbs[locale]![key];
        expect(value, isA<String>(), reason: '$locale:$key is not a string');
        final actual = _placeholders(value as String);
        expect(
          actual,
          expected,
          reason: '$locale:$key placeholder mismatch: '
              'expected $expected, found $actual',
        );
      }
    }
  });
}
