// OpenROM — Universal ROM Compression Suite
// M5 Dev | GPL v3

import 'dart:typed_data';

import 'package:file_picker/file_picker.dart';
import 'package:flutter/material.dart';
import 'package:gui/core/core.dart';
import 'package:path/path.dart' as p;

import '../l10n/app_localizations.dart';
import '../models/theme_config.dart';
import '../services/plugin_service.dart';

/// Renders a V3 plugin's declarative `ui` descriptor and dispatches the
/// selected action through the C ABI.
class PluginActionPanel extends StatefulWidget {
  final PluginManifest plugin;
  final ThemeConfig theme;
  final PluginService service;

  const PluginActionPanel({
    super.key,
    required this.plugin,
    required this.theme,
    required this.service,
  });

  @override
  State<PluginActionPanel> createState() => _PluginActionPanelState();
}

class _PluginActionPanelState extends State<PluginActionPanel> {
  final Map<String, dynamic> _values = {};
  final Map<String, TextEditingController> _controllers = {};
  final List<String> _logs = [];
  String? _error;
  String? _outputPath;
  double _progress = 0;
  bool _running = false;

  AppLocalizations get _l10n => AppLocalizations.of(context);

  @override
  void initState() {
    super.initState();
    final ui = widget.plugin.ui;
    if (ui == null) return;
    for (final tab in ui.tabs) {
      for (final section in tab.sections) {
        for (final element in section.elements) {
          if (element.id.isEmpty) continue;
          switch (element.type) {
            case 'checkbox':
              _values[element.id] = element.defaultBool;
              break;
            case 'dropdown':
              _values[element.id] = element.defaultValue.isNotEmpty
                  ? element.defaultValue
                  : (element.options.isNotEmpty
                      ? element.options.first.value
                      : '');
              break;
            case 'textField':
              _values[element.id] = element.defaultValue;
              _controllers[element.id] =
                  TextEditingController(text: element.defaultValue);
              break;
            default:
              _values[element.id] = '';
          }
        }
      }
    }
  }

  @override
  void dispose() {
    for (final controller in _controllers.values) {
      controller.dispose();
    }
    super.dispose();
  }

  bool get _isScriptPlugin => widget.plugin.executions.any(
        (execution) => execution.kind != PluginExecutionKind.process,
      );

  @override
  Widget build(BuildContext context) {
    final theme = widget.theme;
    final ui = widget.plugin.ui;
    return Dialog(
      backgroundColor: theme.surface,
      shape: RoundedRectangleBorder(
        borderRadius: BorderRadius.circular(theme.borderRadius),
        side: BorderSide(color: theme.border),
      ),
      child: ConstrainedBox(
        constraints: const BoxConstraints(maxWidth: 780, maxHeight: 820),
        child: Column(
          mainAxisSize: MainAxisSize.min,
          children: [
            _buildHeader(theme),
            const Divider(height: 1),
            Flexible(
              child: ui == null || ui.tabs.isEmpty
                  ? _buildActionList(theme)
                  : DefaultTabController(
                      length: ui.tabs.length,
                      child: Column(
                        children: [
                          TabBar(
                            isScrollable: true,
                            indicatorColor: theme.accent,
                            labelColor: theme.accent,
                            unselectedLabelColor: theme.textSecondary,
                            tabs: [
                              for (final tab in ui.tabs) Tab(text: tab.label),
                            ],
                          ),
                          Flexible(
                            child: TabBarView(
                              children: [
                                for (final tab in ui.tabs)
                                  _buildTab(tab, theme),
                              ],
                            ),
                          ),
                        ],
                      ),
                    ),
            ),
            if (widget.plugin.hasExecution && widget.plugin.actions.isEmpty)
              Padding(
                padding: const EdgeInsets.fromLTRB(20, 0, 20, 12),
                child: _buildActionButton(
                  theme,
                  actionId: 'default',
                  label: _l10n.pluginUiRun,
                  primary: true,
                ),
              ),
            if (_running || _logs.isNotEmpty || _error != null)
              _buildOutput(theme),
          ],
        ),
      ),
    );
  }

