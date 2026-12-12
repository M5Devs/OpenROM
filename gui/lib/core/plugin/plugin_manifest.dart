// OpenROM — Universal ROM Compression Suite
// M5 Dev | GPL v3

import 'dart:ffi';
import 'dart:io';

/// ─────────────────────────────────────────────────────────────────────────
/// Read-only view of the plugin manifest the C++ core already validated.
///
/// The schema, SemVer handling and every validation rule live in
/// `core/src/plugin.cpp`. Each class here is a typed window onto one object of
/// the JSON returned by `openrom_plugin_*_json`: no parsing rules, no
/// validation, no defaults beyond what the core emits.
///
/// Canonical specification, JSON Schema and examples:
/// https://github.com/OpenROMs/manifests
/// ─────────────────────────────────────────────────────────────────────────

const Map<String, dynamic> _empty = {};

/// Strict, case-sensitive plugin identifier: lowercase alphanumerics, `_`, `-`.
/// Mirrors the core's rule; used to reject malformed deeplinks before lookup.
final RegExp kPluginIdPattern = RegExp(r'^[a-z0-9_-]+$');

/// Tokens a plugin argument may reference, as emitted by the core.
enum PluginArgKind {
  executable,
  literal,
  input,
  output,
  outputDir,
  cue,
  inputName,
  outputName,
  field,
  fieldList;

  static PluginArgKind? fromName(String name) {
    for (final kind in PluginArgKind.values) {
      if (kind.name == name) return kind;
    }
    return null;
  }
}

/// How a plugin execution is invoked, as emitted by the core.
enum PluginExecutionKind {
  process,
  python,
  javascript,
  wasm,
  library;

  static PluginExecutionKind? fromName(String name) {
    for (final kind in PluginExecutionKind.values) {
      if (kind.name == name) return kind;
    }
    return null;
  }
}

String _str(Map<String, dynamic> json, String key) =>
    json[key] as String? ?? '';

int _int(Map<String, dynamic> json, String key) =>
    (json[key] as num?)?.toInt() ?? 0;

bool _bool(Map<String, dynamic> json, String key) =>
    json[key] as bool? ?? false;

List<String> _strList(Map<String, dynamic> json, String key) =>
    (json[key] as List?)?.whereType<String>().toList() ?? const [];

Map<String, dynamic> _obj(Map<String, dynamic> json, String key) =>
    json[key] is Map
        ? (json[key] as Map).cast<String, dynamic>()
        : const <String, dynamic>{};

/// The objects of [key] built through [build]; non-objects are skipped.
List<T> _objects<T>(
  Map<String, dynamic> json,
  String key,
  T Function(Map<String, dynamic>) build,
) =>
    (json[key] as List?)
        ?.whereType<Map>()
        .map((e) => build(e.cast<String, dynamic>()))
        .toList() ??
    const [];

/// One structured argument passed to the plugin process.
class PluginArg {
  const PluginArg(this.json);
  final Map<String, dynamic> json;

  PluginArgKind get kind =>
      PluginArgKind.fromName(_str(json, 'kind')) ?? PluginArgKind.literal;
  String get value => _str(json, 'value');
  String get field => _str(json, 'field');
}

/// One platform's binary descriptor.
class PluginEnvironment {
  const PluginEnvironment(this.json);
  final Map<String, dynamic> json;

  String get executable => _str(json, 'executable');
  String get sha256 => _str(json, 'sha256');
}

/// Script runtime selector (`python`, `javascript`, …).
class PluginRuntime {
  const PluginRuntime(this.json);
  final Map<String, dynamic> json;

  String get name => _str(json, 'name');
  String get version => _str(json, 'version');
}

/// Resource limits enforced by the core.
class PluginLimits {
  const PluginLimits(this.json);
  final Map<String, dynamic> json;

  int get wallClockSeconds => _int(json, 'wallClockSeconds');
  int get cpuSeconds => _int(json, 'cpuSeconds');
  int get memoryMb => _int(json, 'memoryMb');
}

