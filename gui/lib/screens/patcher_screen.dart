// OpenROM — Universal ROM Compression Suite
// M5 Dev | GPL v3

import 'dart:typed_data';

import 'package:desktop_drop/desktop_drop.dart';
import 'package:file_picker/file_picker.dart';
import 'package:flutter/material.dart';
import 'package:path/path.dart' as p;

import '../widgets/error_dialog.dart';
import '../models/errors.dart';
import '../l10n/app_localizations.dart';
import '../models/theme_config.dart';
import '../patcher/patcher.dart';
import '../patcher/patcher_factory.dart';
import '../services/core_bridge.dart';
import '../services/patcher_service.dart';
import '../services/patch_builder_service.dart';

class PatcherScreen extends StatefulWidget {
  final ThemeConfig theme;
  final PatcherService? patcherService;
  final PatchBuilderService? patchBuilderService;

  const PatcherScreen({
    super.key,
    required this.theme,
    this.patcherService,
    this.patchBuilderService,
  });

  @override
  State<PatcherScreen> createState() => _PatcherScreenState();
}

class _PatcherScreenState extends State<PatcherScreen> {
  @override
  Widget build(BuildContext context) {
    final l10n = AppLocalizations.of(context);
    final theme = widget.theme;

    return DefaultTabController(
      length: 4,
      child: Scaffold(
        backgroundColor: Colors.transparent,
        body: Column(
          children: [
            Container(
              color: theme.sidebarBg,
              child: TabBar(
                indicatorColor: theme.accent,
                labelColor: theme.accent,
                unselectedLabelColor: theme.textSecondary,
                tabs: [
                  Tab(
                    icon: const Icon(Icons.healing_outlined),
                    text: l10n.patcherApplyButton,
                  ),
                  Tab(
                    icon: const Icon(Icons.build_outlined),
                    text: l10n.patcherBuildTab,
                  ),
                  Tab(
                    icon: const Icon(Icons.queue_outlined),
                    text: l10n.patcherQueueTab,
                  ),
                  Tab(
                    icon: const Icon(Icons.library_add_outlined),
                    text: l10n.patcherBatchBuild,
                  ),
                ],
              ),
            ),
            Expanded(
              child: TabBarView(
                children: [
                  _ApplyPatchTab(
                    theme: theme,
                    patcherService: widget.patcherService,
                  ),
                  _BuildPatchTab(
                    theme: theme,
                    patchBuilderService: widget.patchBuilderService,
                  ),
                  _PatchQueueTab(
                    theme: theme,
                    patcherService: widget.patcherService,
                  ),
                  _BatchBuildTab(
                    theme: theme,
                    patchBuilderService: widget.patchBuilderService,
                  ),
                ],
              ),
            ),
          ],
        ),
      ),
    );
  }
}

// ── Tab 1: Apply Patch ────────────────────────────────────────────────────────

class _ApplyPatchTab extends StatefulWidget {
  final ThemeConfig theme;
  final PatcherService? patcherService;

  const _ApplyPatchTab({required this.theme, this.patcherService});

  @override
  State<_ApplyPatchTab> createState() => _ApplyPatchTabState();
}

class _ApplyPatchTabState extends State<_ApplyPatchTab> {
  late final PatcherService _patcherService;

  String _romPath = '';
  String _patchPath = '';
  String _outputPath = '';

  bool _sameFolder = true;
  bool _ignoreChecksum = false;
  bool _isPatching = false;
  bool _isDragging = false;
  String _namingMode = 'suffix';

  PatchReport? _report;

  bool get _isSspPatch =>
      _patchPath.isNotEmpty && PatcherFactory.isSspPatch(_patchPath);

  @override
  void initState() {
    super.initState();
    _patcherService = widget.patcherService ?? PatcherService();
  }

  void _updateOutputPath() {
    if (_isSspPatch) return; // SSP patches in-place, no output file
    if (_sameFolder && _romPath.isNotEmpty) {
      setState(() {
        _outputPath =
            PatcherFactory.outputName(_romPath, _patchPath, _namingMode);
      });
    }
  }

  Future<void> _pickRomFile() async {
    final result = await FilePicker.pickFile(
      type: _isSspPatch ? FileType.custom : FileType.any,
      allowedExtensions: _isSspPatch ? ['bin'] : null,
    );
    if (result?.path != null) {
      setState(() {
        _romPath = result!.path!;
        _report = null;
      });
      _updateOutputPath();
    }
  }

  Future<void> _pickPatchFile() async {
    final result = await FilePicker.pickFile(
      type: FileType.custom,
      allowedExtensions: PatcherFactory.patchPickerExtensions.toList(),
    );
    if (result?.path != null) {
      setState(() {
        _patchPath = result!.path!;
        _report = null;
      });
      _updateOutputPath();
    }
  }

  Future<void> _pickOutputFile() async {
    String? initialDir;
    String? initialName;
    if (_romPath.isNotEmpty) {
      initialDir = p.dirname(_romPath);
      initialName = p.basename(
          PatcherFactory.outputName(_romPath, _patchPath, _namingMode));
    }

    final outUri = await FilePicker.saveFile(
      dialogTitle: AppLocalizations.of(context).patcherSelectOutputFile,
      fileName: initialName ?? 'patched_game',
      initialDirectory: initialDir,
      bytes: Uint8List(0),
    );

    final savePath = _pathFromSaveUri(outUri);
    if (savePath != null && savePath.isNotEmpty) {
      setState(() {
        _outputPath = savePath;
        _report = null;
      });
    }
  }

  void _handleDroppedFiles(List<String> paths) {
    if (paths.isEmpty) return;

    String? newPatch;
    String? newRom;

    if (paths.length >= 2) {
      for (final path in paths) {
        if (PatcherFactory.isSupportedPatch(path)) {
          newPatch ??= path;
        } else {
          newRom ??= path;
        }
      }
    } else {
      final path = paths.first;
      if (PatcherFactory.isSupportedPatch(path)) {
        newPatch = path;
      } else {
        newRom = path;
      }
    }

    setState(() {
      _patchPath = newPatch ?? _patchPath;
      _romPath = newRom ?? _romPath;
      _report = null;
    });

    _updateOutputPath();
  }

  Future<void> _applyPatch() async {
    if (_romPath.isEmpty || _patchPath.isEmpty) return;
    if (!_isSspPatch && _outputPath.isEmpty) return;

    setState(() {
      _isPatching = true;
      _report = null;
    });

    try {
      if (_isSspPatch) {
        await _patcherService.applySspPatch(
          sspPath: _patchPath,
          binPath: _romPath,
        );
        if (mounted) {
          setState(() {
            _report = const PatchReport(format: 'SSP');
            _isPatching = false;
          });
        }
        return;
      }

      final report = await _patcherService.applyPatch(
        romPath: _romPath,
        patchPath: _patchPath,
        outputPath: _outputPath,
        ignoreChecksum: _ignoreChecksum,
      );

      if (mounted) {
        setState(() {
          _report = report;
          _isPatching = false;
        });
      }
    } on OpenROMException catch (e) {
      if (mounted) {
        setState(() => _isPatching = false);
        showOpenROMError(context, e.error, details: e.details);
      }
    } catch (e) {
      if (mounted) {
        setState(() => _isPatching = false);
        showOpenROMError(
          context,
          OpenROMError.conversionFailed,
          details: e.toString(),
        );
      }
    }
  }

