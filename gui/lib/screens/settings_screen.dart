// OpenROM — Universal ROM Compression Suite
// M5 Dev | GPL v3

import 'dart:io';
import 'dart:typed_data';

import 'package:file_picker/file_picker.dart';
import 'package:flutter/material.dart';
import 'package:gui/core/core.dart';
import 'package:shared_preferences/shared_preferences.dart';
import 'package:url_launcher/url_launcher.dart';

import '../l10n/app_localizations.dart';
import "../utils/app_version.dart";
import '../models/theme_config.dart';
import '../providers/locale_provider.dart';
import '../services/theme_service.dart';
import '../services/update_service.dart';

class SettingsScreen extends StatefulWidget {
  final ThemeConfig theme;
  final ThemeService themeService;
  final LocaleProvider localeProvider;
  final Function(
    String format,
    String compression,
    bool verify,
    bool deleteSource,
    String outputDir,
    bool sameFolder,
    String audioCodec,
    bool simdMode,
  ) onSettingsChanged;

  const SettingsScreen({
    super.key,
    required this.theme,
    required this.themeService,
    required this.localeProvider,
    required this.onSettingsChanged,
  });

  @override
  State<SettingsScreen> createState() => _SettingsScreenState();
}

class _SettingsScreenState extends State<SettingsScreen> {
  String _selectedFormat = 'CHD';
  String _selectedCompression = 'Normal';
  String _selectedAudioCodec = 'flac';
  bool _verifyAfterConversion = false;
  bool _deleteSourceAfterConversion = false;
  bool _simdMode = false;
  bool _sameFolderAsSource = true;
  String _outputDestination = '';

  // Online Features State
  bool _autoUpdateEnabled = false;
  String _currentVersion = 'unknown';
  String _updateStatus =
      ''; // '', 'checking', 'up_to_date', 'available', 'error'
  String _latestVersion = '';
  String _releaseUrl = '';

  bool _raEnabled = false;
  String _raUsername = '';
  String _raApiKey = '';
  bool _obscureApiKey = true;

  bool _hasheousEnabled = false;

  late TextEditingController _raUsernameController;
  late TextEditingController _raApiKeyController;

  final List<String> _formats = ['CHD', 'CSO', 'CISO', 'ECM', 'RVZ', 'XISO'];
  final List<String> _compressionLevels = ['Normal', 'High', 'Max'];

  @override
  void initState() {
    super.initState();
    _raUsernameController = TextEditingController();
    _raApiKeyController = TextEditingController();
    _loadSettings();
  }

  @override
  void dispose() {
    _raUsernameController.dispose();
    _raApiKeyController.dispose();
    super.dispose();
  }

  Future<void> _importSkinBundle() async {
    final l10n = AppLocalizations.of(context);
    final picked = await FilePicker.pickFile(
      type: FileType.custom,
      allowedExtensions: const ['orskin'],
      dialogTitle: l10n.themeImportSkinBundle,
    );
    final path = picked?.path;
    if (path == null) return;

    final result = await widget.themeService.importSkin(File(path));
    if (!mounted) return;
    ScaffoldMessenger.of(context).showSnackBar(
      SnackBar(
        content: Text(
          result.isOk
              ? l10n.themeImported(result.value!.name)
              : l10n.themeImportFailed('${result.error}'),
        ),
      ),
    );
  }

  Future<void> _exportCurrentSkin() async {
    final l10n = AppLocalizations.of(context);
    final theme = widget.themeService.currentTheme;
    final suggested =
        '${theme.name.replaceAll(RegExp(r'[^A-Za-z0-9]+'), '-')}.orskin';
    final outUri = await FilePicker.saveFile(
      dialogTitle: l10n.themeExportSkinBundle,
      fileName: suggested,
      bytes: Uint8List(0),
    );
    final out = _pathFromSaveUri(outUri);
    if (out == null) return;

    // exportSkin resolves wallpaper/dropzone/font from the theme's own paths.
    final result = widget.themeService.exportSkin(
      theme: theme,
      outputPath: File(out),
    );
    if (!mounted) return;
    ScaffoldMessenger.of(context).showSnackBar(
      SnackBar(
        content: Text(
          result.isOk
              ? l10n.themeExported(result.value!.path)
              : l10n.themeExportFailed('${result.error}'),
        ),
      ),
    );
  }

