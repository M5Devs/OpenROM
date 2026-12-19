// OpenROM — Universal ROM Compression Suite
// M5 Dev | GPL v3

import 'package:flutter/material.dart';
import 'package:url_launcher/url_launcher.dart';

import '../controllers/home_controller.dart';
import '../l10n/app_localizations.dart';
import '../models/conversion_job.dart';
import '../models/emulator_preset.dart';
import '../models/errors.dart';
import '../models/theme_config.dart';
import '../services/core_bridge.dart';
import '../widgets/batch_complete_dialog.dart';
import '../widgets/drop_zone.dart';
import '../widgets/error_dialog.dart';
import '../widgets/rom_card.dart';
import '../widgets/romeo_mascot.dart';
import '../widgets/terminal_panel.dart';

class HomeScreen extends StatefulWidget {
  final ThemeConfig theme;
  final HomeController controller;
  final String selectedPreset;
  final ValueChanged<String>? onPresetSelected;

  const HomeScreen({
    super.key,
    required this.theme,
    required this.controller,
    this.selectedPreset = '',
    this.onPresetSelected,
  });

  @override
  State<HomeScreen> createState() => _HomeScreenState();
}

class _HomeScreenState extends State<HomeScreen> {
  bool _wasConverting = false;

  @override
  void initState() {
    super.initState();
    widget.controller.addListener(_onControllerChanged);
    WidgetsBinding.instance.addPostFrameCallback((_) {
      _checkCoreOnStartup();
    });
  }

  @override
  void didUpdateWidget(covariant HomeScreen oldWidget) {
    super.didUpdateWidget(oldWidget);
    if (oldWidget.controller != widget.controller) {
      oldWidget.controller.removeListener(_onControllerChanged);
      widget.controller.addListener(_onControllerChanged);
    }
  }

  @override
  void dispose() {
    widget.controller.removeListener(_onControllerChanged);
    super.dispose();
  }

  void _onControllerChanged() {
    final converting = widget.controller.isConverting;
    // Detect the running -> finished edge and surface the celebration dialog
    // once the batch settles. Only celebrate when nothing failed.
    if (_wasConverting && !converting) {
      final jobs = widget.controller.jobs;
      final anyFailed = jobs.any((j) => j.status == JobStatus.failed);
      if (jobs.isNotEmpty && !anyFailed) {
        WidgetsBinding.instance.addPostFrameCallback((_) => _showSuccess());
      }
    }
    _wasConverting = converting;
    setState(() {});
  }

  void _showSuccess() {
    if (!mounted) return;
    showBatchCompleteDialog(
      context,
      stats: widget.controller.lastBatchStats,
      theme: widget.theme,
      outputDir: widget.controller.lastOutputDir,
    );
  }

  Future<void> _checkCoreOnStartup() async {
    try {
      if (!await CoreBridge.coreExists()) {
        throw OpenROMException(OpenROMError.coreNotFound);
      }
    } on OpenROMException catch (e) {
      if (mounted) {
        showOpenROMError(context, e.error, details: e.details);
      }
    }
  }

  void _handleError(OpenROMException e) {
    if (!mounted) return;
    showOpenROMError(
      context,
      e.error,
      details: e.details,
      onAction: e.error == OpenROMError.sandboxPermissionDenied
          ? () => launchUrl(
                Uri.parse(
                  'https://flathub.org/apps/com.github.tchx84.Flatseal',
                ),
              )
          : null,
    );
  }

