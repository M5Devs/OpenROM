// OpenROM — Universal ROM Compression Suite
// M5 Dev | GPL v3

import 'package:path/path.dart' as p;

import 'core_bridge.dart';
import 'retro_achievements_service.dart';

/// Planning and execution for convert-on-copy syncs to SD cards/handhelds.
class HandheldSyncService {
  static Future<Map<String, dynamic>> plan({
    required String sourceFolder,
    required String targetFolder,
    String frontend = '',
    String preset = '',
    bool preferRetroachievements = false,
    bool verifyAfter = false,
    bool deleteSource = false,
    List<String> preferredPaths = const [],
  }) =>
      CoreBridge.syncHandheld(
        sourceFolder: sourceFolder,
        targetFolder: targetFolder,
        frontend: frontend,
        preset: preset,
        preferRetroachievements: preferRetroachievements,
        verifyAfter: verifyAfter,
        deleteSource: deleteSource,
        dryRun: true,
        preferredPaths: preferredPaths,
      );

  static Future<Map<String, dynamic>> run({
    required String sourceFolder,
    required String targetFolder,
    String frontend = '',
    String preset = '',
    bool preferRetroachievements = false,
    bool verifyAfter = false,
    bool deleteSource = false,
    List<String> preferredPaths = const [],
  }) =>
      CoreBridge.syncHandheld(
        sourceFolder: sourceFolder,
        targetFolder: targetFolder,
        frontend: frontend,
        preset: preset,
        preferRetroachievements: preferRetroachievements,
        verifyAfter: verifyAfter,
        deleteSource: deleteSource,
        dryRun: false,
        preferredPaths: preferredPaths,
      );

  /// Returns the files RetroAchievements recognises when several editions of
  /// the same title would otherwise be copied.
  static Future<List<String>> retroAchievementsPreferred({
    required Map<String, dynamic> plan,
    required String username,
    required String apiKey,
  }) async {
    if (username.isEmpty || apiKey.isEmpty) return const [];
    final items = (plan['items'] as List?) ?? const [];
    final groups = <String, List<Map<String, dynamic>>>{};
    for (final raw in items) {
      if (raw is! Map) continue;
      final item = raw.cast<String, dynamic>();
      if (item['action'] == 'skip') continue;
      final title = _normalizedTitle(item['source'] as String? ?? '');
      final platform = item['platform'] as String? ?? '';
      groups.putIfAbsent('$title|$platform', () => []).add(item);
    }
    final preferred = <String>[];
    final service =
        RetroAchievementsService(username: username, apiKey: apiKey);
    for (final group in groups.values) {
      if (group.length < 2) continue;
      for (final item in group) {
        final path = item['source'] as String? ?? '';
        if (path.isEmpty) continue;
        try {
          final result = await service.lookupHash(path);
          if (result.found) {
            preferred.add(path);
            break;
          }
        } catch (_) {
          // A failed lookup must not block the sync.
        }
      }
    }
    return preferred;
  }

  static String _normalizedTitle(String path) {
    var title = p.basenameWithoutExtension(path).toLowerCase();
    title = title.replaceAll(
      RegExp(r'\s*[\(\[](?:disc|disk|cd)\s*\d+[\)\]]', caseSensitive: false),
      '',
    );
    title = title.replaceAll(
      RegExp(r'\s*[-–]\s*(?:disc|disk|cd)\s*\d+', caseSensitive: false),
      '',
    );
    return title.replaceAll(RegExp(r'[^a-z0-9]'), '');
  }
}