  Widget _buildHeader(ThemeConfig theme) {
    final verified = widget.plugin.publisher.verified;
    final trustColor = verified
        ? Colors.greenAccent
        : (_isScriptPlugin ? Colors.orangeAccent : theme.textSecondary);
    final trustLabel = verified
        ? _l10n.pluginTrustVerified
        : (_isScriptPlugin
            ? _l10n.pluginTrustScript
            : _l10n.pluginTrustUnverified);

    return Padding(
      padding: const EdgeInsets.fromLTRB(20, 16, 12, 12),
      child: Row(
        crossAxisAlignment: CrossAxisAlignment.start,
        children: [
          Expanded(
            child: Column(
              crossAxisAlignment: CrossAxisAlignment.start,
              children: [
                Text(
                  widget.plugin.ui?.title.isNotEmpty == true
                      ? widget.plugin.ui!.title
                      : widget.plugin.name,
                  style: TextStyle(
                    color: theme.textPrimary,
                    fontSize: 20,
                    fontWeight: FontWeight.bold,
                  ),
                ),
                if (widget.plugin.description.isNotEmpty) ...[
                  const SizedBox(height: 4),
                  Text(
                    widget.plugin.description,
                    style: TextStyle(color: theme.textSecondary, fontSize: 13),
                  ),
                ],
                const SizedBox(height: 8),
                Container(
                  padding:
                      const EdgeInsets.symmetric(horizontal: 8, vertical: 4),
                  decoration: BoxDecoration(
                    color: trustColor.withValues(alpha: 0.14),
                    borderRadius: BorderRadius.circular(6),
                    border:
                        Border.all(color: trustColor.withValues(alpha: 0.5)),
                  ),
                  child: Row(
                    mainAxisSize: MainAxisSize.min,
                    children: [
                      Icon(
                        verified ? Icons.verified : Icons.shield_outlined,
                        size: 14,
                        color: trustColor,
                      ),
                      const SizedBox(width: 5),
                      Text(
                        trustLabel,
                        style: TextStyle(
                          color: trustColor,
                          fontSize: 11,
                          fontWeight: FontWeight.w600,
                        ),
                      ),
                    ],
                  ),
                ),
              ],
            ),
          ),
          IconButton(
            tooltip: _l10n.closeButton,
            onPressed: () => Navigator.of(context).pop(),
            icon: Icon(Icons.close, color: theme.textSecondary),
          ),
        ],
      ),
    );
  }

  Widget _buildActionList(ThemeConfig theme) {
    final actions = widget.plugin.actions;
    return ListView(
      padding: const EdgeInsets.all(20),
      children: [
        Text(
          _l10n.pluginUiDescription,
          style: TextStyle(color: theme.textSecondary, fontSize: 13),
        ),
        const SizedBox(height: 16),
        if (actions.isEmpty && widget.plugin.hasExecution)
          _buildActionButton(
            theme,
            actionId: 'default',
            label: _l10n.pluginUiRun,
            primary: true,
          )
        else if (actions.isEmpty)
          Text(
            _l10n.pluginUiNoUi,
            style: TextStyle(color: theme.textSecondary, fontSize: 13),
          )
        else
          for (final action in actions) ...[
            _buildActionButton(
              theme,
              actionId: action.id,
              label: action.label.isEmpty ? action.id : action.label,
              description: action.description,
            ),
            const SizedBox(height: 10),
          ],
      ],
    );
  }