  String _presetName(AppLocalizations l10n, String id) {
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
        return l10n.presetNone;
    }
  }

  String _presetDescription(AppLocalizations l10n, String id) {
    switch (id) {
      case 'pcsx2':
        return l10n.presetPcsx2Desc;
      case 'duckstation':
        return l10n.presetDuckstationDesc;
      case 'ppsspp':
        return l10n.presetPpssppDesc;
      case 'dolphin':
        return l10n.presetDolphinDesc;
      case 'emudeck':
        return l10n.presetEmudeckDesc;
      case 'retrodeck':
        return l10n.presetRetrodeckDesc;
      case 'batocera':
        return l10n.presetBatoceraDesc;
      default:
        return l10n.presetNoneDesc;
    }
  }

  Widget _buildPresetBar(BuildContext context, AppLocalizations l10n) {
    final theme = widget.theme;
    final selected = emulatorPresetById(widget.selectedPreset);
    return Container(
      margin: const EdgeInsets.fromLTRB(16, 8, 16, 4),
      padding: const EdgeInsets.symmetric(horizontal: 12, vertical: 8),
      decoration: BoxDecoration(
        color: theme.surface,
        borderRadius: BorderRadius.circular(theme.borderRadius),
        border: Border.all(color: theme.border),
      ),
      child: Column(
        crossAxisAlignment: CrossAxisAlignment.start,
        children: [
          Row(
            children: [
              Icon(Icons.sports_esports_outlined,
                  color: theme.accent, size: 20),
              const SizedBox(width: 8),
              Text(
                l10n.presetTitle,
                style: TextStyle(
                  color: theme.textPrimary,
                  fontWeight: FontWeight.bold,
                ),
              ),
              const SizedBox(width: 12),
              Expanded(
                child: DropdownButton<String>(
                  value: widget.selectedPreset,
                  isExpanded: true,
                  dropdownColor: theme.surface,
                  style: TextStyle(color: theme.textPrimary),
                  items: [
                    DropdownMenuItem(value: '', child: Text(l10n.presetNone)),
                    for (final preset in kEmulatorPresets)
                      DropdownMenuItem(
                        value: preset.id,
                        child: Text(_presetName(l10n, preset.id)),
                      ),
                  ],
                  onChanged: (value) =>
                      widget.onPresetSelected?.call(value ?? ''),
                ),
              ),
            ],
          ),
          if (selected != null)
            Padding(
              padding: const EdgeInsets.only(top: 4, left: 28),
              child: Text(
                _presetDescription(l10n, selected.id),
                maxLines: 2,
                overflow: TextOverflow.ellipsis,
                style: TextStyle(color: theme.textSecondary, fontSize: 12),
              ),
            ),
        ],
      ),
    );
  }

  @override
  Widget build(BuildContext context) {
    final l10n = AppLocalizations.of(context);
    final controller = widget.controller;
    final jobs = controller.jobs;

    return DropZone(
      theme: widget.theme,
      onFilesDropped: (paths) =>
          controller.addFilesFromPaths(paths, onError: _handleError),
      child: Column(
        children: [
          if (jobs.any(
            (j) => j.status == JobStatus.done || j.status == JobStatus.failed,
          ))
            Padding(
              padding: const EdgeInsets.symmetric(horizontal: 16, vertical: 4),
              child: Row(
                mainAxisAlignment: MainAxisAlignment.end,
                children: [
                  TextButton.icon(
                    onPressed: controller.clearCompleted,
                    icon: const Icon(
                      Icons.cleaning_services_outlined,
                      size: 16,
                    ),
                    label: Text(l10n.toolsClearCompleted),
                  ),
                ],
              ),
            ),
          if (widget.onPresetSelected != null) _buildPresetBar(context, l10n),
          Expanded(
            child: jobs.isEmpty
                ? Center(
                    child: Column(
                      mainAxisAlignment: MainAxisAlignment.center,
                      children: [
                        // A skin may ship its own dropzone illustration; fall
                        // back to the animated ROMéo idle mascot otherwise.
                        if (skinDropzoneArt(widget.theme) != null)
                          DropzoneArtwork(theme: widget.theme, size: 120)
                        else
                          const RomeoMascot(
                            asset: RomeoAssets.idle,
                            size: 120,
                          ),
                        const SizedBox(height: 16),
                        Text(
                          '${l10n.dropZoneHint}, ${l10n.dropZoneSubHint.toLowerCase()}',
                          style: TextStyle(
                            fontFamily: widget.theme.fontFamily,
                            color: widget.theme.textSecondary,
                            fontSize: 16,
                          ),
                        ),
                      ],
                    ),
                  )
                : ReorderableListView.builder(
                    itemCount: jobs.length,
                    // ignore: deprecated_member_use
                    onReorder: controller.reorderJobs,
                    itemBuilder: (context, index) {
                      final job = jobs[index];
                      return RomCard(
                        key: ValueKey(job.id),
                        job: job,
                        theme: widget.theme,
                        onDelete: () => controller.removeJob(index),
                      );
                    },
                  ),
          ),
          if (controller.showTerminal)
            TerminalPanel(
              logs: controller.logs,
              theme: widget.theme,
              isConverting: controller.isConverting,
              onClose: () => controller.toggleTerminal(false),
              onClear: controller.clearLogs,
            ),
        ],
      ),
    );
  }
}