  @override
  Widget build(BuildContext context) {
    final l10n = AppLocalizations.of(context);
    final theme = widget.theme;
    final formatBadge = PatcherFactory.formatName(_patchPath);
    final canApply = !_isPatching &&
        _romPath.isNotEmpty &&
        _patchPath.isNotEmpty &&
        (_isSspPatch || _outputPath.isNotEmpty);

    return DropTarget(
      onDragEntered: (_) => setState(() => _isDragging = true),
      onDragExited: (_) => setState(() => _isDragging = false),
      onDragDone: (details) {
        setState(() => _isDragging = false);
        _handleDroppedFiles(details.files.map((f) => f.path).toList());
      },
      child: Stack(
        children: [
          Container(
            color: theme.background,
            child: SingleChildScrollView(
              padding: const EdgeInsets.all(28.0),
              child: Center(
                child: Container(
                  constraints: const BoxConstraints(maxWidth: 720),
                  child: Column(
                    crossAxisAlignment: CrossAxisAlignment.start,
                    children: [
                      // Header
                      Row(
                        children: [
                          const Text('🩹', style: TextStyle(fontSize: 28)),
                          const SizedBox(width: 12),
                          Text(
                            l10n.patcherTitle,
                            style: TextStyle(
                              fontSize: 24,
                              fontWeight: FontWeight.bold,
                              color: theme.textPrimary,
                            ),
                          ),
                        ],
                      ),
                      const SizedBox(height: 24),

                      // ROM File Picker
                      _buildFileSection(
                        label: l10n.patcherRomFile,
                        path: _romPath,
                        onBrowse: _pickRomFile,
                        theme: theme,
                        browseTooltip: l10n.browse,
                      ),
                      const SizedBox(height: 20),

                      if (PatcherFactory.isArchiveRom(_romPath))
                        Padding(
                          padding: const EdgeInsets.only(top: 6),
                          child: Text(
                            l10n.patcherArchiveRom,
                            style: TextStyle(
                              color: theme.textSecondary,
                              fontSize: 13,
                            ),
                          ),
                        ),
                      const SizedBox(height: 20),

                      // Patch File Picker + Badge
                      _buildFileSection(
                        label: l10n.patcherPatchFile,
                        path: _patchPath,
                        onBrowse: _pickPatchFile,
                        theme: theme,
                        browseTooltip: l10n.browse,
                      ),
                      if (formatBadge != null) ...[
                        const SizedBox(height: 8),
                        Row(
                          children: [
                            Container(
                              padding: const EdgeInsets.symmetric(
                                horizontal: 10,
                                vertical: 4,
                              ),
                              decoration: BoxDecoration(
                                color: theme.accent,
                                borderRadius: BorderRadius.circular(12),
                              ),
                              child: Text(
                                formatBadge,
                                style: const TextStyle(
                                  color: Colors.white,
                                  fontWeight: FontWeight.bold,
                                  fontSize: 12,
                                ),
                              ),
                            ),
                            const SizedBox(width: 8),
                            Text(
                              l10n.patcherAutoDetected,
                              style: TextStyle(
                                color: theme.textSecondary,
                                fontSize: 13,
                              ),
                            ),
                          ],
                        ),
                      ],
                      if (_isSspPatch) ...[
                        const SizedBox(height: 12),
                        Container(
                          width: double.infinity,
                          padding: const EdgeInsets.all(10),
                          decoration: BoxDecoration(
                            color: Colors.orange.withValues(alpha: 0.15),
                            borderRadius: BorderRadius.circular(8),
                            border: Border.all(color: Colors.orange),
                          ),
                          child: Row(
                            children: [
                              const Icon(
                                Icons.warning_amber_rounded,
                                color: Colors.orange,
                                size: 20,
                              ),
                              const SizedBox(width: 8),
                              Expanded(
                                child: Text(
                                  l10n.patcherSspWarning,
                                  style: TextStyle(
                                    color: Colors.orange.shade200,
                                    fontSize: 13,
                                  ),
                                ),
                              ),
                            ],
                          ),
                        ),
                      ],
                      const SizedBox(height: 20),

                      if (!_isSspPatch) ...[
                        // Output File Picker
                        _buildFileSection(
                          label: l10n.patcherOutputFile,
                          path: _outputPath,
                          onBrowse: _pickOutputFile,
                          theme: theme,
                          browseTooltip: l10n.browse,
                        ),
                        const SizedBox(height: 6),

                        // Same folder as ROM checkbox
                        Material(
                          color: Colors.transparent,
                          child: CheckboxListTile(
                            value: _sameFolder,
                            contentPadding: EdgeInsets.zero,
                            dense: true,
                            controlAffinity: ListTileControlAffinity.leading,
                            activeColor: theme.accent,
                            title: Text(
                              l10n.patcherSameFolder,
                              style: TextStyle(
                                color: theme.textPrimary,
                                fontSize: 14,
                              ),
                            ),
                            onChanged: (val) {
                              setState(() {
                                _sameFolder = val ?? true;
                              });
                              _updateOutputPath();
                            },
                          ),
                        ),
                        const SizedBox(height: 4),

                        _OutputNamingSelector(
                          theme: theme,
                          value: _namingMode,
                          onChanged: (mode) {
                            setState(() => _namingMode = mode);
                            _updateOutputPath();
                          },
                        ),
                        const SizedBox(height: 4),

                        // Ignore checksum errors checkbox
                        Material(
                          color: Colors.transparent,
                          child: CheckboxListTile(
                            value: _ignoreChecksum,
                            contentPadding: EdgeInsets.zero,
                            dense: true,
                            controlAffinity: ListTileControlAffinity.leading,
                            activeColor: theme.accent,
                            title: Text(
                              l10n.patcherIgnoreChecksum,
                              style: TextStyle(
                                color: theme.textPrimary,
                                fontSize: 14,
                              ),
                            ),
                            onChanged: (val) {
                              setState(() {
                                _ignoreChecksum = val ?? false;
                              });
                            },
                          ),
                        ),
                        const SizedBox(height: 24),
                      ],

                      // Apply Patch Button
                      SizedBox(
                        width: double.infinity,
                        height: 48,
                        child: ElevatedButton(
                          style: ElevatedButton.styleFrom(
                            backgroundColor: theme.accent,
                            disabledBackgroundColor: theme.accent.withValues(
                              alpha: 0.4,
                            ),
                            foregroundColor: Colors.white,
                            shape: RoundedRectangleBorder(
                              borderRadius: BorderRadius.circular(
                                theme.borderRadius,
                              ),
                            ),
                          ),
                          onPressed: canApply ? _applyPatch : null,
                          child: _isPatching
                              ? const SizedBox(
                                  width: 24,
                                  height: 24,
                                  child: CircularProgressIndicator(
                                    color: Colors.white,
                                    strokeWidth: 2.5,
                                  ),
                                )
                              : Text(
                                  l10n.patcherApplyButton,
                                  style: const TextStyle(
                                    fontSize: 16,
                                    fontWeight: FontWeight.bold,
                                  ),
                                ),
                        ),
                      ),

                      // Result Report Card
                      if (_report != null) ...[
                        const SizedBox(height: 28),
                        const Divider(color: Colors.white12),
                        const SizedBox(height: 16),
                        Container(
                          width: double.infinity,
                          padding: const EdgeInsets.all(20),
                          decoration: BoxDecoration(
                            color: theme.surface,
                            borderRadius: BorderRadius.circular(
                              theme.borderRadius,
                            ),
                            border: Border.all(
                              color: Colors.green.withValues(alpha: 0.5),
                            ),
                          ),
                          child: Column(
                            crossAxisAlignment: CrossAxisAlignment.start,
                            children: [
                              Row(
                                children: [
                                  const Icon(
                                    Icons.check_circle,
                                    color: Colors.greenAccent,
                                    size: 24,
                                  ),
                                  const SizedBox(width: 10),
                                  Text(
                                    l10n.patcherSuccess,
                                    style: const TextStyle(
                                      color: Colors.greenAccent,
                                      fontWeight: FontWeight.bold,
                                      fontSize: 16,
                                    ),
                                  ),
                                ],
                              ),
                              const SizedBox(height: 12),
                              Text(
                                '${l10n.patcherFormat}: ${_report!.format.toUpperCase()}',
                                style: TextStyle(
                                  color: theme.textPrimary,
                                  fontWeight: FontWeight.w600,
                                  fontSize: 14,
                                ),
                              ),
                              if (_report!.checks.isNotEmpty) ...[
                                const SizedBox(height: 10),
                                ..._report!.checks.map((check) {
                                  final isPassed =
                                      check.outcome == CheckOutcome.passed;
                                  final outcomeText = isPassed
                                      ? l10n.patcherChecksumPassed
                                      : l10n.patcherChecksumSkipped;
                                  return Padding(
                                    padding: const EdgeInsets.only(top: 4.0),
                                    child: Row(
                                      children: [
                                        Icon(
                                          isPassed ? Icons.check : Icons.remove,
                                          color: isPassed
                                              ? Colors.greenAccent
                                              : Colors.amberAccent,
                                          size: 18,
                                        ),
                                        const SizedBox(width: 8),
                                        Text(
                                          '${check.label} $outcomeText',
                                          style: TextStyle(
                                            color: theme.textSecondary,
                                            fontSize: 13,
                                          ),
                                        ),
                                      ],
                                    ),
                                  );
                                }),
                              ],
                            ],
                          ),
                        ),
                      ],
                    ],
                  ),
                ),
              ),
            ),
          ),

          // Drag & drop highlight overlay
          if (_isDragging)
            Container(
              color: theme.background.withValues(alpha: 0.85),
              child: Center(
                child: Column(
                  mainAxisSize: MainAxisSize.min,
                  children: [
                    Icon(Icons.file_download, size: 64, color: theme.accent),
                    const SizedBox(height: 16),
                    Text(
                      l10n.patcherDropHint,
                      style: TextStyle(
                        fontSize: 20,
                        fontWeight: FontWeight.bold,
                        color: theme.textPrimary,
                      ),
                    ),
                  ],
                ),
              ),
            ),
        ],
      ),
    );
  }