  Widget _buildTab(PluginUiTab tab, ThemeConfig theme) {
    return ListView(
      padding: const EdgeInsets.all(20),
      children: [
        if (tab.description.isNotEmpty) ...[
          Text(
            tab.description,
            style: TextStyle(color: theme.textSecondary, fontSize: 13),
          ),
          const SizedBox(height: 14),
        ],
        for (final section in tab.sections) ...[
          if (section.title.isNotEmpty)
            Text(
              section.title,
              style: TextStyle(
                color: theme.textPrimary,
                fontSize: 15,
                fontWeight: FontWeight.bold,
              ),
            ),
          if (section.description.isNotEmpty)
            Padding(
              padding: const EdgeInsets.only(top: 3),
              child: Text(
                section.description,
                style: TextStyle(color: theme.textSecondary, fontSize: 12),
              ),
            ),
          const SizedBox(height: 10),
          for (final element in section.elements) ...[
            _buildElement(element, theme),
            const SizedBox(height: 12),
          ],
          const SizedBox(height: 6),
        ],
      ],
    );
  }

  Widget _buildElement(PluginUiElement element, ThemeConfig theme) {
    switch (element.type) {
      case 'note':
        return Text(
          element.text,
          style: TextStyle(color: theme.textSecondary, fontSize: 12),
        );
      case 'filePicker':
        return _buildPathField(
          element,
          theme,
          icon: Icons.insert_drive_file_outlined,
          pickLabel: element.multiple
              ? _l10n.pluginUiSelectFiles
              : (element.mode == 'save'
                  ? _l10n.pluginUiSaveFile
                  : _l10n.pluginUiSelectFile),
          onPick: () => _pickFile(element),
        );
      case 'folderPicker':
        return _buildPathField(
          element,
          theme,
          icon: Icons.folder_outlined,
          pickLabel: _l10n.pluginUiSelectFolder,
          onPick: () => _pickFolder(element),
        );
      case 'dropdown':
        final value = _values[element.id] as String? ?? '';
        return DropdownButtonFormField<String>(
          initialValue:
              element.options.any((o) => o.value == value) ? value : null,
          decoration: _decoration(element, theme),
          dropdownColor: theme.surface,
          style: TextStyle(color: theme.textPrimary, fontSize: 13),
          hint: Text(
            _l10n.pluginUiChooseOption,
            style: TextStyle(color: theme.textSecondary),
          ),
          items: [
            for (final option in element.options)
              DropdownMenuItem(
                value: option.value,
                child: Text(option.label),
              ),
          ],
          onChanged: (selected) {
            if (selected != null) _values[element.id] = selected;
          },
        );
      case 'checkbox':
        return CheckboxListTile(
          contentPadding: EdgeInsets.zero,
          value: _values[element.id] as bool? ?? false,
          activeColor: theme.accent,
          title: Text(
            element.label,
            style: TextStyle(color: theme.textPrimary, fontSize: 13),
          ),
          subtitle: element.description.isEmpty
              ? null
              : Text(
                  element.description,
                  style: TextStyle(color: theme.textSecondary, fontSize: 12),
                ),
          onChanged: (value) => _values[element.id] = value ?? false,
        );
      case 'textField':
        final controller = _controllers.putIfAbsent(
          element.id,
          () => TextEditingController(text: element.defaultValue),
        );
        return TextField(
          controller: controller,
          style: TextStyle(color: theme.textPrimary, fontSize: 13),
          decoration: _decoration(element, theme).copyWith(
            hintText: element.placeholder,
            hintStyle: TextStyle(color: theme.textSecondary),
          ),
          onChanged: (value) => _values[element.id] = value,
        );
      case 'button':
        return _buildActionButton(
          theme,
          actionId: element.action,
          label: element.label,
          description: element.description,
          primary: element.primary,
        );
      default:
        return Text(
          _l10n.pluginUiUnsupported(element.type),
          style: const TextStyle(color: Colors.orangeAccent, fontSize: 12),
        );
    }
  }

