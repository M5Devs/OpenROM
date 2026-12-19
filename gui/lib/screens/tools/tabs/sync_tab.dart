// OpenROM — Universal ROM Compression Suite · M5 Dev | GPL v3

import 'package:file_picker/file_picker.dart';
import 'package:flutter/material.dart';
import 'package:shared_preferences/shared_preferences.dart';

import '../../../core/online_prefs.dart';
import '../../../l10n/app_localizations.dart';
import '../../../models/emulator_preset.dart';
import '../../../models/theme_config.dart';
import '../../../services/handheld_sync_service.dart';

class SyncTab extends StatefulWidget {
  final ThemeConfig theme;
  const SyncTab({super.key, required this.theme});

  @override
  State<SyncTab> createState() => _SyncTabState();
}

class _SyncTabState extends State<SyncTab> {
  String _source = '';
  String _target = '';
  String _frontend = '';
  String _preset = '';
  bool _raPreferred = false;
  bool _verifyAfter = false;
  bool _deleteSource = false;
  bool _busy = false;
  Map<String, dynamic>? _plan;
  List<String> _preferred = const [];

  static const _frontends = <String>[
    '',
    'emudeck',
    'retrodeck',
    'batocera',
    'es-de',
    'onionos',
  ];

  String _frontendLabel(AppLocalizations l10n, String id) {
    switch (id) {
      case 'emudeck':
        return l10n.presetEmudeck;
      case 'retrodeck':
        return l10n.presetRetrodeck;
      case 'batocera':
        return l10n.presetBatocera;
      case 'es-de':
        return l10n.syncFrontendEsde;
      case 'onionos':
        return l10n.syncFrontendOnion;
      default:
        return l10n.syncFrontendNone;
    }
  }

  String _presetLabel(AppLocalizations l10n, String id) {
    if (id.isEmpty) return l10n.presetAuto;
    switch (id) {
      case 'pcsx2':
        return l10n.presetPcsx2;
      case 'duckstation':
        return l10n.presetDuckstation;
      case 'ppsspp':
        return l10n.presetPpsspp;
      case 'dolphin':
        return l10n.presetDolphin;
      case 'emudeck':
        return l10n.presetEmudeck;
      case 'retrodeck':
        return l10n.presetRetrodeck;
      case 'batocera':
        return l10n.presetBatocera;
      default:
        return id;
    }
  }

  Future<void> _pickSource() async {
    final dir = await FilePicker.getDirectoryPath();
    if (dir != null) setState(() => _source = dir);
  }

  Future<void> _pickTarget() async {
    final dir = await FilePicker.getDirectoryPath();
    if (dir != null) setState(() => _target = dir);
  }

  Future<Map<String, dynamic>> _buildPlan() async {
    final plan = await HandheldSyncService.plan(
      sourceFolder: _source,
      targetFolder: _target,
      frontend: _frontend,
      preset: _preset,
      preferRetroachievements: _raPreferred,
      verifyAfter: _verifyAfter,
      deleteSource: _deleteSource,
    );
    if (!_raPreferred) return plan;
    final prefs = await SharedPreferences.getInstance();
    _preferred = await HandheldSyncService.retroAchievementsPreferred(
      plan: plan,
      username: prefs.getString(OnlinePrefs.raUsername) ?? '',
      apiKey: prefs.getString(OnlinePrefs.raApiKey) ?? '',
    );
    if (_preferred.isEmpty) return plan;
    return HandheldSyncService.plan(
      sourceFolder: _source,
      targetFolder: _target,
      frontend: _frontend,
      preset: _preset,
      preferRetroachievements: _raPreferred,
      verifyAfter: _verifyAfter,
      deleteSource: _deleteSource,
      preferredPaths: _preferred,
    );
  }

  Future<void> _estimate() async {
    if (_source.isEmpty || _target.isEmpty) {
      _showError(AppLocalizations.of(context).syncChooseFolders);
      return;
    }
    setState(() => _busy = true);
    try {
      final plan = await _buildPlan();
      if (!mounted) return;
      setState(() => _plan = plan);
      await _showPlan(plan);
    } catch (e) {
      if (mounted) _showError(e.toString());
    } finally {
      if (mounted) setState(() => _busy = false);
    }
  }