  Widget _buildFileSection({
    required String label,
    required String path,
    required VoidCallback onBrowse,
    required ThemeConfig theme,
    required String browseTooltip,
  }) {
    return Column(
      crossAxisAlignment: CrossAxisAlignment.start,
      children: [
        Text(
          label,
          style: TextStyle(
            color: theme.textPrimary,
            fontWeight: FontWeight.bold,
            fontSize: 14,
          ),
        ),
        const SizedBox(height: 8),
        Row(
          children: [
            Expanded(
              child: Container(
                padding: const EdgeInsets.symmetric(
                  horizontal: 14,
                  vertical: 12,
                ),
                decoration: BoxDecoration(
                  color: theme.surface,
                  borderRadius: BorderRadius.circular(theme.borderRadius),
                  border: Border.all(color: Colors.white12),
                ),
                child: Text(
                  path.isEmpty ? '...' : path,
                  style: TextStyle(
                    color:
                        path.isEmpty ? theme.textSecondary : theme.textPrimary,
                    fontSize: 13,
                  ),
                  maxLines: 1,
                  overflow: TextOverflow.ellipsis,
                ),
              ),
            ),
            const SizedBox(width: 10),
            IconButton.filledTonal(
              style: IconButton.styleFrom(
                backgroundColor: theme.surface,
                foregroundColor: theme.textPrimary,
                shape: RoundedRectangleBorder(
                  borderRadius: BorderRadius.circular(theme.borderRadius),
                  side: const BorderSide(color: Colors.white12),
                ),
                padding: const EdgeInsets.all(12),
              ),
              onPressed: onBrowse,
              tooltip: browseTooltip,
              icon: const Icon(Icons.folder_open, size: 20),
            ),
          ],
        ),
      ],
    );
  }
}

// ── Tab 2: Build Patch ────────────────────────────────────────────────────────

class _BuildPatchTab extends StatefulWidget {
  final ThemeConfig theme;
  final PatchBuilderService? patchBuilderService;

  const _BuildPatchTab({required this.theme, this.patchBuilderService});

  @override
  State<_BuildPatchTab> createState() => _BuildPatchTabState();
}

class _BuildPatchTabState extends State<_BuildPatchTab> {
  late final PatchBuilderService _patchBuilderService;

  String _originalPath = '';
  String _modifiedPath = '';
  String _outputPath = '';
  String _selectedFormat = 'xdelta'; // 'xdelta', 'IPS', 'BPS'

  bool _isBuilding = false;
  PatchBuildReport? _report;

  final List<String> _formats = [
    'xdelta',
    'IPS',
    'IPS32',
    'BPS',
    'UPS',
    'EBP',
    'PPF3',
    'APS (GBA)',
    'APS (N64)',
  ];

  @override
  void initState() {
    super.initState();
    _patchBuilderService = widget.patchBuilderService ?? PatchBuilderService();
  }

  String _getFormatExtension(String format) {
    switch (format.toLowerCase()) {
      case 'ips':
        return '.ips';
      case 'ips32':
        return '.ips32';
      case 'bps':
        return '.bps';
      case 'ups':
        return '.ups';
      case 'ebp':
        return '.ebp';
      case 'ppf':
      case 'ppf3':
        return '.ppf';
      case 'aps (gba)':
      case 'aps_gba':
      case 'aps (n64)':
      case 'aps_n64':
      case 'aps':
        return '.aps';
      case 'xdelta':
      default:
        return '.xdelta';
    }
  }

  void _updateOutputPath() {
    if (_originalPath.isNotEmpty) {
      final dir = p.dirname(_originalPath);
      final nameWithoutExt = p.basenameWithoutExtension(_originalPath);
      final ext = _getFormatExtension(_selectedFormat);
      setState(() {
        _outputPath = p.join(dir, '${nameWithoutExt}_patch$ext');
      });
    }
  }

  Future<void> _pickOriginalFile() async {
    final result = await FilePicker.pickFile(type: FileType.any);
    if (result?.path != null) {
      setState(() {
        _originalPath = result!.path!;
        _report = null;
      });
      _updateOutputPath();
    }
  }

  Future<void> _pickModifiedFile() async {
    final result = await FilePicker.pickFile(type: FileType.any);
    if (result?.path != null) {
      setState(() {
        _modifiedPath = result!.path!;
        _report = null;
      });
    }
  }

  Future<void> _pickOutputFile() async {
    String? initialDir;
    String? initialName;
    if (_originalPath.isNotEmpty) {
      initialDir = p.dirname(_originalPath);
      final nameWithoutExt = p.basenameWithoutExtension(_originalPath);
      final ext = _getFormatExtension(_selectedFormat);
      initialName = '${nameWithoutExt}_patch$ext';
    }

    final outUri = await FilePicker.saveFile(
      dialogTitle: AppLocalizations.of(context).patcherSelectPatchOutputFile,
      fileName: initialName ?? 'patch',
      initialDirectory: initialDir,
      bytes: Uint8List(0),
    );

    final savePath = _pathFromSaveUri(outUri);
    if (savePath != null && savePath.isNotEmpty) {
      setState(() {
        _outputPath = savePath;
        _report = null;
      });
    }
  }

  Future<void> _createPatch() async {
    if (_originalPath.isEmpty || _modifiedPath.isEmpty || _outputPath.isEmpty) {
      return;
    }

    setState(() {
      _isBuilding = true;
      _report = null;
    });

    try {
      final report = await _patchBuilderService.buildPatch(
        originalPath: _originalPath,
        modifiedPath: _modifiedPath,
        outputPath: _outputPath,
        format: _selectedFormat,
      );

      if (mounted) {
        setState(() {
          _report = report;
          _isBuilding = false;
        });
      }
    } on OpenROMException catch (e) {
      if (mounted) {
        setState(() => _isBuilding = false);
        showOpenROMError(context, e.error, details: e.details);
      }
    } catch (e) {
      if (mounted) {
        setState(() => _isBuilding = false);
        showOpenROMError(
          context,
          OpenROMError.conversionFailed,
          details: e.toString(),
        );
      }
    }
  }