  InputDecoration _decoration(PluginUiElement element, ThemeConfig theme) {
    return InputDecoration(
      labelText: element.required ? '${element.label} *' : element.label,
      helperText: element.description.isEmpty ? null : element.description,
      helperStyle: TextStyle(color: theme.textSecondary, fontSize: 11),
      labelStyle: TextStyle(color: theme.textSecondary),
      enabledBorder: OutlineInputBorder(
        borderRadius: BorderRadius.circular(theme.borderRadius),
        borderSide: BorderSide(color: theme.border),
      ),
      focusedBorder: OutlineInputBorder(
        borderRadius: BorderRadius.circular(theme.borderRadius),
        borderSide: BorderSide(color: theme.accent),
      ),
      filled: true,
      fillColor: theme.cardBg,
    );
  }

  Widget _buildPathField(
    PluginUiElement element,
    ThemeConfig theme, {
    required IconData icon,
    required String pickLabel,
    required Future<void> Function() onPick,
  }) {
    final value = _values[element.id] as String? ?? '';
    return Row(
      children: [
        Expanded(
          child: TextFormField(
            key: ValueKey('${element.id}:$value'),
            initialValue: value,
            readOnly: true,
            style: TextStyle(color: theme.textPrimary, fontSize: 12),
            decoration: _decoration(element, theme).copyWith(
              hintText: pickLabel,
              hintStyle: TextStyle(color: theme.textSecondary),
            ),
          ),
        ),
        const SizedBox(width: 8),
        OutlinedButton.icon(
          onPressed: _running ? null : onPick,
          icon: Icon(icon, size: 16),
          label: Text(pickLabel),
          style: OutlinedButton.styleFrom(
            foregroundColor: theme.accent,
            side: BorderSide(color: theme.accent),
          ),
        ),
      ],
    );
  }

  Widget _buildActionButton(
    ThemeConfig theme, {
    required String actionId,
    required String label,
    String description = '',
    bool primary = false,
  }) {
    return Column(
      crossAxisAlignment: CrossAxisAlignment.start,
      children: [
        if (description.isNotEmpty)
          Padding(
            padding: const EdgeInsets.only(bottom: 6),
            child: Text(
              description,
              style: TextStyle(color: theme.textSecondary, fontSize: 12),
            ),
          ),
        SizedBox(
          width: double.infinity,
          child: ElevatedButton.icon(
            onPressed: _running ? null : () => _run(actionId),
            icon: const Icon(Icons.play_arrow, size: 18),
            label: Text(label),
            style: ElevatedButton.styleFrom(
              backgroundColor: primary ? theme.accent : theme.cardBg,
              foregroundColor: primary ? Colors.black : theme.textPrimary,
              side: primary ? null : BorderSide(color: theme.border),
              minimumSize: const Size(0, 46),
              shape: RoundedRectangleBorder(
                borderRadius: BorderRadius.circular(theme.borderRadius),
              ),
            ),
          ),
        ),
      ],
    );
  }

  Widget _buildOutput(ThemeConfig theme) {
    return Container(
      constraints: const BoxConstraints(maxHeight: 180),
      width: double.infinity,
      padding: const EdgeInsets.fromLTRB(20, 10, 20, 12),
      decoration: BoxDecoration(
        color: theme.terminalBg,
        border: Border(top: BorderSide(color: theme.border)),
      ),
      child: Column(
        crossAxisAlignment: CrossAxisAlignment.start,
        children: [
          Row(
            children: [
              Text(
                _l10n.pluginUiLog,
                style: TextStyle(
                  color: theme.terminalText,
                  fontSize: 11,
                  fontWeight: FontWeight.bold,
                ),
              ),
              const Spacer(),
              if (_running)
                Text(
                  '${_progress.toStringAsFixed(0)}%',
                  style: TextStyle(color: theme.terminalText, fontSize: 11),
                ),
            ],
          ),
          if (_running)
            LinearProgressIndicator(
              value: _progress <= 0 ? null : _progress / 100.0,
              backgroundColor: theme.terminalBg,
              color: theme.accent,
              minHeight: 2,
            ),
          if (_outputPath != null && _outputPath!.isNotEmpty)
            Padding(
              padding: const EdgeInsets.only(top: 4),
              child: Text(
                _outputPath!,
                style: TextStyle(color: theme.terminalText, fontSize: 11),
              ),
            ),
          Expanded(
            child: ListView(
              padding: const EdgeInsets.only(top: 6),
              children: [
                if (_error != null)
                  Text(
                    _error!,
                    style:
                        const TextStyle(color: Colors.redAccent, fontSize: 11),
                  ),
                for (final line in _logs)
                  Text(
                    line,
                    style: TextStyle(color: theme.terminalText, fontSize: 11),
                  ),
              ],
            ),
          ),
        ],
      ),
    );
  }