  Future<void> _start() async {
    final l10n = AppLocalizations.of(context);
    if (_source.isEmpty || _target.isEmpty) {
      _showError(l10n.syncChooseFolders);
      return;
    }
    if (_deleteSource) {
      final confirmed = await showDialog<bool>(
        context: context,
        builder: (ctx) => AlertDialog(
          title: Text(l10n.syncDeleteConfirmTitle),
          content: Text(l10n.syncDeleteConfirmBody),
          actions: [
            TextButton(
              onPressed: () => Navigator.of(ctx).pop(false),
              child: Text(l10n.cancel),
            ),
            ElevatedButton(
              onPressed: () => Navigator.of(ctx).pop(true),
              child: Text(l10n.syncDeleteConfirmAction),
            ),
          ],
        ),
      );
      if (confirmed != true) return;
    }
    setState(() => _busy = true);
    try {
      final plan = await _buildPlan();
      if (plan['enough_space'] == false) {
        if (mounted) await _showPlan(plan);
        return;
      }
      final result = await HandheldSyncService.run(
        sourceFolder: _source,
        targetFolder: _target,
        frontend: _frontend,
        preset: _preset,
        preferRetroachievements: _raPreferred,
        verifyAfter: _verifyAfter,
        deleteSource: _deleteSource,
        preferredPaths: _preferred,
      );
      if (!mounted) return;
      setState(() => _plan = result);
      await _showPlan(result);
    } catch (e) {
      if (mounted) _showError(e.toString());
    } finally {
      if (mounted) setState(() => _busy = false);
    }
  }

  Future<void> _showPlan(Map<String, dynamic> plan) async {
    final l10n = AppLocalizations.of(context);
    final required = (plan['required_bytes'] as num?)?.toInt() ?? 0;
    final free = (plan['free_bytes'] as num?)?.toInt() ?? 0;
    final enough = plan['enough_space'] != false;
    final scanned = plan['scanned'] ?? 0;
    final converted = plan['converted'] ?? 0;
    final copied = plan['copied'] ?? 0;
    final skipped = plan['skipped'] ?? 0;
    final failed = plan['failed'] ?? 0;
    final error = plan['error']?.toString() ?? '';
    await showDialog<void>(
      context: context,
      builder: (ctx) => AlertDialog(
        title: Text(l10n.syncPlanTitle),
        content: SingleChildScrollView(
          child: Column(
            crossAxisAlignment: CrossAxisAlignment.start,
            mainAxisSize: MainAxisSize.min,
            children: [
              Text(l10n.syncPlanScanned('$scanned')),
              Text(l10n.syncPlanRequired(_bytes(required), _bytes(free))),
              if (!enough)
                Padding(
                  padding: const EdgeInsets.only(top: 8),
                  child: Text(
                    l10n.syncNotEnoughSpace,
                    style: const TextStyle(color: Colors.redAccent),
                  ),
                ),
              if (converted != 0 || copied != 0 || skipped != 0)
                Padding(
                  padding: const EdgeInsets.only(top: 8),
                  child: Text(l10n.syncPlanResult(
                      '$converted', '$copied', '$skipped', '$failed')),
                ),
              if (error.isNotEmpty)
                Padding(
                  padding: const EdgeInsets.only(top: 8),
                  child: Text(error, style: const TextStyle(color: Colors.red)),
                ),
            ],
          ),
        ),
        actions: [
          TextButton(
            onPressed: () => Navigator.of(ctx).pop(),
            child: Text(l10n.close),
          ),
        ],
      ),
    );
  }

  String _bytes(int value) {
    if (value <= 0) return '0 B';
    const units = ['B', 'KB', 'MB', 'GB', 'TB'];
    var size = value.toDouble();
    var unit = 0;
    while (size >= 1024 && unit < units.length - 1) {
      size /= 1024;
      unit++;
    }
    return '${size.toStringAsFixed(1)} ${units[unit]}';
  }

  void _showError(String message) {
    if (!mounted) return;
    ScaffoldMessenger.of(context)
        .showSnackBar(SnackBar(content: Text(message)));
  }

  Widget _folderRow(String label, String value, VoidCallback onPick) {
    final theme = widget.theme;
    return Padding(
      padding: const EdgeInsets.only(bottom: 12),
      child: Row(
        children: [
          Expanded(
            child: Text(
              '$label: ${value.isEmpty ? '—' : value}',
              maxLines: 2,
              overflow: TextOverflow.ellipsis,
              style: TextStyle(color: theme.textPrimary),
            ),
          ),
          const SizedBox(width: 8),
          OutlinedButton(
            onPressed: _busy ? null : onPick,
            child: Text(AppLocalizations.of(context).browse),
          ),
        ],
      ),
    );
  }

