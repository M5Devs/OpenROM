// OpenROM — Universal ROM Compression Suite
// M5 Dev | GPL v3

import 'package:flutter/material.dart';
import 'package:flutter_test/flutter_test.dart';
import 'package:gui/core/core.dart';
import 'package:gui/l10n/app_localizations.dart';
import 'package:gui/models/theme_config.dart';
import 'package:gui/services/plugin_service.dart';
import 'package:gui/widgets/plugin_action_panel.dart';

class _FakeActionService extends PluginService {
  String? lastAction;
  Map<String, dynamic>? lastFields;

  @override
  Future<Map<String, dynamic>> runPluginAction({
    required String pluginId,
    required String actionId,
    required Map<String, dynamic> fields,
    String outputDir = '',
    void Function(double percent)? onProgress,
    void Function(String line)? onLog,
  }) async {
    lastAction = actionId;
    lastFields = fields;
    onLog?.call('started');
    onProgress?.call(100);
    return {'success': true, 'output_path': '/tmp/out.iso'};
  }
}

PluginManifest _manifest({required bool withUi}) => PluginManifest.fromJson({
      'schemaVersion': 3,
      'id': 'demo_tool',
      'name': 'Demo Tool',
      'version': '1.0.0',
      'description': 'A demo V3 plugin.',
      'publisher': {'id': 'acme', 'name': 'Acme', 'verified': false},
      'actions': [
        {
          'id': 'convert',
          'label': 'Convert',
          'execution': {
            'kind': 'python',
            'runtime': {'name': 'python'},
            'entrypoint': 'main.py',
            'args': [
              {'kind': 'field', 'field': 'input_file'},
              {'kind': 'literal', 'value': '--fast'},
            ],
            'successExitCodes': [0],
          },
        }
      ],
      if (withUi)
        'ui': {
          'title': 'Demo Tool',
          'tabs': [
            {
              'id': 'main',
              'label': 'Main',
              'sections': [
                {
                  'title': 'Input',
                  'description': 'Choose a file.',
                  'elements': [
                    {
                      'type': 'filePicker',
                      'id': 'input_file',
                      'label': 'Input File',
                      'required': true,
                      'extensions': ['.iso'],
                    },
                    {
                      'type': 'checkbox',
                      'id': 'fast',
                      'label': 'Fast mode',
                      'default': true,
                    },
                    {
                      'type': 'button',
                      'id': 'run',
                      'label': 'Run Action',
                      'action': 'convert',
                      'primary': true,
                    },
                  ],
                }
              ],
            }
          ],
        },
    });

Widget _app(PluginManifest manifest, PluginService service) => MaterialApp(
      localizationsDelegates: AppLocalizations.localizationsDelegates,
      supportedLocales: AppLocalizations.supportedLocales,
      home: Scaffold(
        body: PluginActionPanel(
          plugin: manifest,
          theme: ThemeConfig.defaultTheme(),
          service: service,
        ),
      ),
    );

void main() {
  testWidgets('renders declarative fields and the script trust warning',
      (tester) async {
    await tester
        .pumpWidget(_app(_manifest(withUi: true), _FakeActionService()));
    await tester.pumpAndSettle();

    expect(find.text('Demo Tool'), findsWidgets);
    expect(find.text('Input File *'), findsOneWidget);
    expect(find.text('Fast mode'), findsOneWidget);
    expect(find.text('Run Action'), findsOneWidget);
    expect(
      find.text('Script plugin — runs code on this device'),
      findsOneWidget,
    );
  });

  testWidgets('blocks required fields before dispatching an action',
      (tester) async {
    final service = _FakeActionService();
    await tester.pumpWidget(_app(_manifest(withUi: true), service));
    await tester.pumpAndSettle();

    await tester.tap(find.text('Run Action'));
    await tester.pumpAndSettle();

    expect(find.text('Fill in the required fields first.'), findsOneWidget);
    expect(service.lastAction, isNull);
  });

  testWidgets('runs an action from a manifest without a UI', (tester) async {
    final service = _FakeActionService();
    await tester.pumpWidget(_app(_manifest(withUi: false), service));
    await tester.pumpAndSettle();

    expect(find.text('Convert'), findsOneWidget);
    await tester.tap(find.text('Convert'));
    await tester.pumpAndSettle();

    expect(service.lastAction, 'convert');
    expect(find.text('started'), findsOneWidget);
    expect(find.text('/tmp/out.iso'), findsOneWidget);
  });
}
