// OpenROM — Universal ROM Compression Suite
// M5 Dev | GPL v3

import 'package:flutter/material.dart';
import 'package:flutter_localizations/flutter_localizations.dart';
import 'package:flutter_test/flutter_test.dart';
import 'package:gui/widgets/error_dialog.dart';
import 'package:gui/models/errors.dart';
import 'package:gui/l10n/app_localizations.dart';
import 'package:gui/models/conversion_job.dart';
import 'package:gui/models/rom_file.dart';
import 'package:gui/models/theme_config.dart';
import 'package:gui/widgets/rom_card.dart';

Widget _wrapWithLocalizations(Widget child) {
  return MaterialApp(
    localizationsDelegates: const [
      AppLocalizations.delegate,
      GlobalMaterialLocalizations.delegate,
      GlobalWidgetsLocalizations.delegate,
    ],
    supportedLocales: AppLocalizations.supportedLocales,
    home: Scaffold(body: child),
  );
}

void main() {
  group('Error Dialog & RomCard Tests', () {
    testWidgets(
      'showOpenROMError displays dialog with title, message and action',
      (tester) async {
        bool actionCalled = false;

        await tester.pumpWidget(
          _wrapWithLocalizations(
            Builder(
              builder: (context) {
                return ElevatedButton(
                  onPressed: () {
                    showOpenROMError(
                      context,
                      OpenROMError.coreNotFound,
                      details: 'Sample raw error stacktrace',
                      onAction: () => actionCalled = true,
                    );
                  },
                  child: const Text('Show Error'),
                );
              },
            ),
          ),
        );

        await tester.tap(find.text('Show Error'));
        await tester.pumpAndSettle();

        expect(find.text('Backend Not Found'), findsOneWidget);
        expect(
          find.text('openrom-core is missing from the app folder.'),
          findsOneWidget,
        );
        expect(
          find.text('Please re-download the full ZIP from GitHub.'),
          findsOneWidget,
        );
        expect(find.text('Details'), findsOneWidget);

        // Expand details
        await tester.tap(find.text('Details'));
        await tester.pumpAndSettle();
        expect(find.text('Sample raw error stacktrace'), findsOneWidget);

        // Tap action button
        await tester.tap(find.text('Open GitHub'));
        await tester.pumpAndSettle();

        expect(actionCalled, isTrue);
      },
    );

    testWidgets(
      'Flatpak sandbox error is localized and offers Flatseal guidance',
      (tester) async {
        await tester.pumpWidget(
          _wrapWithLocalizations(
            Builder(
              builder: (context) {
                return ElevatedButton(
                  onPressed: () => showOpenROMError(
                    context,
                    OpenROMError.sandboxPermissionDenied,
                    details: '/mnt/games/Dreamcast',
                  ),
                  child: const Text('Show Sandbox Error'),
                );
              },
            ),
          ),
        );

        await tester.tap(find.text('Show Sandbox Error'));
        await tester.pumpAndSettle();

        expect(find.text('Flatpak Permission Needed'), findsOneWidget);
        expect(
          find.text(
            "OpenROM can't read this path inside the Flatpak sandbox. "
            'Grant access to this folder in Flatseal, then try again.',
          ),
          findsOneWidget,
        );
        expect(find.text('Open Flatseal'), findsOneWidget);
      },
    );

    testWidgets(
      'RomCard displays failed state with error icon and responds to tap',
      (tester) async {
        final rom = RomFile(
          filename: 'TestGame.bin',
          filepath: '/path/to/TestGame.bin',
          sizeBytes: 1024,
          sizeStr: '1 KB',
          format: 'BIN',
          platform: 'PS1',
          badgeColor: '#000000',
          validTargets: ['CHD'],
        );

        final job = ConversionJob(
          id: '1',
          romFile: rom,
          targetFormat: 'CHD',
          status: JobStatus.failed,
          error: OpenROMError.toolFailed,
          errorMessage: 'chdman failed with exit code 1',
        );

        final theme = ThemeConfig.defaultTheme();

        await tester.pumpWidget(
          _wrapWithLocalizations(
            RomCard(job: job, theme: theme, onDelete: () {}),
          ),
        );

        await tester.pumpAndSettle();

        // Should show failed status icon/indicator
        expect(find.byIcon(Icons.error_outline), findsWidgets);

        // Tap card to open error dialog
        await tester.tap(find.byType(RomCard));
        await tester.pumpAndSettle();

        expect(find.text('Tool Crashed'), findsOneWidget);

        // Expand details
        await tester.tap(find.text('Details'));
        await tester.pumpAndSettle();
        expect(find.text('chdman failed with exit code 1'), findsOneWidget);
      },
    );
  });
}