  @override
  Widget build(BuildContext context) {
    final l10n = AppLocalizations.of(context);
    final theme = widget.theme;
    return ListView(
      padding: const EdgeInsets.all(20),
      children: [
        Text(
          l10n.syncTitle,
          style: TextStyle(
            color: theme.textPrimary,
            fontSize: 20,
            fontWeight: FontWeight.bold,
          ),
        ),
        const SizedBox(height: 6),
        Text(
          l10n.syncIntro,
          style: TextStyle(color: theme.textSecondary, fontSize: 13),
        ),
        const SizedBox(height: 18),
        _folderRow(l10n.syncSourceFolder, _source, _pickSource),
        _folderRow(l10n.syncTargetFolder, _target, _pickTarget),
        DropdownButtonFormField<String>(
          key: ValueKey('sync-frontend-$_frontend'),
          initialValue: _frontend,
          decoration: InputDecoration(labelText: l10n.syncFrontend),
          items: [
            for (final id in _frontends)
              DropdownMenuItem(
                value: id,
                child: Text(_frontendLabel(l10n, id)),
              ),
          ],
          onChanged:
              _busy ? null : (value) => setState(() => _frontend = value ?? ''),
        ),
        const SizedBox(height: 12),
        DropdownButtonFormField<String>(
          key: ValueKey('sync-preset-$_preset'),
          initialValue: _preset,
          decoration: InputDecoration(labelText: l10n.syncPreset),
          items: [
            DropdownMenuItem(
              value: '',
              child: Text(l10n.presetAuto),
            ),
            for (final preset in kEmulatorPresets)
              DropdownMenuItem(
                value: preset.id,
                child: Text(_presetLabel(l10n, preset.id)),
              ),
          ],
          onChanged:
              _busy ? null : (value) => setState(() => _preset = value ?? ''),
        ),
        const SizedBox(height: 12),
        SwitchListTile(
          contentPadding: EdgeInsets.zero,
          title: Text(l10n.syncRaPreferred,
              style: TextStyle(color: theme.textPrimary)),
          subtitle: Text(l10n.syncRaPreferredSub,
              style: TextStyle(color: theme.textSecondary)),
          value: _raPreferred,
          activeThumbColor: theme.accent,
          onChanged:
              _busy ? null : (value) => setState(() => _raPreferred = value),
        ),
        SwitchListTile(
          contentPadding: EdgeInsets.zero,
          title: Text(l10n.syncVerifyAfter,
              style: TextStyle(color: theme.textPrimary)),
          subtitle: Text(l10n.syncVerifyAfterSub,
              style: TextStyle(color: theme.textSecondary)),
          value: _verifyAfter,
          activeThumbColor: theme.accent,
          onChanged:
              _busy ? null : (value) => setState(() => _verifyAfter = value),
        ),
        SwitchListTile(
          contentPadding: EdgeInsets.zero,
          title: Text(l10n.syncDeleteSource,
              style: TextStyle(color: theme.textPrimary)),
          subtitle: Text(l10n.syncDeleteSourceSub,
              style: TextStyle(color: theme.textSecondary)),
          value: _deleteSource,
          activeThumbColor: theme.accent,
          onChanged:
              _busy ? null : (value) => setState(() => _deleteSource = value),
        ),
        if (_deleteSource)
          Padding(
            padding: const EdgeInsets.only(bottom: 8),
            child: Text(
              l10n.syncDeleteSourceWarning,
              style: const TextStyle(color: Colors.orange, fontSize: 12),
            ),
          ),
        const SizedBox(height: 8),
        Row(
          children: [
            OutlinedButton.icon(
              onPressed: _busy ? null : _estimate,
              icon: const Icon(Icons.calculate_outlined),
              label: Text(l10n.syncEstimate),
            ),
            const SizedBox(width: 12),
            ElevatedButton.icon(
              onPressed: _busy ? null : _start,
              icon: _busy
                  ? const SizedBox(
                      width: 16,
                      height: 16,
                      child: CircularProgressIndicator(strokeWidth: 2),
                    )
                  : const Icon(Icons.sd_storage_outlined),
              label: Text(l10n.syncStart),
            ),
          ],
        ),
        if (_plan != null) ...[
          const SizedBox(height: 20),
          Text(
            l10n.syncLastPlan,
            style: TextStyle(
              color: theme.textPrimary,
              fontWeight: FontWeight.bold,
            ),
          ),
          const SizedBox(height: 6),
          Text(
            l10n.syncPlanScanned('${_plan!['scanned'] ?? 0}'),
            style: TextStyle(color: theme.textSecondary),
          ),
          Text(
            l10n.syncPlanRequired(
              _bytes((_plan!['required_bytes'] as num?)?.toInt() ?? 0),
              _bytes((_plan!['free_bytes'] as num?)?.toInt() ?? 0),
            ),
            style: TextStyle(color: theme.textSecondary),
          ),
        ],
      ],
    );
  }
}