  @override
  Widget build(BuildContext context) {
    final l10n = AppLocalizations.of(context);
    final theme = widget.theme;
    final canBuild = !_isBuilding &&
        _originalPath.isNotEmpty &&
        _modifiedPath.isNotEmpty &&
        _outputPath.isNotEmpty;

    return SingleChildScrollView(
      padding: const EdgeInsets.all(28.0),
      child: Center(
        child: Container(
          constraints: const BoxConstraints(maxWidth: 720),
          child: Column(
            crossAxisAlignment: CrossAxisAlignment.start,
            children: [
              // Header
              Row(
                children: [
                  const Text('🛠️', style: TextStyle(fontSize: 28)),
                  const SizedBox(width: 12),
                  Text(
                    l10n.patcherBuildTab,
                    style: TextStyle(
                      fontSize: 24,
                      fontWeight: FontWeight.bold,
                      color: theme.textPrimary,
                    ),
                  ),
                ],
              ),
              const SizedBox(height: 24),

              // Original ROM Picker
              _buildFileSection(
                label: l10n.patcherOriginalRom,
                path: _originalPath,
                onBrowse: _pickOriginalFile,
                theme: theme,
                browseTooltip: l10n.browse,
              ),
              const SizedBox(height: 20),

              // Modified ROM Picker
              _buildFileSection(
                label: l10n.patcherModifiedRom,
                path: _modifiedPath,
                onBrowse: _pickModifiedFile,
                theme: theme,
                browseTooltip: l10n.browse,
              ),
              const SizedBox(height: 20),

              // Format Dropdown
              Text(
                l10n.outputFormat,
                style: TextStyle(
                  color: theme.textPrimary,
                  fontWeight: FontWeight.bold,
                  fontSize: 14,
                ),
              ),
              const SizedBox(height: 8),
              Container(
                padding: const EdgeInsets.symmetric(horizontal: 14),
                decoration: BoxDecoration(
                  color: theme.surface,
                  borderRadius: BorderRadius.circular(theme.borderRadius),
                  border: Border.all(color: Colors.white12),
                ),
                child: DropdownButtonHideUnderline(
                  child: DropdownButton<String>(
                    value: _selectedFormat,
                    isExpanded: true,
                    dropdownColor: theme.surface,
                    style: TextStyle(color: theme.textPrimary, fontSize: 14),
                    items: _formats.map((f) {
                      return DropdownMenuItem<String>(value: f, child: Text(f));
                    }).toList(),
                    onChanged: (val) {
                      if (val != null) {
                        setState(() {
                          _selectedFormat = val;
                        });
                        _updateOutputPath();
                      }
                    },
                  ),
                ),
              ),
              const SizedBox(height: 20),

              // Output Patch Picker
              _buildFileSection(
                label: l10n.patcherOutputPatchFile,
                path: _outputPath,
                onBrowse: _pickOutputFile,
                theme: theme,
                browseTooltip: l10n.browse,
              ),
              const SizedBox(height: 28),

              // Create Patch Button
              SizedBox(
                width: double.infinity,
                height: 48,
                child: ElevatedButton(
                  style: ElevatedButton.styleFrom(
                    backgroundColor: theme.accent,
                    disabledBackgroundColor: theme.accent.withValues(
                      alpha: 0.4,
                    ),
                    foregroundColor: Colors.white,
                    shape: RoundedRectangleBorder(
                      borderRadius: BorderRadius.circular(theme.borderRadius),
                    ),
                  ),
                  onPressed: canBuild ? _createPatch : null,
                  child: _isBuilding
                      ? const SizedBox(
                          width: 24,
                          height: 24,
                          child: CircularProgressIndicator(
                            color: Colors.white,
                            strokeWidth: 2.5,
                          ),
                        )
                      : Text(
                          l10n.patcherCreateButton,
                          style: const TextStyle(
                            fontSize: 16,
                            fontWeight: FontWeight.bold,
                          ),
                        ),
                ),
              ),

              // Result Card
              if (_report != null) ...[
                const SizedBox(height: 28),
                const Divider(color: Colors.white12),
                const SizedBox(height: 16),
                Container(
                  width: double.infinity,
                  padding: const EdgeInsets.all(20),
                  decoration: BoxDecoration(
                    color: theme.surface,
                    borderRadius: BorderRadius.circular(theme.borderRadius),
                    border: Border.all(
                      color: Colors.green.withValues(alpha: 0.5),
                    ),
                  ),
                  child: Column(
                    crossAxisAlignment: CrossAxisAlignment.start,
                    children: [
                      Row(
                        children: [
                          const Icon(
                            Icons.check_circle,
                            color: Colors.greenAccent,
                            size: 24,
                          ),
                          const SizedBox(width: 10),
                          Text(
                            l10n.patcherBuildSuccess,
                            style: const TextStyle(
                              color: Colors.greenAccent,
                              fontWeight: FontWeight.bold,
                              fontSize: 16,
                            ),
                          ),
                        ],
                      ),
                      const SizedBox(height: 12),
                      Text(
                        '${l10n.patcherFormat}: ${_report!.format}',
                        style: TextStyle(
                          color: theme.textPrimary,
                          fontWeight: FontWeight.w600,
                          fontSize: 14,
                        ),
                      ),
                      const SizedBox(height: 6),
                      Text(
                        'Output Path: ${_report!.outputPath}',
                        style: TextStyle(
                          color: theme.textSecondary,
                          fontSize: 13,
                        ),
                      ),
                      const SizedBox(height: 6),
                      Text(
                        'Size: ${_report!.outputSizeBytes} bytes',
                        style: TextStyle(
                          color: theme.textSecondary,
                          fontSize: 13,
                        ),
                      ),
                      if (_report!.manifestPath != null) ...[
                        const SizedBox(height: 6),
                        Text(
                          'Base ROM manifest: ${_report!.manifestPath}',
                          style: TextStyle(
                            color: theme.textSecondary,
                            fontSize: 13,
                          ),
                        ),
                      ],
                    ],
                  ),
                ),
              ],
            ],
          ),
        ),
      ),
    );
  }

  Widget _buildFileSection({
    required String label,
    required String path,
    required VoidCallback onBrowse,
    required ThemeConfig theme,
    required String browseTooltip,
  }) {
    return Column(
      crossAxisAlignment: CrossAxisAlignment.start,
      children: [
        Text(
          label,
          style: TextStyle(
            color: theme.textPrimary,
            fontWeight: FontWeight.bold,
            fontSize: 14,
          ),
        ),
        const SizedBox(height: 8),
        Row(
          children: [
            Expanded(
              child: Container(
                padding: const EdgeInsets.symmetric(
                  horizontal: 14,
                  vertical: 12,
                ),
                decoration: BoxDecoration(
                  color: theme.surface,
                  borderRadius: BorderRadius.circular(theme.borderRadius),
                  border: Border.all(color: Colors.white12),
                ),
                child: Text(
                  path.isEmpty ? '...' : path,
                  style: TextStyle(
                    color:
                        path.isEmpty ? theme.textSecondary : theme.textPrimary,
                    fontSize: 13,
                  ),
                  maxLines: 1,
                  overflow: TextOverflow.ellipsis,
                ),
              ),
            ),
            const SizedBox(width: 10),
            IconButton.filledTonal(
              style: IconButton.styleFrom(
                backgroundColor: theme.surface,
                foregroundColor: theme.textPrimary,
                shape: RoundedRectangleBorder(
                  borderRadius: BorderRadius.circular(theme.borderRadius),
                  side: const BorderSide(color: Colors.white12),
                ),
                padding: const EdgeInsets.all(12),
              ),
              onPressed: onBrowse,
              tooltip: browseTooltip,
              icon: const Icon(Icons.folder_open, size: 20),
            ),
          ],
        ),
      ],
    );
  }
}

