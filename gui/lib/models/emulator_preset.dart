// OpenROM — Universal ROM Compression Suite
// M5 Dev | GPL v3

/// A one-click emulator/handheld conversion preset.
///
/// The C++ core owns the per-console resolution (`--preset`, C ABI
/// `openrom_resolve_preset`); this list supplies the GUI labels and the
/// simple preset metadata used to preselect a format before a job runs.
class EmulatorPreset {
  final String id;
  final String nameKey;
  final String descriptionKey;
  final String targetFormat;
  final String compression;
  final String media;
  final String frontend;
  final bool autoM3u;
  final bool perConsole;

  const EmulatorPreset({
    required this.id,
    required this.nameKey,
    required this.descriptionKey,
    required this.targetFormat,
    this.compression = 'Normal',
    this.media = '',
    this.frontend = '',
    this.autoM3u = false,
    this.perConsole = false,
  });

  bool get isAuto => perConsole || targetFormat == 'AUTO';
}

const List<EmulatorPreset> kEmulatorPresets = [
  EmulatorPreset(
    id: 'pcsx2',
    nameKey: 'presetPcsx2',
    descriptionKey: 'presetPcsx2Desc',
    targetFormat: 'CHD',
    media: 'dvd',
  ),
  EmulatorPreset(
    id: 'duckstation',
    nameKey: 'presetDuckstation',
    descriptionKey: 'presetDuckstationDesc',
    targetFormat: 'CHD',
    media: 'cd',
    autoM3u: true,
  ),
  EmulatorPreset(
    id: 'ppsspp',
    nameKey: 'presetPpsspp',
    descriptionKey: 'presetPpssppDesc',
    targetFormat: 'CSO',
  ),
  EmulatorPreset(
    id: 'dolphin',
    nameKey: 'presetDolphin',
    descriptionKey: 'presetDolphinDesc',
    targetFormat: 'RVZ',
    compression: 'zstd:5',
  ),
  EmulatorPreset(
    id: 'emudeck',
    nameKey: 'presetEmudeck',
    descriptionKey: 'presetEmudeckDesc',
    targetFormat: 'AUTO',
    frontend: 'emudeck',
    autoM3u: true,
    perConsole: true,
  ),
  EmulatorPreset(
    id: 'retrodeck',
    nameKey: 'presetRetrodeck',
    descriptionKey: 'presetRetrodeckDesc',
    targetFormat: 'AUTO',
    frontend: 'retrodeck',
    autoM3u: true,
    perConsole: true,
  ),
  EmulatorPreset(
    id: 'batocera',
    nameKey: 'presetBatocera',
    descriptionKey: 'presetBatoceraDesc',
    targetFormat: 'AUTO',
    frontend: 'batocera',
    autoM3u: true,
    perConsole: true,
  ),
];

EmulatorPreset? emulatorPresetById(String id) {
  for (final preset in kEmulatorPresets) {
    if (preset.id == id) return preset;
  }
  return null;
}
