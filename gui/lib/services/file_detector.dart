// OpenROM — Universal ROM Compression Suite
// M5 Dev | GPL v3

import 'dart:io';

import '../models/rom_file.dart';
import 'core_bridge.dart';

class FileDetector {
  static Future<List<RomFile>> detectPaths(List<String> paths) async {
    final List<RomFile> results = [];
    for (final path in paths) {
      try {
        if (FileSystemEntity.isFileSync(path)) {
          final rom = await CoreBridge.detectFile(path);
          if (rom != null) {
            results.add(_withSize(rom, path));
          }
        } else if (FileSystemEntity.isDirectorySync(path)) {
          await for (final entity in Directory(path).list(followLinks: false)) {
            if (entity is! File) continue;
            final rom = await CoreBridge.detectFile(entity.path);
            if (rom != null && rom.format != 'UNKNOWN') {
              results.add(_withSize(rom, entity.path));
            }
          }
        }
      } on FileSystemException {
        // A path hidden by the Flatpak sandbox is reported by the controller.
        continue;
      }
    }
    return results;
  }

  static RomFile _withSize(RomFile rom, String path) {
    final size = File(path).statSync().size;
    return RomFile(
      filepath: rom.filepath,
      filename: rom.filename,
      format: rom.format,
      platform: rom.platform,
      sizeBytes: rom.sizeBytes,
      sizeStr: rom.sizeStr,
      validTargets: rom.validTargets,
      badgeColor: rom.badgeColor,
      needsEcmDecode: rom.needsEcmDecode,
      pairedCue: rom.pairedCue,
      pairedBin: rom.pairedBin,
      chdType: rom.chdType,
      fileSizeBytes: size,
    );
  }
}