// ── Tab 3: Patch Queue ────────────────────────────────────────────────────────

class _PatchQueueTab extends StatefulWidget {
  final ThemeConfig theme;
  final PatcherService? patcherService;

  const _PatchQueueTab({required this.theme, this.patcherService});

  @override
  State<_PatchQueueTab> createState() => _PatchQueueTabState();
}

class _PatchQueueTabState extends State<_PatchQueueTab> {
  late final PatcherService _patcherService;

  String _romPath = '';
  final List<String> _patchPaths = [];
  String _outputPath = '';
  bool _sameFolder = true;
  bool _ignoreChecksum = false;
  bool _overwrite = false;
  bool _isRunning = false;
  String _namingMode = 'suffix';
  PatchChainReport? _report;

  @override
  void initState() {
    super.initState();
    _patcherService = widget.patcherService ?? PatcherService();
  }

  void _updateOutputPath() {
    if (_overwrite || _romPath.isEmpty || !_sameFolder) return;
    final patch = _patchPaths.isEmpty ? '' : _patchPaths.last;
    setState(
      () =>
          _outputPath = PatcherFactory.outputName(_romPath, patch, _namingMode),
    );
  }

  Future<void> _pickRomFile() async {
    final result = await FilePicker.pickFile(type: FileType.any);
    if (result?.path != null) {
      setState(() {
        _romPath = result!.path!;
        _report = null;
      });
      _updateOutputPath();
    }
  }

  Future<void> _addPatches() async {
    final result = await FilePicker.pickFiles(
      type: FileType.custom,
      allowedExtensions: PatcherFactory.supportedExtensions.toList(),
    );
    final paths = result.map((f) => f.path).whereType<String>().toList();
    if (paths.isEmpty) return;
    setState(() {
      _patchPaths.addAll(paths);
      _report = null;
    });
  }

  Future<void> _pickOutputFile() async {
    String? initialDir;
    String? initialName;
    if (_romPath.isNotEmpty) {
      initialDir = p.dirname(_romPath);
      initialName = p.basename(PatcherFactory.outputName(
          _romPath, _patchPaths.isEmpty ? '' : _patchPaths.last, _namingMode));
    }
    final outUri = await FilePicker.saveFile(
      dialogTitle: AppLocalizations.of(context).patcherSelectOutputFile,
      fileName: initialName ?? 'patched_game',
      initialDirectory: initialDir,
      bytes: Uint8List(0),
    );
    final savePath = _pathFromSaveUri(outUri);
    if (savePath != null && savePath.isNotEmpty) {
      setState(() {
        _outputPath = savePath;
        _report = null;
      });
    }
  }

  void _removePatch(int index) {
    setState(() {
      _patchPaths.removeAt(index);
      _report = null;
    });
  }

  void _move(int index, int delta) {
    final target = index + delta;
    if (target < 0 || target >= _patchPaths.length) return;
    setState(() {
      final item = _patchPaths.removeAt(index);
      _patchPaths.insert(target, item);
      _report = null;
    });
  }

  void _handleDroppedFiles(List<String> paths) {
    if (paths.isEmpty) return;
    final patches = <String>[];
    String? rom;
    for (final path in paths) {
      if (PatcherFactory.isSupportedPatch(path)) {
        patches.add(path);
      } else {
        rom ??= path;
      }
    }
    setState(() {
      if (patches.isNotEmpty) _patchPaths.addAll(patches);
      _romPath = rom ?? _romPath;
      _report = null;
    });
    _updateOutputPath();
  }

  Future<void> _applyQueue() async {
    if (_romPath.isEmpty || _patchPaths.isEmpty) return;
    if (!_overwrite && _outputPath.isEmpty) return;

    setState(() {
      _isRunning = true;
      _report = null;
    });

    try {
      final report = await _patcherService.applyPatchChain(
        romPath: _romPath,
        patchPaths: List.unmodifiable(_patchPaths),
        outputPath: _outputPath,
        ignoreChecksum: _ignoreChecksum,
        overwrite: _overwrite,
      );
      if (mounted) {
        setState(() {
          _report = report;
          _isRunning = false;
        });
      }
    } on OpenROMException catch (e) {
      if (mounted) {
        setState(() => _isRunning = false);
        showOpenROMError(context, e.error, details: e.details);
      }
    } catch (e) {
      if (mounted) {
        setState(() => _isRunning = false);
        showOpenROMError(
          context,
          OpenROMError.conversionFailed,
          details: e.toString(),
        );
      }
    }
  }