  Future<void> _pickFile(PluginUiElement element) async {
    final extensions = element.extensions
        .map((extension) => extension.replaceFirst('.', ''))
        .where((extension) => extension.isNotEmpty)
        .toList();
    final type = extensions.isEmpty ? FileType.any : FileType.custom;

    if (element.multiple) {
      final result = await FilePicker.pickFiles(
        type: type,
        allowedExtensions: extensions.isEmpty ? null : extensions,
      );
      final paths =
          result.map((file) => file.path).whereType<String>().toList();
      if (paths.isNotEmpty) {
        setState(() => _values[element.id] = paths);
      }
      return;
    }

    if (element.mode == 'save') {
      final uri = await FilePicker.saveFile(
        dialogTitle: element.label,
        fileName: p.basename(element.label),
        bytes: Uint8List(0),
      );
      if (uri != null) {
        final path = uri.isScheme('file') ? uri.toFilePath() : uri.toString();
        setState(() => _values[element.id] = path);
      }
      return;
    }

    final result = await FilePicker.pickFile(
      type: type,
      allowedExtensions: extensions.isEmpty ? null : extensions,
    );
    if (result?.path != null) {
      setState(() => _values[element.id] = result!.path!);
    }
  }

  Future<void> _pickFolder(PluginUiElement element) async {
    final path = await FilePicker.getDirectoryPath();
    if (path != null && path.isNotEmpty) {
      setState(() => _values[element.id] = path);
    }
  }

  String? _validateRequired() {
    final ui = widget.plugin.ui;
    if (ui == null) return null;
    for (final tab in ui.tabs) {
      for (final section in tab.sections) {
        for (final element in section.elements) {
          if (!element.required ||
              element.type == 'button' ||
              element.type == 'note') {
            continue;
          }
          final value = _values[element.id];
          if (value == null ||
              (value is String && value.trim().isEmpty) ||
              (value is List && value.isEmpty)) {
            return _l10n.pluginUiRequiredFields;
          }
        }
      }
    }
    return null;
  }

  Future<void> _run(String actionId) async {
    if (_running) return;
    final validationError = _validateRequired();
    if (validationError != null) {
      setState(() => _error = validationError);
      return;
    }

    final outputDir = _firstFolderValue();
    setState(() {
      _running = true;
      _error = null;
      _outputPath = null;
      _progress = 0;
      _logs.clear();
    });

    try {
      final result = await widget.service.runPluginAction(
        pluginId: widget.plugin.id,
        actionId: actionId,
        fields: Map<String, dynamic>.from(_values),
        outputDir: outputDir,
        onProgress: (percent) {
          if (mounted) setState(() => _progress = percent);
        },
        onLog: (line) {
          if (mounted) setState(() => _logs.add(line));
        },
      );
      if (!mounted) return;
      setState(() {
        _running = false;
        _progress = 100;
        _outputPath = result['output_path']?.toString();
      });
    } catch (error) {
      if (!mounted) return;
      setState(() {
        _running = false;
        _error = _l10n.pluginRunFailed(error.toString());
      });
    }
  }

  String _firstFolderValue() {
    final ui = widget.plugin.ui;
    if (ui == null) return '';
    for (final tab in ui.tabs) {
      for (final section in tab.sections) {
        for (final element in section.elements) {
          if (element.type == 'folderPicker') {
            final value = _values[element.id];
            if (value is String && value.isNotEmpty) return value;
          }
        }
      }
    }
    return '';
  }
}