/// Execution descriptor: how the core invokes the plugin.
class PluginExecution {
  const PluginExecution(this.json);

  /// Stand-in for a manifest that carries no `execution` object.
  static const PluginExecution empty = PluginExecution(_empty);

  final Map<String, dynamic> json;

  PluginExecutionKind get kind =>
      PluginExecutionKind.fromName(_str(json, 'kind')) ??
      PluginExecutionKind.process;
  Map<String, PluginEnvironment> get environments =>
      (json['environments'] as Map?)?.map(
        (k, v) => MapEntry(
          '$k',
          PluginEnvironment((v as Map?)?.cast<String, dynamic>() ?? const {}),
        ),
      ) ??
      const {};
  List<PluginArg> get args => _objects(json, 'args', (j) => PluginArg(j));
  List<int> get successExitCodes =>
      (json['successExitCodes'] as List?)
          ?.whereType<num>()
          .map((e) => e.toInt())
          .toList() ??
      const [0];
  int get timeoutSeconds => _int(json, 'timeoutSeconds');
  Map<String, String> get environment =>
      (json['environment'] as Map?)?.map((k, v) => MapEntry('$k', '$v')) ??
      const {};
  PluginRuntime get runtime => PluginRuntime(_obj(json, 'runtime'));
  String get entrypoint => _str(json, 'entrypoint');
  String get module => _str(json, 'module');
  List<String> get imports => _strList(json, 'imports');
  List<String> get permissions => _strList(json, 'permissions');
  PluginLimits get limits => PluginLimits(_obj(json, 'limits'));
}

/// A conversion route the plugin advertises (e.g. `CCI -> ISO`).
class PluginRoute {
  const PluginRoute(this.json);
  final Map<String, dynamic> json;

  String get from => _str(json, 'from');
  String get to => _str(json, 'to');
  bool get override => _bool(json, 'override');
  String get key => '$from->$to';
}

/// A file extension the plugin claims.
class PluginExtension {
  const PluginExtension(this.json);
  final Map<String, dynamic> json;

  String get ext => _str(json, 'ext');
  String get format => _str(json, 'format');
  String get platform => _str(json, 'platform');
  String get color =>
      _str(json, 'color').isEmpty ? '#7a8a9a' : _str(json, 'color');
}

/// Publisher identity, as resolved by the core.
class PluginPublisher {
  const PluginPublisher(this.json);
  final Map<String, dynamic> json;

  String get id => _str(json, 'id');
  String get name => _str(json, 'name');
  bool get verified => _bool(json, 'verified');
}

class PluginUiOption {
  const PluginUiOption(this.json);
  final Map<String, dynamic> json;

  String get value => _str(json, 'value');
  String get label => _str(json, 'label');
}

class PluginUiElement {
  const PluginUiElement(this.json);
  final Map<String, dynamic> json;

  String get type => _str(json, 'type');
  String get id => _str(json, 'id');
  String get label => _str(json, 'label');
  String get description => _str(json, 'description');
  List<String> get extensions => _strList(json, 'extensions');
  bool get multiple => _bool(json, 'multiple');
  String get mode => _str(json, 'mode').isEmpty ? 'open' : _str(json, 'mode');
  bool get required => _bool(json, 'required');
  List<PluginUiOption> get options =>
      _objects(json, 'options', (j) => PluginUiOption(j));

  /// `"default"` is a string for text fields and a bool for checkboxes.
  String get defaultValue =>
      json['default'] is String ? json['default'] as String : '';
  bool get defaultBool =>
      json['default'] is bool ? json['default'] as bool : false;

  String get placeholder => _str(json, 'placeholder');
  String get action => _str(json, 'action');
  bool get primary => _bool(json, 'primary');
  String get text => _str(json, 'text');
}

class PluginUiSection {
  const PluginUiSection(this.json);
  final Map<String, dynamic> json;

  String get title => _str(json, 'title');
  String get description => _str(json, 'description');
  List<PluginUiElement> get elements =>
      _objects(json, 'elements', (j) => PluginUiElement(j));
}