  @override
  Widget build(BuildContext context) {
    final l10n = AppLocalizations.of(context);
    final theme = widget.theme;
    final canApply = !_isRunning &&
        _romPath.isNotEmpty &&
        _patchPaths.isNotEmpty &&
        (_overwrite || _outputPath.isNotEmpty);

    return DropTarget(
      onDragDone: (details) {
        _handleDroppedFiles(details.files.map((f) => f.path).toList());
      },
      child: Container(
        color: theme.background,
        child: SingleChildScrollView(
          padding: const EdgeInsets.all(28.0),
          child: Center(
            child: Container(
              constraints: const BoxConstraints(maxWidth: 720),
              child: Column(
                crossAxisAlignment: CrossAxisAlignment.start,
                children: [
                  Row(
                    children: [
                      const Text('🧩', style: TextStyle(fontSize: 28)),
                      const SizedBox(width: 12),
                      Text(
                        l10n.patcherQueueTab,
                        style: TextStyle(
                          fontSize: 24,
                          fontWeight: FontWeight.bold,
                          color: theme.textPrimary,
                        ),
                      ),
                    ],
                  ),
                  const SizedBox(height: 24),
                  _fileSection(
                    label: l10n.patcherRomFile,
                    path: _romPath,
                    onBrowse: _pickRomFile,
                    theme: theme,
                  ),
                  if (PatcherFactory.isArchiveRom(_romPath))
                    Padding(
                      padding: const EdgeInsets.only(top: 6),
                      child: Text(
                        l10n.patcherArchiveRom,
                        style: TextStyle(
                          color: theme.textSecondary,
                          fontSize: 13,
                        ),
                      ),
                    ),
                  const SizedBox(height: 20),
                  Row(
                    children: [
                      Text(
                        l10n.patcherPatchFile,
                        style: TextStyle(
                          color: theme.textPrimary,
                          fontWeight: FontWeight.bold,
                          fontSize: 14,
                        ),
                      ),
                      const Spacer(),
                      TextButton.icon(
                        onPressed: _addPatches,
                        icon: const Icon(Icons.add, size: 18),
                        label: Text(l10n.patcherQueueAddPatch),
                      ),
                    ],
                  ),
                  const SizedBox(height: 8),
                  if (_patchPaths.isEmpty)
                    Container(
                      width: double.infinity,
                      padding: const EdgeInsets.all(16),
                      decoration: BoxDecoration(
                        color: theme.surface,
                        borderRadius: BorderRadius.circular(theme.borderRadius),
                        border: Border.all(color: Colors.white12),
                      ),
                      child: Text(
                        l10n.patcherQueueEmpty,
                        style: TextStyle(
                          color: theme.textSecondary,
                          fontSize: 13,
                        ),
                      ),
                    )
                  else
                    ...List.generate(
                      _patchPaths.length,
                      (i) => _patchRow(i, theme, l10n),
                    ),
                  const SizedBox(height: 20),
                  if (!_overwrite) ...[
                    _fileSection(
                      label: l10n.patcherOutputFile,
                      path: _outputPath,
                      onBrowse: _pickOutputFile,
                      theme: theme,
                    ),
                    const SizedBox(height: 6),
                  ],
                  _checkbox(
                    value: _overwrite,
                    title: l10n.patcherQueueOverwrite,
                    theme: theme,
                    onChanged: (val) {
                      setState(() {
                        _overwrite = val;
                        if (_overwrite) _outputPath = '';
                      });
                      if (!_overwrite) _updateOutputPath();
                    },
                  ),
                  _checkbox(
                    value: _sameFolder,
                    title: l10n.patcherSameFolder,
                    theme: theme,
                    onChanged: (val) {
                      setState(() => _sameFolder = val);
                      _updateOutputPath();
                    },
                  ),
                  _OutputNamingSelector(
                    theme: theme,
                    value: _namingMode,
                    onChanged: (mode) {
                      setState(() => _namingMode = mode);
                      _updateOutputPath();
                    },
                  ),
                  const SizedBox(height: 8),
                  _checkbox(
                    value: _ignoreChecksum,
                    title: l10n.patcherIgnoreChecksum,
                    theme: theme,
                    onChanged: (val) => setState(() => _ignoreChecksum = val),
                  ),
                  const SizedBox(height: 24),
                  SizedBox(
                    width: double.infinity,
                    height: 48,
                    child: ElevatedButton(
                      style: ElevatedButton.styleFrom(
                        backgroundColor: theme.accent,
                        disabledBackgroundColor: theme.accent.withValues(
                          alpha: 0.4,
                        ),
                        foregroundColor: Colors.white,
                        shape: RoundedRectangleBorder(
                          borderRadius: BorderRadius.circular(
                            theme.borderRadius,
                          ),
                        ),
                      ),
                      onPressed: canApply ? _applyQueue : null,
                      child: _isRunning
                          ? const SizedBox(
                              width: 24,
                              height: 24,
                              child: CircularProgressIndicator(
                                color: Colors.white,
                                strokeWidth: 2.5,
                              ),
                            )
                          : Text(
                              l10n.patcherQueueApplyButton,
                              style: const TextStyle(
                                fontSize: 16,
                                fontWeight: FontWeight.bold,
                              ),
                            ),
                    ),
                  ),
                  if (_report != null) ...[
                    const SizedBox(height: 28),
                    const Divider(color: Colors.white12),
                    const SizedBox(height: 16),
                    Container(
                      width: double.infinity,
                      padding: const EdgeInsets.all(20),
                      decoration: BoxDecoration(
                        color: theme.surface,
                        borderRadius: BorderRadius.circular(theme.borderRadius),
                        border: Border.all(
                          color: Colors.green.withValues(alpha: 0.5),
                        ),
                      ),
                      child: Column(
                        crossAxisAlignment: CrossAxisAlignment.start,
                        children: [
                          Row(
                            children: [
                              const Icon(
                                Icons.check_circle,
                                color: Colors.greenAccent,
                                size: 24,
                              ),
                              const SizedBox(width: 10),
                              Text(
                                l10n.patcherQueueSuccess(_patchPaths.length),
                                style: const TextStyle(
                                  color: Colors.greenAccent,
                                  fontWeight: FontWeight.bold,
                                  fontSize: 16,
                                ),
                              ),
                            ],
                          ),
                          const SizedBox(height: 12),
                          Text(
                            '${l10n.patcherFormat}: ${_report!.format.toUpperCase()}',
                            style: TextStyle(
                              color: theme.textPrimary,
                              fontWeight: FontWeight.w600,
                              fontSize: 14,
                            ),
                          ),
                          const SizedBox(height: 6),
                          Text(
                            _report!.outputPath,
                            style: TextStyle(
                              color: theme.textSecondary,
                              fontSize: 13,
                            ),
                            maxLines: 1,
                            overflow: TextOverflow.ellipsis,
                          ),
                        ],
                      ),
                    ),
                  ],
                ],
              ),
            ),
          ),
        ),
      ),
    );
  }

  Widget _patchRow(int index, ThemeConfig theme, AppLocalizations l10n) {
    final path = _patchPaths[index];
    final badge = PatcherFactory.formatName(path);
    return Container(
      margin: const EdgeInsets.only(bottom: 8),
      padding: const EdgeInsets.symmetric(horizontal: 12, vertical: 8),
      decoration: BoxDecoration(
        color: theme.surface,
        borderRadius: BorderRadius.circular(theme.borderRadius),
        border: Border.all(color: Colors.white12),
      ),
      child: Row(
        children: [
          Text(
            '${index + 1}.',
            style: TextStyle(
              color: theme.textSecondary,
              fontWeight: FontWeight.bold,
              fontSize: 13,
            ),
          ),
          const SizedBox(width: 10),
          Expanded(
            child: Text(
              p.basename(path),
              style: TextStyle(color: theme.textPrimary, fontSize: 13),
              maxLines: 1,
              overflow: TextOverflow.ellipsis,
            ),
          ),
          if (badge != null) ...[
            const SizedBox(width: 8),
            Container(
              padding: const EdgeInsets.symmetric(horizontal: 8, vertical: 2),
              decoration: BoxDecoration(
                color: theme.accent,
                borderRadius: BorderRadius.circular(10),
              ),
              child: Text(
                badge,
                style: const TextStyle(
                  color: Colors.white,
                  fontWeight: FontWeight.bold,
                  fontSize: 11,
                ),
              ),
            ),
          ],
          IconButton(
            tooltip: l10n.patcherQueueMoveUp,
            onPressed: index == 0 ? null : () => _move(index, -1),
            icon: const Icon(Icons.arrow_upward, size: 18),
          ),
          IconButton(
            tooltip: l10n.patcherQueueMoveDown,
            onPressed:
                index == _patchPaths.length - 1 ? null : () => _move(index, 1),
            icon: const Icon(Icons.arrow_downward, size: 18),
          ),
          IconButton(
            tooltip: l10n.patcherQueueRemove,
            onPressed: () => _removePatch(index),
            icon: const Icon(Icons.close, size: 18),
          ),
        ],
      ),
    );
  }

  Widget _fileSection({
    required String label,
    required String path,
    required VoidCallback onBrowse,
    required ThemeConfig theme,
  }) {
    return Column(
      crossAxisAlignment: CrossAxisAlignment.start,
      children: [
        Text(
          label,
          style: TextStyle(
            color: theme.textPrimary,
            fontWeight: FontWeight.bold,
            fontSize: 14,
          ),
        ),
        const SizedBox(height: 8),
        Row(
          children: [
            Expanded(
              child: Container(
                padding: const EdgeInsets.symmetric(
                  horizontal: 14,
                  vertical: 12,
                ),
                decoration: BoxDecoration(
                  color: theme.surface,
                  borderRadius: BorderRadius.circular(theme.borderRadius),
                  border: Border.all(color: Colors.white12),
                ),
                child: Text(
                  path.isEmpty ? '...' : path,
                  style: TextStyle(
                    color:
                        path.isEmpty ? theme.textSecondary : theme.textPrimary,
                    fontSize: 13,
                  ),
                  maxLines: 1,
                  overflow: TextOverflow.ellipsis,
                ),
              ),
            ),
            const SizedBox(width: 10),
            IconButton.filledTonal(
              style: IconButton.styleFrom(
                backgroundColor: theme.surface,
                foregroundColor: theme.textPrimary,
                shape: RoundedRectangleBorder(
                  borderRadius: BorderRadius.circular(theme.borderRadius),
                  side: const BorderSide(color: Colors.white12),
                ),
                padding: const EdgeInsets.all(12),
              ),
              onPressed: onBrowse,
              tooltip: AppLocalizations.of(context).browse,
              icon: const Icon(Icons.folder_open, size: 20),
            ),
          ],
        ),
      ],
    );
  }

