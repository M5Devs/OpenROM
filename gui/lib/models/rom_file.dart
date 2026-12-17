// OpenROM — Universal ROM Compression Suite
// M5 Dev | GPL v3

class RomFile {
  final String filepath;
  final String filename;
  final String format;
  final String platform;
  final int sizeBytes;
  final String sizeStr;
  final List<String> validTargets;
  final String badgeColor;
  final bool needsEcmDecode;
  final String? pairedCue;
  final String? pairedBin;
  final String? chdType;
  final int? fileSizeBytes;

  RomFile({
    required this.filepath,
    required this.filename,
    required this.format,
    required this.platform,
    required this.sizeBytes,
    required this.sizeStr,
    required this.validTargets,
    required this.badgeColor,
    this.needsEcmDecode = false,
    this.pairedCue,
    this.pairedBin,
    this.chdType,
    this.fileSizeBytes,
  });

  factory RomFile.fromJson(Map<String, dynamic> json) {
    final filepath = (json['filepath'] ?? '').toString();
    final filename = (json['filename'] ?? '').toString().trim();
    return RomFile(
      filepath: filepath,
      filename: filename.isEmpty ? _basename(filepath) : filename,
      format: json['format'] ?? 'UNKNOWN',
      platform: json['platform'] ?? 'ROM File',
      sizeBytes: (json['size_bytes'] as num?)?.toInt() ?? 0,
      sizeStr: json['size_str'] ?? '0 B',
      validTargets: (json['valid_targets'] as List<dynamic>?)
              ?.map((e) => e.toString())
              .toList() ??
          [],
      badgeColor: json['badge_color'] ?? '#7a8a9a',
      needsEcmDecode: json['needs_ecm_decode'] ?? false,
      pairedCue: json['paired_cue'],
      pairedBin: json['paired_bin'],
      chdType: json['chd_type'],
      fileSizeBytes: (json['size_bytes'] as num?)?.toInt() ?? 0,
    );
  }

  /// Handles both POSIX and Windows separators; the core may omit `filename`
  /// when it only reports a detected path.
  static String _basename(String path) {
    final normalized = path.replaceAll('\\', '/');
    final slash = normalized.lastIndexOf('/');
    return slash == -1 ? normalized : normalized.substring(slash + 1);
  }
}