  // file_picker 13 returns the chosen destination as a Uri instead of a path
  // string. exportSkin writes the bundle itself, so only the location matters.
  String? _pathFromSaveUri(Uri? uri) {
    if (uri == null) return null;
    return uri.isScheme('file') ? uri.toFilePath() : uri.toString();
  }

  Future<void> _loadSettings() async {
    final prefs = await SharedPreferences.getInstance();
    setState(() {
      _selectedFormat = prefs.getString('default_format') ?? 'CHD';
      _selectedCompression = prefs.getString('default_compression') ?? 'Normal';
      _selectedAudioCodec = prefs.getString('cd_audio_codec') ?? 'flac';
      _verifyAfterConversion = prefs.getBool('verify_conversion') ?? false;
      _deleteSourceAfterConversion =
          prefs.getBool('delete_source_conversion') ?? false;
      _simdMode = prefs.getBool('simd_mode') ?? false;
      _sameFolderAsSource = prefs.getBool('same_folder') ?? true;
      _outputDestination = prefs.getString('output_dir') ?? '';

      _autoUpdateEnabled =
          prefs.getBool(OnlinePrefs.autoUpdateEnabled) ?? false;
      _currentVersion = AppVersion.current;

      _raEnabled = prefs.getBool(OnlinePrefs.raEnabled) ?? false;
      _raUsername = prefs.getString(OnlinePrefs.raUsername) ?? '';
      _raApiKey = prefs.getString(OnlinePrefs.raApiKey) ?? '';

      _hasheousEnabled = prefs.getBool(OnlinePrefs.hasheousEnabled) ?? false;

      _raUsernameController.text = _raUsername;
      _raApiKeyController.text = _raApiKey;
    });
    _notifyParent();
  }

  Future<void> _saveSettings() async {
    final prefs = await SharedPreferences.getInstance();
    await prefs.setString('default_format', _selectedFormat);
    await prefs.setString('default_compression', _selectedCompression);
    await prefs.setString('cd_audio_codec', _selectedAudioCodec);
    await prefs.setBool('verify_conversion', _verifyAfterConversion);
    await prefs.setBool(
        'delete_source_conversion', _deleteSourceAfterConversion);
    await prefs.setBool('simd_mode', _simdMode);
    await prefs.setBool('same_folder', _sameFolderAsSource);
    await prefs.setString('output_dir', _outputDestination);

    await prefs.setBool(OnlinePrefs.autoUpdateEnabled, _autoUpdateEnabled);
    await prefs.setBool(OnlinePrefs.raEnabled, _raEnabled);
    await prefs.setBool(OnlinePrefs.hasheousEnabled, _hasheousEnabled);
    await prefs.setString(
      OnlinePrefs.raUsername,
      _raUsernameController.text.trim(),
    );
    await prefs.setString(
      OnlinePrefs.raApiKey,
      _raApiKeyController.text.trim(),
    );

    _notifyParent();
  }

  void _notifyParent() {
    widget.onSettingsChanged(
      _selectedFormat,
      _selectedCompression,
      _verifyAfterConversion,
      _deleteSourceAfterConversion,
      _sameFolderAsSource ? '' : _outputDestination,
      _sameFolderAsSource,
      _selectedAudioCodec,
      _simdMode,
    );
  }

  void _pickOutputDirectory() async {
    final String? selectedDirectory = await FilePicker.getDirectoryPath();
    if (selectedDirectory != null) {
      setState(() {
        _outputDestination = selectedDirectory;
        _sameFolderAsSource = false;
      });
      _saveSettings();
    }
  }

  Future<void> _checkForUpdateNow() async {
    setState(() {
      _updateStatus = 'checking';
    });

    final res = await UpdateService.checkForUpdate(_currentVersion);

    if (!mounted) return;

    if (res.error.isNotEmpty) {
      setState(() {
        _updateStatus = 'error';
      });
    } else if (res.hasUpdate) {
      setState(() {
        _updateStatus = 'available';
        _latestVersion = res.latestVersion ?? '';
        _releaseUrl = res.releaseUrl ?? '';
      });
    } else {
      setState(() {
        _updateStatus = 'up_to_date';
      });
    }
  }