  Widget _checkbox({
    required bool value,
    required String title,
    required ThemeConfig theme,
    required ValueChanged<bool> onChanged,
  }) {
    return Material(
      color: Colors.transparent,
      child: CheckboxListTile(
        value: value,
        contentPadding: EdgeInsets.zero,
        dense: true,
        controlAffinity: ListTileControlAffinity.leading,
        activeColor: theme.accent,
        title: Text(
          title,
          style: TextStyle(color: theme.textPrimary, fontSize: 14),
        ),
        onChanged: (val) => onChanged(val ?? false),
      ),
    );
  }
}

// file_picker 13 returns the chosen destination as a Uri instead of a path
// string. The app writes the output itself, so only the location matters.
String? _pathFromSaveUri(Uri? uri) {
  if (uri == null) return null;
  return uri.isScheme('file') ? uri.toFilePath() : uri.toString();
}

// ── Tab 4: Batch Build ────────────────────────────────────────────────────────

class _BatchBuildTab extends StatefulWidget {
  final ThemeConfig theme;
  final PatchBuilderService? patchBuilderService;

  const _BatchBuildTab({required this.theme, this.patchBuilderService});

  @override
  State<_BatchBuildTab> createState() => _BatchBuildTabState();
}

class _BatchBuildTabState extends State<_BatchBuildTab> {
  late final PatchBuilderService _patchBuilderService;

  String _originalPath = '';
  final List<String> _modifiedPaths = [];
  String _outputDir = '';
  String _selectedFormat = 'xdelta';
  bool _isBuilding = false;
  PatchBatchBuildReport? _report;

  static const _formats = [
    'xdelta',
    'IPS',
    'IPS32',
    'BPS',
    'UPS',
    'EBP',
    'PPF3',
    'APS (GBA)',
    'APS (N64)',
  ];

  @override
  void initState() {
    super.initState();
    _patchBuilderService = widget.patchBuilderService ?? PatchBuilderService();
  }

  Future<void> _pickOriginal() async {
    final result = await FilePicker.pickFile(type: FileType.any);
    if (result?.path != null) {
      setState(() {
        _originalPath = result!.path!;
        _report = null;
      });
    }
  }

  Future<void> _addModified() async {
    final results = await FilePicker.pickFiles(type: FileType.any);
    final paths = results.map((f) => f.path).whereType<String>().toList();
    if (paths.isEmpty) return;
    setState(() {
      _modifiedPaths.addAll(paths);
      _report = null;
    });
  }

  Future<void> _pickOutputDir() async {
    final dir = await FilePicker.getDirectoryPath(
      dialogTitle: 'Select Output Folder',
    );
    if (dir != null && dir.isNotEmpty) {
      setState(() {
        _outputDir = dir;
        _report = null;
      });
    }
  }

  void _removeModified(int index) {
    setState(() {
      _modifiedPaths.removeAt(index);
      _report = null;
    });
  }

  Future<void> _buildBatch() async {
    if (_originalPath.isEmpty || _modifiedPaths.isEmpty || _outputDir.isEmpty) {
      return;
    }
    setState(() {
      _isBuilding = true;
      _report = null;
    });
    try {
      final report = await _patchBuilderService.buildPatchBatch(
        originalPath: _originalPath,
        modifiedPaths: List.unmodifiable(_modifiedPaths),
        outputDir: _outputDir,
        format: _selectedFormat,
      );
      if (mounted) {
        setState(() {
          _report = report;
          _isBuilding = false;
        });
      }
    } on OpenROMException catch (e) {
      if (mounted) {
        setState(() => _isBuilding = false);
        showOpenROMError(context, e.error, details: e.details);
      }
    } catch (e) {
      if (mounted) {
        setState(() => _isBuilding = false);
        showOpenROMError(
          context,
          OpenROMError.conversionFailed,
          details: e.toString(),
        );
      }
    }
  }