class PluginUiTab {
  const PluginUiTab(this.json);
  final Map<String, dynamic> json;

  String get id => _str(json, 'id');
  String get label => _str(json, 'label');
  String get description => _str(json, 'description');
  List<PluginUiSection> get sections =>
      _objects(json, 'sections', (j) => PluginUiSection(j));
}

class PluginUi {
  const PluginUi(this.json);
  final Map<String, dynamic> json;

  String get title => _str(json, 'title');
  String get description => _str(json, 'description');
  List<PluginUiTab> get tabs => _objects(json, 'tabs', (j) => PluginUiTab(j));
}

class PluginAction {
  const PluginAction(this.json);
  final Map<String, dynamic> json;

  String get id => _str(json, 'id');
  String get label => _str(json, 'label');
  String get description => _str(json, 'description');
  List<PluginRoute> get routes =>
      _objects(json, 'routes', (j) => PluginRoute(j));
  PluginExecution get execution => json['execution'] is Map
      ? PluginExecution((json['execution'] as Map).cast<String, dynamic>())
      : PluginExecution.empty;
}

/// The manifest, as emitted by `PluginManifest::to_json()`.
///
/// [version] and [minCoreVersion] are the strings the core produced; ordering
/// and compatibility are answered by `openrom_semver_compare` and
/// `openrom_plugin_is_compatible`, never by this class.
class PluginManifest {
  const PluginManifest(this.json);

  factory PluginManifest.fromJson(Map<String, dynamic> json) =>
      PluginManifest(json);

  final Map<String, dynamic> json;

  int get schemaVersion => _int(json, 'schemaVersion');
  String get id => _str(json, 'id');
  String get name => _str(json, 'name');
  String get version => _str(json, 'version');
  String? get minCoreVersion => _str(json, 'minCoreVersion').isEmpty
      ? null
      : _str(json, 'minCoreVersion');
  String get description => _str(json, 'description');
  PluginPublisher get publisher => PluginPublisher(_obj(json, 'publisher'));
  List<PluginRoute> get routes =>
      _objects(json, 'routes', (j) => PluginRoute(j));
  bool get hasExecution => json['execution'] is Map;
  PluginExecution get execution => hasExecution
      ? PluginExecution((json['execution'] as Map).cast<String, dynamic>())
      : PluginExecution.empty;
  List<PluginAction> get actions =>
      _objects(json, 'actions', (j) => PluginAction(j));
  PluginUi? get ui => json['ui'] is Map
      ? PluginUi((json['ui'] as Map).cast<String, dynamic>())
      : null;
  List<PluginExtension> get extensions =>
      _objects(json, 'extensions', (j) => PluginExtension(j));
  String get category => _str(json, 'category');

  /// Publisher display name.
  String get author => publisher.name;

  /// Every execution the manifest declares, including per-action executions.
  List<PluginExecution> get executions => [
        if (hasExecution) execution,
        for (final action in actions) action.execution,
      ];
}

/// Resolves the host platform key used to select a plugin binary, e.g.
/// `linux_x64`, `linux_arm64`, `macos_arm64`, `macos_x64`, `windows_x64`.
String currentPlatformKey() {
  if (Platform.isWindows) return _isArm64() ? 'windows_arm64' : 'windows_x64';
  if (Platform.isLinux) return _isArm64() ? 'linux_arm64' : 'linux_x64';
  if (Platform.isMacOS) return _isArm64() ? 'macos_arm64' : 'macos_x64';
  if (Platform.isAndroid) return _isArm64() ? 'android_arm64' : 'android_x64';
  return '';
}

bool _isArm64() {
  try {
    final abi = Abi.current().toString().toLowerCase();
    return abi.contains('arm64') || abi.contains('aarch64');
  } catch (_) {
    return false;
  }
}

/// Backwards-compatible alias for the pre-refactor helper name.
String getCurrentPlatformKey() => currentPlatformKey();