  Future<void> _launchUrl(String url) async {
    final uri = Uri.parse(url);
    if (await canLaunchUrl(uri)) {
      await launchUrl(uri);
    }
  }

  void _showSimdInfo() {
    final l10n = AppLocalizations.of(context);
    showDialog<void>(
      context: context,
      builder: (ctx) => AlertDialog(
        title: Text(l10n.settingsSimdMode),
        content: SingleChildScrollView(
          child: Text(l10n.settingsSimdModeInfoBody),
        ),
        actions: [
          TextButton(
            onPressed: () => Navigator.of(ctx).pop(),
            child: Text(l10n.closeButton),
          ),
        ],
      ),
    );
  }

  String _getCompressionLabel(AppLocalizations l10n, String level) {
    switch (level) {
      case 'High':
        return l10n.compressionHigh;
      case 'Max':
        return l10n.compressionMax;
      case 'Normal':
      default:
        return l10n.compressionNormal;
    }
  }

  @override
  Widget build(BuildContext context) {
    final theme = widget.theme;
    final l10n = AppLocalizations.of(context);

    return SingleChildScrollView(
      padding: const EdgeInsets.all(24),
      child: Column(
        mainAxisSize: MainAxisSize.min,
        crossAxisAlignment: CrossAxisAlignment.start,
        children: [
          Text(
            l10n.settingsTitle,
            style: TextStyle(
              fontFamily: theme.fontFamily,
              color: theme.textPrimary,
              fontSize: 24,
              fontWeight: FontWeight.bold,
            ),
          ),
          const SizedBox(height: 24),

          // Language Selector
          _buildSectionTitle(l10n.settingsLanguage),
          Container(
            padding: const EdgeInsets.symmetric(horizontal: 16, vertical: 4),
            decoration: BoxDecoration(
              color: theme.surface,
              borderRadius: BorderRadius.circular(theme.borderRadius),
              border: Border.all(color: theme.accent.withValues(alpha: 0.3)),
            ),
            child: DropdownButtonHideUnderline(
              child: DropdownButton<Locale>(
                value: widget.localeProvider.locale,
                dropdownColor: theme.surface,
                icon: Icon(Icons.language, color: theme.accent),
                isExpanded: true,
                items: LocaleProvider.supportedLocales.map((locale) {
                  return DropdownMenuItem<Locale>(
                    value: locale,
                    child: Text(
                      LocaleProvider.getNativeName(locale),
                      style: TextStyle(color: theme.textPrimary),
                    ),
                  );
                }).toList(),
                onChanged: (Locale? newLocale) {
                  if (newLocale != null) {
                    widget.localeProvider.setLocale(newLocale);
                  }
                },
              ),
            ),
          ),
          const SizedBox(height: 24),

          // Output Format
          _buildSectionTitle(l10n.outputFormat),
          Wrap(
            spacing: 12,
            children: _formats.map((fmt) {
              final isSelected = _selectedFormat == fmt;
              return ChoiceChip(
                label: Text(fmt),
                selected: isSelected,
                selectedColor: theme.accent,
                backgroundColor: theme.surface,
                labelStyle: TextStyle(
                  color: isSelected ? Colors.white : theme.textPrimary,
                  fontWeight: FontWeight.bold,
                ),
                onSelected: (selected) {
                  if (selected) {
                    setState(() => _selectedFormat = fmt);
                    _saveSettings();
                  }
                },
              );
            }).toList(),
          ),
          const SizedBox(height: 24),

          // Compression Level
          _buildSectionTitle(l10n.compressionLevel),
          Wrap(
            spacing: 12,
            children: _compressionLevels.map((level) {
              final isSelected = _selectedCompression == level;
              return ChoiceChip(
                label: Text(_getCompressionLabel(l10n, level)),
                selected: isSelected,
                selectedColor: theme.accent,
                backgroundColor: theme.surface,
                labelStyle: TextStyle(
                  color: isSelected ? Colors.white : theme.textPrimary,
                  fontWeight: FontWeight.bold,
                ),
                onSelected: (selected) {
                  if (selected) {
                    setState(() => _selectedCompression = level);
                    _saveSettings();
                  }
                },
              );
            }).toList(),
          ),
          const SizedBox(height: 24),

          // CD Audio Codec
          _buildSectionTitle(l10n.settingsAudioCodec),
          Wrap(
            spacing: 12,
            children: [
              ChoiceChip(
                label: Text(l10n.settingsCodecFlac),
                selected: _selectedAudioCodec == 'flac',
                selectedColor: theme.accent,
                backgroundColor: theme.surface,
                labelStyle: TextStyle(
                  color: _selectedAudioCodec == 'flac'
                      ? Colors.white
                      : theme.textPrimary,
                  fontWeight: FontWeight.bold,
                ),
                onSelected: (selected) {
                  if (selected) {
                    setState(() => _selectedAudioCodec = 'flac');
                    _saveSettings();
                  }
                },
              ),
              ChoiceChip(
                label: Text(l10n.settingsCodecVorbis),
                selected: _selectedAudioCodec == 'vorbis',
                selectedColor: theme.accent,
                backgroundColor: theme.surface,
                labelStyle: TextStyle(
                  color: _selectedAudioCodec == 'vorbis'
                      ? Colors.white
                      : theme.textPrimary,
                  fontWeight: FontWeight.bold,
                ),
                onSelected: (selected) {
                  if (selected) {
                    setState(() => _selectedAudioCodec = 'vorbis');
                    _saveSettings();
                  }
                },
              ),
            ],
          ),
          const SizedBox(height: 24),

          // SIMD Mode (Turbo CHD)
          Row(
            children: [
              Expanded(child: _buildSectionTitle(l10n.settingsPerformance)),
              Padding(
                padding: const EdgeInsets.only(bottom: 8),
                child: IconButton(
                  icon: Icon(
                    Icons.info_outline,
                    color: theme.accent,
                    size: 20,
                  ),
                  tooltip: l10n.settingsSimdModeInfoTooltip,
                  onPressed: _showSimdInfo,
                ),
              ),
            ],
          ),
          Material(
            color: Colors.transparent,
            child: SwitchListTile(
              title: Text(
                l10n.settingsSimdMode,
                style: TextStyle(color: theme.textPrimary),
              ),
              subtitle: Text(
                l10n.settingsSimdModeSub,
                style: TextStyle(color: theme.textSecondary),
              ),
              value: _simdMode,
              activeThumbColor: theme.accent,
              onChanged: (val) {
                setState(() => _simdMode = val);
                _saveSettings();
              },
            ),
          ),
          const SizedBox(height: 24),

          // Verification Switch
          _buildSectionTitle(l10n.postProcessing),
          Material(
            color: Colors.transparent,
            child: SwitchListTile(
              title: Text(
                l10n.verifyAfterConversion,
                style: TextStyle(color: theme.textPrimary),
              ),
              subtitle: Text(
                l10n.settingsVerifySub,
                style: TextStyle(color: theme.textSecondary),
              ),
              value: _verifyAfterConversion,
              activeThumbColor: theme.accent,
              onChanged: (val) {
                setState(() => _verifyAfterConversion = val);
                _saveSettings();
              },
            ),
          ),
          const SizedBox(height: 8),
          Material(
            color: Colors.transparent,
            child: SwitchListTile(
              title: Text(
                l10n.deleteSourceAfterConversion,
                style: TextStyle(color: theme.textPrimary),
              ),
              subtitle: Text(
                l10n.settingsDeleteSourceSub,
                style: TextStyle(color: theme.textSecondary),
              ),
              value: _deleteSourceAfterConversion,
              activeThumbColor: theme.accent,
              onChanged: (val) {
                setState(() => _deleteSourceAfterConversion = val);
                _saveSettings();
              },
            ),
          ),
          if (_deleteSourceAfterConversion)
            Padding(
              padding: const EdgeInsets.fromLTRB(16, 0, 16, 8),
              child: Text(
                l10n.settingsDeleteSourceWarning,
                style: const TextStyle(color: Colors.orange, fontSize: 12),
              ),
            ),
          const SizedBox(height: 24),

          // Output Folder
          _buildSectionTitle(l10n.outputDestination),
          Material(
            color: Colors.transparent,
            child: CheckboxListTile(
              title: Text(
                l10n.settingsSameFolder,
                style: TextStyle(color: theme.textPrimary),
              ),
              value: _sameFolderAsSource,
              activeColor: theme.accent,
              onChanged: (val) {
                setState(() => _sameFolderAsSource = val ?? true);
                _saveSettings();
              },
            ),
          ),
          if (!_sameFolderAsSource) ...[
            const SizedBox(height: 8),
            Row(
              children: [
                Expanded(
                  child: Container(
                    padding: const EdgeInsets.symmetric(
                      horizontal: 16,
                      vertical: 12,
                    ),
                    decoration: BoxDecoration(
                      color: theme.surface,
                      borderRadius: BorderRadius.circular(theme.borderRadius),
                    ),
                    child: Text(
                      _outputDestination.isEmpty
                          ? l10n.settingsSelectDir
                          : _outputDestination,
                      style: TextStyle(color: theme.textPrimary),
                    ),
                  ),
                ),
                const SizedBox(width: 12),
                ElevatedButton(
                  onPressed: _pickOutputDirectory,
                  style: ElevatedButton.styleFrom(
                    backgroundColor: theme.accent,
                  ),
                  child: Text(
                    l10n.browse,
                    style: const TextStyle(color: Colors.white),
                  ),
                ),
              ],
            ),
          ],
          const SizedBox(height: 32),

          // Appearance (Light / Dark / System)
          _buildSectionTitle(l10n.themeScreen),
          const SizedBox(height: 12),
          SegmentedButton<ThemeMode>(
            segments: [
              ButtonSegment(
                value: ThemeMode.system,
                label: Text(l10n.settingsThemeSystem),
                icon: const Icon(Icons.brightness_auto),
              ),
              ButtonSegment(
                value: ThemeMode.light,
                label: Text(l10n.settingsThemeLight),
                icon: const Icon(Icons.light_mode),
              ),
              ButtonSegment(
                value: ThemeMode.dark,
                label: Text(l10n.settingsThemeDark),
                icon: const Icon(Icons.dark_mode),
              ),
            ],
            selected: {widget.themeService.themeMode},
            onSelectionChanged: (selection) {
              widget.themeService.setThemeMode(selection.first);
            },
            style: SegmentedButton.styleFrom(
              selectedBackgroundColor: theme.accent,
              selectedForegroundColor: Colors.white,
              foregroundColor: theme.textPrimary,
              side: BorderSide(color: theme.border),
            ),
          ),
          const SizedBox(height: 24),

          // Themes Preview Section
          const SizedBox(height: 8),
          GridView.builder(
            shrinkWrap: true,
            physics: const NeverScrollableScrollPhysics(),
            gridDelegate: const SliverGridDelegateWithFixedCrossAxisCount(
              crossAxisCount: 2,
              childAspectRatio: 2.2,
              crossAxisSpacing: 16,
              mainAxisSpacing: 16,
            ),
            itemCount: widget.themeService.availableThemes.length,
            itemBuilder: (context, index) {
              final t = widget.themeService.availableThemes[index];
              final isSelected = t.name == theme.name;
              return InkWell(
                onTap: () => widget.themeService.setTheme(t),
                child: Container(
                  padding: const EdgeInsets.all(12),
                  decoration: BoxDecoration(
                    color: t.background,
                    border: Border.all(
                      color: isSelected ? theme.accent : Colors.white12,
                      width: isSelected ? 2 : 1,
                    ),
                    borderRadius: BorderRadius.circular(t.borderRadius),
                  ),
                  child: Column(
                    mainAxisSize: MainAxisSize.min,
                    crossAxisAlignment: CrossAxisAlignment.start,
                    mainAxisAlignment: MainAxisAlignment.center,
                    children: [
                      Text(
                        t.name,
                        style: TextStyle(
                          color: t.textPrimary,
                          fontWeight: FontWeight.bold,
                          fontSize: 14,
                        ),
                      ),
                      const SizedBox(height: 8),
                      Row(
                        children: [
                          _colorDot(t.accent),
                          const SizedBox(width: 6),
                          _colorDot(t.surface),
                          const SizedBox(width: 6),
                          _colorDot(t.terminalText),
                        ],
                      ),
                    ],
                  ),
                ),
              );
            },
          ),
          const SizedBox(height: 16),
          Wrap(
            spacing: 12,
            children: [
              OutlinedButton.icon(
                icon: const Icon(Icons.file_download_outlined),
                label: Text(l10n.themeImportShort),
                style: OutlinedButton.styleFrom(
                  foregroundColor: theme.accent,
                  side: BorderSide(color: theme.border),
                ),
                onPressed: _importSkinBundle,
              ),
              OutlinedButton.icon(
                icon: const Icon(Icons.file_upload_outlined),
                label: Text(l10n.themeExportShort),
                style: OutlinedButton.styleFrom(
                  foregroundColor: theme.accent,
                  side: BorderSide(color: theme.border),
                ),
                onPressed: _exportCurrentSkin,
              ),
            ],
          ),
          const SizedBox(height: 32),

          // Online Features Section
          _buildSectionTitle(l10n.onlineFeaturesSection),
          Text(
            l10n.onlineFeaturesSub,
            style: TextStyle(color: theme.textSecondary, fontSize: 13),
          ),
          const SizedBox(height: 16),

          // Sub-section A: Auto-Update
          Material(
            color: Colors.transparent,
            child: SwitchListTile(
              title: Text(
                l10n.autoUpdateTitle,
                style: TextStyle(color: theme.textPrimary),
              ),
              subtitle: Text(
                l10n.autoUpdateSub,
                style: TextStyle(color: theme.textSecondary),
              ),
              value: _autoUpdateEnabled,
              activeThumbColor: theme.accent,
              onChanged: (val) {
                setState(() => _autoUpdateEnabled = val);
                _saveSettings();
              },
            ),
          ),
          Padding(
            padding: const EdgeInsets.symmetric(horizontal: 16, vertical: 8),
            child: Row(
              children: [
                TextButton(
                  onPressed: _checkForUpdateNow,
                  child: Text(
                    l10n.autoUpdateCheckNow,
                    style: TextStyle(color: theme.accent),
                  ),
                ),
                const SizedBox(width: 12),
                if (_updateStatus == 'checking')
                  const SizedBox(
                    width: 16,
                    height: 16,
                    child: CircularProgressIndicator(strokeWidth: 2),
                  )
                else if (_updateStatus == 'up_to_date')
                  Text(
                    l10n.autoUpdateUpToDate(_currentVersion),
                    style: const TextStyle(
                      color: Colors.greenAccent,
                      fontSize: 13,
                    ),
                  )
                else if (_updateStatus == 'available') ...[
                  Text(
                    l10n.autoUpdateAvailable(_latestVersion),
                    style: TextStyle(
                      color: theme.accent,
                      fontSize: 13,
                      fontWeight: FontWeight.bold,
                    ),
                  ),
                  const SizedBox(width: 8),
                  if (_releaseUrl.isNotEmpty)
                    ElevatedButton(
                      onPressed: () => _launchUrl(_releaseUrl),
                      style: ElevatedButton.styleFrom(
                        backgroundColor: theme.accent,
                        padding: const EdgeInsets.symmetric(
                          horizontal: 12,
                          vertical: 8,
                        ),
                      ),
                      child: Text(
                        l10n.autoUpdateDownload,
                        style: const TextStyle(
                          color: Colors.white,
                          fontSize: 12,
                        ),
                      ),
                    ),
                ] else if (_updateStatus == 'error')
                  Text(
                    l10n.settingsUpdateError,
                    style: TextStyle(color: Colors.redAccent, fontSize: 13),
                  ),
              ],
            ),
          ),
          const SizedBox(height: 24),

          // Sub-section B: RetroAchievements
          _buildSectionTitle(l10n.raSection),
          Material(
            color: Colors.transparent,
            child: SwitchListTile(
              title: Text(
                l10n.raEnabledTitle,
                style: TextStyle(color: theme.textPrimary),
              ),
              subtitle: Text(
                l10n.raEnabledSub,
                style: TextStyle(color: theme.textSecondary),
              ),
              value: _raEnabled,
              activeThumbColor: theme.accent,
              onChanged: (val) {
                setState(() => _raEnabled = val);
                _saveSettings();
              },
            ),
          ),
          if (_raEnabled) ...[
            Padding(
              padding: const EdgeInsets.symmetric(horizontal: 16, vertical: 8),
              child: Column(
                mainAxisSize: MainAxisSize.min,
                crossAxisAlignment: CrossAxisAlignment.start,
                children: [
                  TextFormField(
                    controller: _raUsernameController,
                    style: TextStyle(color: theme.textPrimary),
                    decoration: InputDecoration(
                      labelText: l10n.raUsername,
                      labelStyle: TextStyle(color: theme.textSecondary),
                      enabledBorder: OutlineInputBorder(
                        borderSide: BorderSide(color: theme.surface),
                      ),
                      focusedBorder: OutlineInputBorder(
                        borderSide: BorderSide(color: theme.accent),
                      ),
                    ),
                  ),
                  const SizedBox(height: 12),
                  TextFormField(
                    controller: _raApiKeyController,
                    obscureText: _obscureApiKey,
                    style: TextStyle(color: theme.textPrimary),
                    decoration: InputDecoration(
                      labelText: l10n.raApiKey,
                      labelStyle: TextStyle(color: theme.textSecondary),
                      suffixIcon: IconButton(
                        icon: Icon(
                          _obscureApiKey
                              ? Icons.visibility
                              : Icons.visibility_off,
                          color: theme.textSecondary,
                        ),
                        onPressed: () {
                          setState(() => _obscureApiKey = !_obscureApiKey);
                        },
                      ),
                      enabledBorder: OutlineInputBorder(
                        borderSide: BorderSide(color: theme.surface),
                      ),
                      focusedBorder: OutlineInputBorder(
                        borderSide: BorderSide(color: theme.accent),
                      ),
                    ),
                  ),
                  const SizedBox(height: 8),
                  Text(
                    l10n.raApiKeyHint,
                    style: TextStyle(color: theme.textSecondary, fontSize: 12),
                  ),
                  const SizedBox(height: 12),
                  Align(
                    alignment: Alignment.centerRight,
                    child: ElevatedButton(
                      onPressed: () {
                        _saveSettings();
                        ScaffoldMessenger.of(context).showSnackBar(
                          SnackBar(
                            content: Text(l10n.settingsRaSaved),
                          ),
                        );
                      },
                      style: ElevatedButton.styleFrom(
                        backgroundColor: theme.accent,
                      ),
                      child: Text(
                        l10n.raSaveCredentials,
                        style: const TextStyle(color: Colors.white),
                      ),
                    ),
                  ),
                ],
              ),
            ),
          ],
          const SizedBox(height: 24),

          // Sub-section C: Hasheous hash lookup
          _buildSectionTitle(l10n.settingsHasheous),
          Material(
            color: Colors.transparent,
            child: SwitchListTile(
              title: Text(
                l10n.settingsHasheousEnable,
                style: TextStyle(color: theme.textPrimary),
              ),
              subtitle: Text(
                l10n.settingsHasheousSub,
                style: TextStyle(color: theme.textSecondary),
              ),
              value: _hasheousEnabled,
              activeThumbColor: theme.accent,
              onChanged: (val) {
                setState(() => _hasheousEnabled = val);
                _saveSettings();
              },
            ),
          ),
        ],
      ),
    );
  }

  Widget _colorDot(Color color) {
    return Container(
      width: 16,
      height: 16,
      decoration: BoxDecoration(color: color, shape: BoxShape.circle),
    );
  }

  Widget _buildSectionTitle(String title) {
    return Padding(
      padding: const EdgeInsets.only(bottom: 8),
      child: Text(
        title,
        style: TextStyle(
          color: widget.theme.accent,
          fontSize: 16,
          fontWeight: FontWeight.bold,
        ),
      ),
    );
  }
}