  @override
  Widget build(BuildContext context) {
    final l10n = AppLocalizations.of(context);
    final theme = widget.theme;
    final canBuild = !_isBuilding &&
        _originalPath.isNotEmpty &&
        _modifiedPaths.isNotEmpty &&
        _outputDir.isNotEmpty;

    return Container(
      color: theme.background,
      child: SingleChildScrollView(
        padding: const EdgeInsets.all(28.0),
        child: Center(
          child: Container(
            constraints: const BoxConstraints(maxWidth: 720),
            child: Column(
              crossAxisAlignment: CrossAxisAlignment.start,
              children: [
                Row(
                  children: [
                    const Text('🗂️', style: TextStyle(fontSize: 28)),
                    const SizedBox(width: 12),
                    Text(
                      l10n.patcherBatchBuild,
                      style: TextStyle(
                        fontSize: 24,
                        fontWeight: FontWeight.bold,
                        color: theme.textPrimary,
                      ),
                    ),
                  ],
                ),
                const SizedBox(height: 6),
                Text(
                  l10n.patcherBatchHint,
                  style: TextStyle(color: theme.textSecondary, fontSize: 13),
                ),
                const SizedBox(height: 24),
                _BatchPathField(
                  label: l10n.patcherRomFile,
                  path: _originalPath,
                  onBrowse: _pickOriginal,
                  theme: theme,
                  browseTooltip: l10n.browse,
                ),
                const SizedBox(height: 20),
                Row(
                  children: [
                    Text(
                      l10n.patcherBatchModified,
                      style: TextStyle(
                        color: theme.textPrimary,
                        fontWeight: FontWeight.bold,
                        fontSize: 14,
                      ),
                    ),
                    const Spacer(),
                    TextButton.icon(
                      onPressed: _addModified,
                      icon: const Icon(Icons.add, size: 18),
                      label: Text(l10n.patcherBatchAddFiles),
                    ),
                  ],
                ),
                if (_modifiedPaths.isEmpty)
                  Container(
                    width: double.infinity,
                    padding: const EdgeInsets.all(16),
                    decoration: BoxDecoration(
                      color: theme.surface,
                      borderRadius: BorderRadius.circular(theme.borderRadius),
                      border: Border.all(color: Colors.white12),
                    ),
                    child: Text(
                      l10n.patcherBatchEmpty,
                      style: TextStyle(
                        color: theme.textSecondary,
                        fontSize: 13,
                      ),
                    ),
                  )
                else
                  ...List.generate(_modifiedPaths.length, (index) {
                    final path = _modifiedPaths[index];
                    return Container(
                      margin: const EdgeInsets.only(bottom: 8),
                      padding: const EdgeInsets.symmetric(
                        horizontal: 12,
                        vertical: 8,
                      ),
                      decoration: BoxDecoration(
                        color: theme.surface,
                        borderRadius: BorderRadius.circular(theme.borderRadius),
                        border: Border.all(color: Colors.white12),
                      ),
                      child: Row(
                        children: [
                          Expanded(
                            child: Text(
                              p.basename(path),
                              style: TextStyle(
                                color: theme.textPrimary,
                                fontSize: 13,
                              ),
                              maxLines: 1,
                              overflow: TextOverflow.ellipsis,
                            ),
                          ),
                          IconButton(
                            onPressed: () => _removeModified(index),
                            icon: const Icon(Icons.close, size: 18),
                            color: theme.textSecondary,
                          ),
                        ],
                      ),
                    );
                  }),
                const SizedBox(height: 20),
                _BatchPathField(
                  label: l10n.patcherBatchOutputDir,
                  path: _outputDir,
                  onBrowse: _pickOutputDir,
                  theme: theme,
                  browseTooltip: l10n.browse,
                ),
                const SizedBox(height: 20),
                Text(
                  l10n.patcherFormat,
                  style: TextStyle(
                    color: theme.textPrimary,
                    fontWeight: FontWeight.bold,
                    fontSize: 14,
                  ),
                ),
                const SizedBox(height: 8),
                Container(
                  padding: const EdgeInsets.symmetric(horizontal: 14),
                  decoration: BoxDecoration(
                    color: theme.surface,
                    borderRadius: BorderRadius.circular(theme.borderRadius),
                    border: Border.all(color: Colors.white12),
                  ),
                  child: DropdownButtonHideUnderline(
                    child: DropdownButton<String>(
                      value: _selectedFormat,
                      isExpanded: true,
                      dropdownColor: theme.surface,
                      style: TextStyle(
                        color: theme.textPrimary,
                        fontSize: 14,
                      ),
                      items: _formats
                          .map((f) => DropdownMenuItem<String>(
                              value: f, child: Text(f)))
                          .toList(),
                      onChanged: (val) {
                        if (val != null) setState(() => _selectedFormat = val);
                      },
                    ),
                  ),
                ),
                const SizedBox(height: 28),
                SizedBox(
                  width: double.infinity,
                  height: 48,
                  child: ElevatedButton(
                    style: ElevatedButton.styleFrom(
                      backgroundColor: theme.accent,
                      disabledBackgroundColor:
                          theme.accent.withValues(alpha: 0.4),
                      foregroundColor: Colors.white,
                      shape: RoundedRectangleBorder(
                        borderRadius: BorderRadius.circular(theme.borderRadius),
                      ),
                    ),
                    onPressed: canBuild ? _buildBatch : null,
                    child: _isBuilding
                        ? const SizedBox(
                            width: 24,
                            height: 24,
                            child: CircularProgressIndicator(
                              color: Colors.white,
                              strokeWidth: 2.5,
                            ),
                          )
                        : Text(
                            l10n.patcherBatchRun,
                            style: const TextStyle(
                              fontSize: 16,
                              fontWeight: FontWeight.bold,
                            ),
                          ),
                  ),
                ),
                if (_report != null) ...[
                  const SizedBox(height: 28),
                  const Divider(color: Colors.white12),
                  const SizedBox(height: 16),
                  Container(
                    width: double.infinity,
                    padding: const EdgeInsets.all(20),
                    decoration: BoxDecoration(
                      color: theme.surface,
                      borderRadius: BorderRadius.circular(theme.borderRadius),
                      border: Border.all(
                        color: Colors.green.withValues(alpha: 0.5),
                      ),
                    ),
                    child: Column(
                      crossAxisAlignment: CrossAxisAlignment.start,
                      children: [
                        Text(
                          l10n.patcherBatchResults,
                          style: const TextStyle(
                            color: Colors.greenAccent,
                            fontWeight: FontWeight.bold,
                            fontSize: 16,
                          ),
                        ),
                        const SizedBox(height: 8),
                        Text(
                          l10n.patcherBatchSummary(
                            _report!.built,
                            _report!.failed,
                          ),
                          style: TextStyle(
                            color: theme.textPrimary,
                            fontWeight: FontWeight.w600,
                            fontSize: 14,
                          ),
                        ),
                        const SizedBox(height: 12),
                        ..._report!.items.map((item) {
                          final detail = item.success
                              ? item.report?.outputPath ?? ''
                              : item.error;
                          return Padding(
                            padding: const EdgeInsets.only(top: 6),
                            child: Row(
                              crossAxisAlignment: CrossAxisAlignment.start,
                              children: [
                                Icon(
                                  item.success
                                      ? Icons.check_circle
                                      : Icons.error_outline,
                                  color: item.success
                                      ? Colors.greenAccent
                                      : Colors.redAccent,
                                  size: 18,
                                ),
                                const SizedBox(width: 8),
                                Expanded(
                                  child: Text(
                                    '${p.basename(item.modifiedPath)} — $detail',
                                    style: TextStyle(
                                      color: theme.textSecondary,
                                      fontSize: 13,
                                    ),
                                  ),
                                ),
                              ],
                            ),
                          );
                        }),
                      ],
                    ),
                  ),
                ],
              ],
            ),
          ),
        ),
      ),
    );
  }
}

class _BatchPathField extends StatelessWidget {
  final String label;
  final String path;
  final VoidCallback onBrowse;
  final ThemeConfig theme;
  final String browseTooltip;

  const _BatchPathField({
    required this.label,
    required this.path,
    required this.onBrowse,
    required this.theme,
    required this.browseTooltip,
  });

  @override
  Widget build(BuildContext context) {
    return Column(
      crossAxisAlignment: CrossAxisAlignment.start,
      children: [
        Text(
          label,
          style: TextStyle(
            color: theme.textPrimary,
            fontWeight: FontWeight.bold,
            fontSize: 14,
          ),
        ),
        const SizedBox(height: 8),
        Row(
          children: [
            Expanded(
              child: Container(
                padding: const EdgeInsets.symmetric(
                  horizontal: 14,
                  vertical: 12,
                ),
                decoration: BoxDecoration(
                  color: theme.surface,
                  borderRadius: BorderRadius.circular(theme.borderRadius),
                  border: Border.all(color: Colors.white12),
                ),
                child: Text(
                  path.isEmpty ? '...' : path,
                  style: TextStyle(
                    color:
                        path.isEmpty ? theme.textSecondary : theme.textPrimary,
                    fontSize: 13,
                  ),
                  maxLines: 1,
                  overflow: TextOverflow.ellipsis,
                ),
              ),
            ),
            const SizedBox(width: 10),
            IconButton.filledTonal(
              style: IconButton.styleFrom(
                backgroundColor: theme.surface,
                foregroundColor: theme.textPrimary,
                shape: RoundedRectangleBorder(
                  borderRadius: BorderRadius.circular(theme.borderRadius),
                  side: const BorderSide(color: Colors.white12),
                ),
                padding: const EdgeInsets.all(12),
              ),
              onPressed: onBrowse,
              tooltip: browseTooltip,
              icon: const Icon(Icons.folder_open, size: 20),
            ),
          ],
        ),
      ],
    );
  }
}

/// Dropdown that selects how a patched ROM is named.
class _OutputNamingSelector extends StatelessWidget {
  final ThemeConfig theme;
  final String value;
  final ValueChanged<String> onChanged;

  const _OutputNamingSelector({
    required this.theme,
    required this.value,
    required this.onChanged,
  });

  @override
  Widget build(BuildContext context) {
    final l10n = AppLocalizations.of(context);
    final labels = <String, String>{
      'suffix': l10n.patcherNamingSuffix,
      'patched': l10n.patcherNamingPatched,
      'patch': l10n.patcherNamingPatch,
    };
    return Column(
      crossAxisAlignment: CrossAxisAlignment.start,
      children: [
        Text(
          l10n.patcherOutputNaming,
          style: TextStyle(
            color: theme.textPrimary,
            fontWeight: FontWeight.bold,
            fontSize: 14,
          ),
        ),
        const SizedBox(height: 8),
        Container(
          padding: const EdgeInsets.symmetric(horizontal: 14),
          decoration: BoxDecoration(
            color: theme.surface,
            borderRadius: BorderRadius.circular(theme.borderRadius),
            border: Border.all(color: Colors.white12),
          ),
          child: DropdownButtonHideUnderline(
            child: DropdownButton<String>(
              value: value,
              isExpanded: true,
              dropdownColor: theme.surface,
              style: TextStyle(color: theme.textPrimary, fontSize: 14),
              items: PatcherFactory.outputNamingModes
                  .map(
                    (mode) => DropdownMenuItem<String>(
                      value: mode,
                      child: Text(labels[mode] ?? mode),
                    ),
                  )
                  .toList(),
              onChanged: (next) {
                if (next != null) onChanged(next);
              },
            ),
          ),
        ),
      ],
    );
  }
}
