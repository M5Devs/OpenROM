// OpenROM — Universal ROM Compression Suite
// M5 Dev | GPL v3

import 'dart:ffi';
import 'dart:io';

import 'plugin_version.dart';

/// ─────────────────────────────────────────────────────────────────────────
/// Plugin manifest model (`plugin.json` inside a `.orplug` archive).
///
/// The schema is intentionally declarative: a plugin describes *what* it can
/// do (routes) and *how to run* its binary (structured `execution`), never a
/// raw shell string. This removes the command-injection surface entirely —
/// arguments are passed to `Process.start` as a pre-split array, never parsed
/// or evaluated by a shell.
///
/// Canonical specification, JSON Schema and examples:
/// https://github.com/OpenROMs/manifests
///
/// ```json
/// {
///   "schemaVersion": 3,
///   "id": "xbox360-tools",
///   "name": "Xbox 360 Tools",
///   "version": "1.2.0",
///   "minCoreVersion": "3.9.0",
///   "description": "Xbox 360 CCI/ZAR <-> ISO",
///   "publisher": { "id": "m5dev", "name": "M5 Dev", "verified": true },
///   "routes": [
///     { "from": "CCI", "to": "ISO", "override": false }
///   ],
///   "execution": {
///     "kind": "process",
///     "timeoutSeconds": 0,
///     "successExitCodes": [0],
///     "environments": {
///       "linux_x64":   { "executable": "bin/xgdtool",     "sha256": "…" },
///       "windows_x64": { "executable": "bin/XGDTool.exe", "sha256": "…" }
///     },
///     "args": [
///       { "kind": "executable" },
///       { "kind": "literal", "value": "--xiso" },
///       { "kind": "input" },
///       { "kind": "literal", "value": "--out" },
///       { "kind": "outputDir" }
///     ]
///   },
///   "extensions": [
///     { "ext": ".cci", "format": "CCI", "platform": "Xbox 360", "color": "#4caf50" }
///   ]
/// }
/// ```
/// ─────────────────────────────────────────────────────────────────────────

/// Current manifest schema version understood by this build.
const int kPluginSchemaVersion = 3;

/// Strict, case-sensitive plugin identifier: lowercase alphanumerics, `_`, `-`.
final RegExp kPluginIdPattern = RegExp(r'^[a-z0-9_-]+$');

/// Tokens a plugin argument may reference. Each maps to a value the executor
/// resolves at run time; none of them is ever passed through a shell.
enum PluginArgKind {
  /// Absolute path to the plugin's resolved platform executable.
  executable,

  /// A fixed literal string from the manifest (`value`).
  literal,

  /// Absolute path of the input ROM.
  input,

  /// Absolute path of the output file (derived from the target format).
  output,

  /// Absolute path of the output *directory*.
  outputDir,

  /// Path to the input ROM's paired `.cue` (or a generated one), if any.
  cue,

  /// Basename of the input file.
  inputName,

  /// Basename of the output file.
  outputName,

  /// One UI element's value.
  field,

  /// A multi-select UI element's values, spread into separate argv entries.
  fieldList;

  static PluginArgKind? fromName(String name) {
    for (final kind in PluginArgKind.values) {
      if (kind.name == name) return kind;
    }
    return null;
  }
}

/// How a plugin executable is invoked.
enum PluginExecutionKind {
  /// Run a native binary via `Process.start`.
  process,

  /// Run a Python source entrypoint through the embedded runtime.
  python,

  /// Run a JavaScript source entrypoint through Node or QuickJS.
  javascript,

  /// Run a WebAssembly module in the sandbox.
  wasm,

  /// Reserved for future in-process execution. Not supported yet.
  library;

  static PluginExecutionKind? fromName(String name) {
    for (final kind in PluginExecutionKind.values) {
      if (kind.name == name) return kind;
    }
    return null;
  }
}

/// One structured argument passed to the plugin process.
class PluginArg {
  final PluginArgKind kind;

  /// Only meaningful for [PluginArgKind.literal].
  final String value;

  /// UI element id referenced by [PluginArgKind.field] / [PluginArgKind.fieldList].
  final String field;

  const PluginArg({required this.kind, this.value = '', this.field = ''});

  factory PluginArg.fromJson(Map<String, dynamic> json) {
    final kind = PluginArgKind.fromName(json['kind'] as String? ?? '');
    return PluginArg(
      kind: kind ?? PluginArgKind.literal,
      value: json['value'] as String? ?? '',
      field: json['field'] as String? ?? '',
    );
  }

  Map<String, dynamic> toJson() => {
        'kind': kind.name,
        if (kind == PluginArgKind.literal) 'value': value,
        if (kind == PluginArgKind.field || kind == PluginArgKind.fieldList)
          'field': field,
      };

  /// Resolves this argument to a concrete argv element.
  ///
  /// [values] supplies the runtime paths keyed by [PluginArgKind]. Returns
  /// `null` when the argument cannot be resolved (e.g. a required path that
  /// does not exist), which the executor treats as a hard failure rather than
  /// passing a dangling value to the tool.
  String? resolve(Map<PluginArgKind, String> values) {
    if (kind == PluginArgKind.literal) return value;
    return values[kind];
  }
}

/// Binary descriptor for a single OS/arch environment.
class PluginEnvironment {
  final String executable;
  final String sha256;

  const PluginEnvironment({required this.executable, required this.sha256});

  factory PluginEnvironment.fromJson(Map<String, dynamic> json) =>
      PluginEnvironment(
        executable: json['executable'] as String? ?? '',
        sha256: json['sha256'] as String? ?? '',
      );

  Map<String, dynamic> toJson() => {
        'executable': executable,
        'sha256': sha256,
      };
}

/// Runtime selector for source and wasm executions.
class PluginRuntime {
  final String name;
  final String version;

  const PluginRuntime({this.name = '', this.version = ''});

  factory PluginRuntime.fromJson(Map<String, dynamic> json) => PluginRuntime(
        name: json['name'] as String? ?? '',
        version: json['version'] as String? ?? '',
      );

  Map<String, dynamic> toJson() => {
        'name': name,
        if (version.isNotEmpty) 'version': version,
      };
}

/// Resource limits applied by the host while running an execution.
class PluginLimits {
  final int wallClockSeconds;
  final int cpuSeconds;
  final int memoryMb;

  const PluginLimits({
    this.wallClockSeconds = 0,
    this.cpuSeconds = 0,
    this.memoryMb = 0,
  });

  factory PluginLimits.fromJson(Map<String, dynamic> json) => PluginLimits(
        wallClockSeconds: (json['wallClockSeconds'] as num?)?.toInt() ?? 0,
        cpuSeconds: (json['cpuSeconds'] as num?)?.toInt() ?? 0,
        memoryMb: (json['memoryMb'] as num?)?.toInt() ?? 0,
      );

  Map<String, dynamic> toJson() => {
        if (wallClockSeconds > 0) 'wallClockSeconds': wallClockSeconds,
        if (cpuSeconds > 0) 'cpuSeconds': cpuSeconds,
        if (memoryMb > 0) 'memoryMb': memoryMb,
      };
}

/// Execution descriptor: the structured replacement for command templates.
class PluginExecution {
  final PluginExecutionKind kind;

  /// Per-environment binaries, keyed by platform key (see [currentPlatformKey]).
  final Map<String, PluginEnvironment> environments;

  /// Ordered argument vector, resolved at run time.
  final List<PluginArg> args;

  /// Exit codes considered successful. Defaults to `[0]`.
  final List<int> successExitCodes;

  /// Optional hard timeout. `Duration.zero` disables the timeout.
  final Duration timeout;

  /// Environment variables injected into the child process. Plain data only.
  final Map<String, String> environment;

  /// Python/JavaScript runtime selector.
  final PluginRuntime runtime;

  /// Source entrypoint for Python/JavaScript executions.
  final String entrypoint;

  /// WebAssembly module path for wasm executions.
  final String module;

  /// Host imports requested by a wasm module.
  final List<String> imports;

  /// Capability grants requested by the execution.
  final List<String> permissions;

  /// Resource limits enforced by the host.
  final PluginLimits limits;

  const PluginExecution({
    this.kind = PluginExecutionKind.process,
    this.environments = const {},
    this.args = const [],
    this.successExitCodes = const [0],
    this.timeout = Duration.zero,
    this.environment = const {},
    this.runtime = const PluginRuntime(),
    this.entrypoint = '',
    this.module = '',
    this.imports = const [],
    this.permissions = const [],
    this.limits = const PluginLimits(),
  });

  factory PluginExecution.fromJson(Map<String, dynamic> json) {
    final rawEnvs = json['environments'] as Map<String, dynamic>? ?? {};
    final environments = rawEnvs.map(
      (k, v) => MapEntry(
        k,
        PluginEnvironment.fromJson(v as Map<String, dynamic>? ?? {}),
      ),
    );

    final rawArgs = json['args'] as List<dynamic>? ?? [];
    final args = rawArgs
        .whereType<Map<String, dynamic>>()
        .map(PluginArg.fromJson)
        .toList();

    final rawExit = json['successExitCodes'] as List<dynamic>?;
    final successExitCodes = (rawExit == null || rawExit.isEmpty)
        ? const [0]
        : rawExit.map((e) => (e as num).toInt()).toList();

    final rawEnv = json['environment'] as Map<String, dynamic>? ?? {};

    return PluginExecution(
      kind:
          PluginExecutionKind.fromName(json['kind'] as String? ?? 'process') ??
              PluginExecutionKind.process,
      environments: environments,
      args: args,
      successExitCodes: successExitCodes,
      timeout:
          Duration(seconds: (json['timeoutSeconds'] as num?)?.toInt() ?? 0),
      environment: rawEnv.map((k, v) => MapEntry(k, v.toString())),
      runtime: json['runtime'] is Map<String, dynamic>
          ? PluginRuntime.fromJson(json['runtime'] as Map<String, dynamic>)
          : const PluginRuntime(),
      entrypoint: json['entrypoint'] as String? ?? '',
      module: json['module'] as String? ?? '',
      imports: (json['imports'] as List<dynamic>? ?? [])
          .whereType<String>()
          .toList(),
      permissions: (json['permissions'] as List<dynamic>? ?? [])
          .whereType<String>()
          .toList(),
      limits: json['limits'] is Map<String, dynamic>
          ? PluginLimits.fromJson(json['limits'] as Map<String, dynamic>)
          : const PluginLimits(),
    );
  }

  Map<String, dynamic> toJson() => {
        'kind': kind.name,
        if (environments.isNotEmpty)
          'environments': environments.map((k, v) => MapEntry(k, v.toJson())),
        if (args.isNotEmpty) 'args': args.map((a) => a.toJson()).toList(),
        'successExitCodes': successExitCodes,
        if (timeout.inSeconds > 0) 'timeoutSeconds': timeout.inSeconds,
        if (environment.isNotEmpty) 'environment': environment,
        if (runtime.name.isNotEmpty) 'runtime': runtime.toJson(),
        if (entrypoint.isNotEmpty) 'entrypoint': entrypoint,
        if (module.isNotEmpty) 'module': module,
        if (imports.isNotEmpty) 'imports': imports,
        if (permissions.isNotEmpty) 'permissions': permissions,
        if (limits.toJson().isNotEmpty) 'limits': limits.toJson(),
      };

  /// The binary descriptor for the current host, or `null` if the plugin does
  /// not ship a build for this platform.
  PluginEnvironment? get currentEnvironment =>
      environments[currentPlatformKey()];

  bool get supportsCurrentPlatform =>
      kind != PluginExecutionKind.process || currentEnvironment != null;
}

/// A conversion route the plugin advertises (e.g. `CCI -> ISO`).
class PluginRoute {
  final String from;
  final String to;

  /// When `true`, the plugin is allowed to take over a route that a built-in
  /// converter also handles. Defaults to `false` so plugins can never shadow
  /// core flows by accident or malice.
  final bool override;

  const PluginRoute({
    required this.from,
    required this.to,
    this.override = false,
  });

  factory PluginRoute.fromJson(Map<String, dynamic> json) => PluginRoute(
        from: (json['from'] as String? ?? '').toUpperCase(),
        to: (json['to'] as String? ?? '').toUpperCase(),
        override: json['override'] as bool? ?? false,
      );

  Map<String, dynamic> toJson() => {
        'from': from,
        'to': to,
        if (override) 'override': true,
      };

  String get key => '$from->$to';
}

/// Extension → format registration (drives detection + UI badges).
class PluginExtension {
  final String ext;
  final String format;
  final String platform;
  final String color;

  const PluginExtension({
    required this.ext,
    required this.format,
    required this.platform,
    required this.color,
  });

  factory PluginExtension.fromJson(Map<String, dynamic> json) =>
      PluginExtension(
        ext: json['ext'] as String? ?? '',
        format: json['format'] as String? ?? '',
        platform: json['platform'] as String? ?? '',
        color: json['color'] as String? ?? '#7a8a9a',
      );

  Map<String, dynamic> toJson() => {
        'ext': ext,
        'format': format,
        'platform': platform,
        'color': color,
      };
}

/// Publisher / trust metadata. Drives the "verified" badge in the store UI.
class PluginPublisher {
  final String id;
  final String name;
  final bool verified;

  const PluginPublisher({
    required this.id,
    required this.name,
    this.verified = false,
  });

  /// Convenience for legacy manifests that only carried a free-form author.
  factory PluginPublisher.legacy(String author) => PluginPublisher(
        id: _slugify(author),
        name: author.isEmpty ? 'Unknown' : author,
        verified: false,
      );

  factory PluginPublisher.fromJson(Map<String, dynamic> json) =>
      PluginPublisher(
        id: json['id'] as String? ?? '',
        name: json['name'] as String? ?? '',
        verified: json['verified'] as bool? ?? false,
      );

  Map<String, dynamic> toJson() => {
        'id': id,
        'name': name,
        'verified': verified,
      };

  static String _slugify(String value) {
    final lowered =
        value.toLowerCase().replaceAll(RegExp(r'[^a-z0-9_-]+'), '-');
    return lowered.replaceAll(RegExp(r'^-+|-+$'), '');
  }
}

/// One choice in a dropdown.
class PluginUiOption {
  final String value;
  final String label;

  const PluginUiOption({required this.value, required this.label});

  factory PluginUiOption.fromJson(Map<String, dynamic> json) => PluginUiOption(
        value: json['value'] as String? ?? '',
        label: json['label'] as String? ?? '',
      );

  Map<String, dynamic> toJson() => {'value': value, 'label': label};
}

/// A declarative control in a plugin action form.
class PluginUiElement {
  final String type;
  final String id;
  final String label;
  final String description;
  final bool required;
  final bool multiple;
  final String mode;
  final List<String> extensions;
  final List<PluginUiOption> options;
  final String defaultValue;
  final bool defaultBool;
  final String placeholder;
  final String action;
  final bool primary;
  final String text;

  const PluginUiElement({
    required this.type,
    this.id = '',
    this.label = '',
    this.description = '',
    this.required = false,
    this.multiple = false,
    this.mode = '',
    this.extensions = const [],
    this.options = const [],
    this.defaultValue = '',
    this.defaultBool = false,
    this.placeholder = '',
    this.action = '',
    this.primary = false,
    this.text = '',
  });

  factory PluginUiElement.fromJson(Map<String, dynamic> json) =>
      PluginUiElement(
        type: json['type'] as String? ?? '',
        id: json['id'] as String? ?? '',
        label: json['label'] as String? ?? '',
        description: json['description'] as String? ?? '',
        required: json['required'] as bool? ?? false,
        multiple: json['multiple'] as bool? ?? false,
        mode: json['mode'] as String? ?? '',
        extensions: (json['extensions'] as List<dynamic>? ?? [])
            .whereType<String>()
            .toList(),
        options: (json['options'] as List<dynamic>? ?? [])
            .whereType<Map<String, dynamic>>()
            .map(PluginUiOption.fromJson)
            .toList(),
        defaultValue:
            json['default'] is String ? json['default'] as String : '',
        defaultBool: json['default'] is bool ? json['default'] as bool : false,
        placeholder: json['placeholder'] as String? ?? '',
        action: json['action'] as String? ?? '',
        primary: json['primary'] as bool? ?? false,
        text: json['text'] as String? ?? '',
      );

  Map<String, dynamic> toJson() => {
        'type': type,
        if (id.isNotEmpty) 'id': id,
        if (label.isNotEmpty) 'label': label,
        if (description.isNotEmpty) 'description': description,
        if (required) 'required': true,
        if (multiple) 'multiple': true,
        if (mode.isNotEmpty) 'mode': mode,
        if (extensions.isNotEmpty) 'extensions': extensions,
        if (options.isNotEmpty)
          'options': options.map((o) => o.toJson()).toList(),
        if (defaultValue.isNotEmpty) 'default': defaultValue,
        if (defaultBool) 'default': true,
        if (placeholder.isNotEmpty) 'placeholder': placeholder,
        if (action.isNotEmpty) 'action': action,
        if (primary) 'primary': true,
        if (text.isNotEmpty) 'text': text,
      };
}

class PluginUiSection {
  final String title;
  final String description;
  final List<PluginUiElement> elements;

  const PluginUiSection({
    this.title = '',
    this.description = '',
    this.elements = const [],
  });

  factory PluginUiSection.fromJson(Map<String, dynamic> json) =>
      PluginUiSection(
        title: json['title'] as String? ?? '',
        description: json['description'] as String? ?? '',
        elements: (json['elements'] as List<dynamic>? ?? [])
            .whereType<Map<String, dynamic>>()
            .map(PluginUiElement.fromJson)
            .toList(),
      );

  Map<String, dynamic> toJson() => {
        if (title.isNotEmpty) 'title': title,
        if (description.isNotEmpty) 'description': description,
        'elements': elements.map((e) => e.toJson()).toList(),
      };
}

class PluginUiTab {
  final String id;
  final String label;
  final String description;
  final List<PluginUiSection> sections;

  const PluginUiTab({
    required this.id,
    required this.label,
    this.description = '',
    this.sections = const [],
  });

  factory PluginUiTab.fromJson(Map<String, dynamic> json) => PluginUiTab(
        id: json['id'] as String? ?? '',
        label: json['label'] as String? ?? '',
        description: json['description'] as String? ?? '',
        sections: (json['sections'] as List<dynamic>? ?? [])
            .whereType<Map<String, dynamic>>()
            .map(PluginUiSection.fromJson)
            .toList(),
      );

  Map<String, dynamic> toJson() => {
        'id': id,
        'label': label,
        if (description.isNotEmpty) 'description': description,
        'sections': sections.map((s) => s.toJson()).toList(),
      };
}

class PluginUi {
  final String title;
  final String description;
  final List<PluginUiTab> tabs;

  const PluginUi(
      {this.title = '', this.description = '', this.tabs = const []});

  factory PluginUi.fromJson(Map<String, dynamic> json) => PluginUi(
        title: json['title'] as String? ?? '',
        description: json['description'] as String? ?? '',
        tabs: (json['tabs'] as List<dynamic>? ?? [])
            .whereType<Map<String, dynamic>>()
            .map(PluginUiTab.fromJson)
            .toList(),
      );

  Map<String, dynamic> toJson() => {
        if (title.isNotEmpty) 'title': title,
        if (description.isNotEmpty) 'description': description,
        'tabs': tabs.map((t) => t.toJson()).toList(),
      };
}

/// A separately-runnable action, each with its own execution descriptor.
class PluginAction {
  final String id;
  final String label;
  final String description;
  final List<PluginRoute> routes;
  final PluginExecution execution;

  const PluginAction({
    required this.id,
    this.label = '',
    this.description = '',
    this.routes = const [],
    this.execution = const PluginExecution(),
  });

  factory PluginAction.fromJson(Map<String, dynamic> json) => PluginAction(
        id: json['id'] as String? ?? '',
        label: json['label'] as String? ?? '',
        description: json['description'] as String? ?? '',
        routes: (json['routes'] as List<dynamic>? ?? [])
            .whereType<Map<String, dynamic>>()
            .map(PluginRoute.fromJson)
            .toList(),
        execution: json['execution'] is Map<String, dynamic>
            ? PluginExecution.fromJson(
                json['execution'] as Map<String, dynamic>)
            : const PluginExecution(),
      );

  Map<String, dynamic> toJson() => {
        'id': id,
        if (label.isNotEmpty) 'label': label,
        if (description.isNotEmpty) 'description': description,
        'execution': execution.toJson(),
        if (routes.isNotEmpty) 'routes': routes.map((r) => r.toJson()).toList(),
      };
}

/// The complete, validated plugin manifest.
class PluginManifest {
  final int schemaVersion;
  final String id;
  final String name;
  final SemVer version;
  final SemVer? minCoreVersion;
  final String description;
  final PluginPublisher publisher;
  final List<PluginRoute> routes;

  /// Top-level execution used by v1/v2 manifests and v3 single-execution plugins.
  final PluginExecution execution;

  /// Whether [execution] is present in the manifest. v3 action-only plugins
  /// leave this false and carry their executions in [actions].
  final bool hasExecution;

  /// Independently-runnable actions (v3).
  final List<PluginAction> actions;

  /// Inline UI descriptor (v3).
  final PluginUi? ui;

  /// Relative path to a UI sidecar, when the manifest uses `"ui": "ui.json"`.
  final String uiFile;

  final List<PluginExtension> extensions;

  /// Storefront category (e.g. `Nintendo`, `Utility`). Free-form: the store
  /// filters on a fixed set but a manifest is never rejected for an unknown
  /// value, so third-party categories keep loading.
  final String category;

  const PluginManifest({
    this.schemaVersion = kPluginSchemaVersion,
    required this.id,
    required this.name,
    required this.version,
    required this.minCoreVersion,
    this.description = '',
    required this.publisher,
    this.routes = const [],
    this.execution = const PluginExecution(),
    this.hasExecution = true,
    this.actions = const [],
    this.ui,
    this.uiFile = '',
    this.extensions = const [],
    this.category = '',
  });

  /// Builds a manifest from JSON, accepting both the current schema and the
  /// legacy v1 layout (`binaries` + `conversions` + `command` template +
  /// `author`). Legacy fields are normalised into the new model so existing
  /// `.orplug` archives keep loading.
  factory PluginManifest.fromJson(Map<String, dynamic> json) {
    final rawPublisher = json['publisher'] as Map<String, dynamic>?;
    final publisher = rawPublisher != null
        ? PluginPublisher.fromJson(rawPublisher)
        : PluginPublisher.legacy(json['author'] as String? ?? '');

    final rawExtensions = json['extensions'] as List<dynamic>? ?? [];
    final extensions = rawExtensions
        .whereType<Map<String, dynamic>>()
        .map(PluginExtension.fromJson)
        .toList();

    final rawRoutes = json['routes'] as List<dynamic>?;
    final rawExecution = json['execution'] as Map<String, dynamic>?;
    final rawActions = json['actions'] as List<dynamic>?;
    final rawUi = json['ui'];
    final structured = rawRoutes != null ||
        rawExecution != null ||
        rawActions != null ||
        ((json['schemaVersion'] as num?)?.toInt() ?? 0) >= 2;

    if (structured) {
      PluginUi? ui;
      var uiFile = '';
      if (rawUi is Map<String, dynamic>) {
        ui = PluginUi.fromJson(rawUi);
      } else if (rawUi is String) {
        uiFile = rawUi;
      }
      return PluginManifest(
        schemaVersion:
            (json['schemaVersion'] as num?)?.toInt() ?? kPluginSchemaVersion,
        id: json['id'] as String? ?? '',
        name: json['name'] as String? ?? '',
        version: SemVer.tryParse(json['version'] as String? ?? '') ??
            const SemVer(0, 0, 0),
        minCoreVersion: SemVer.tryParseLoose(json['minCoreVersion'] as String?),
        description: json['description'] as String? ?? '',
        publisher: publisher,
        routes: (rawRoutes ?? const [])
            .whereType<Map<String, dynamic>>()
            .map(PluginRoute.fromJson)
            .toList(),
        execution: rawExecution != null
            ? PluginExecution.fromJson(rawExecution)
            : const PluginExecution(),
        hasExecution: rawExecution != null,
        actions: (rawActions ?? const [])
            .whereType<Map<String, dynamic>>()
            .map(PluginAction.fromJson)
            .toList(),
        ui: ui,
        uiFile: uiFile,
        extensions: extensions,
        category: json['category'] as String? ?? '',
      );
    }

    return PluginManifest._fromLegacy(json, publisher, extensions);
  }

  factory PluginManifest._fromLegacy(
    Map<String, dynamic> json,
    PluginPublisher publisher,
    List<PluginExtension> extensions,
  ) {
    final rawBinaries = json['binaries'] as Map<String, dynamic>? ?? {};
    final environments = rawBinaries.map(
      (k, v) => MapEntry(
        k,
        PluginEnvironment.fromJson(v as Map<String, dynamic>? ?? {}),
      ),
    );

    final rawConversions = json['conversions'] as List<dynamic>? ?? [];
    final routes = <PluginRoute>[];
    final legacyArgs = <PluginArg>[];
    final seenKinds = <PluginArgKind>{};

    for (final raw in rawConversions.whereType<Map<String, dynamic>>()) {
      routes.add(PluginRoute(
        from: (raw['from'] as String? ?? '').toUpperCase(),
        to: (raw['to'] as String? ?? '').toUpperCase(),
      ));
    }

    final template = rawConversions
        .whereType<Map<String, dynamic>>()
        .map((c) => c['command'] as String? ?? '')
        .firstWhere((c) => c.isNotEmpty, orElse: () => '');

    if (template.isNotEmpty) {
      for (final token in _tokenizeLegacyTemplate(template)) {
        final arg = _legacyTokenToArg(token);
        if (arg.kind != PluginArgKind.literal && !seenKinds.add(arg.kind)) {
          continue;
        }
        legacyArgs.add(arg);
      }
    }

    return PluginManifest(
      schemaVersion: 1,
      id: json['id'] as String? ?? '',
      name: json['name'] as String? ?? '',
      version: SemVer.tryParse(json['version'] as String? ?? '') ??
          const SemVer(0, 0, 0),
      minCoreVersion: SemVer.tryParseLoose(json['minCoreVersion'] as String?),
      description: json['description'] as String? ?? '',
      publisher: publisher,
      routes: routes,
      execution: PluginExecution(
        environments: environments,
        args: legacyArgs,
      ),
      hasExecution: true,
      extensions: extensions,
      category: json['category'] as String? ?? '',
    );
  }

  /// Tokenises a legacy command template on whitespace, honouring single and
  /// double quotes. Used only for *migration*, never for execution.
  static List<String> _tokenizeLegacyTemplate(String template) {
    final tokens = <String>[];
    final buffer = StringBuffer();
    var inDouble = false;
    var inSingle = false;
    for (var i = 0; i < template.length; i++) {
      final ch = template[i];
      if (ch == '"' && !inSingle) {
        inDouble = !inDouble;
      } else if (ch == "'" && !inDouble) {
        inSingle = !inSingle;
      } else if (ch == ' ' && !inDouble && !inSingle) {
        if (buffer.isNotEmpty) {
          tokens.add(buffer.toString());
          buffer.clear();
        }
      } else {
        buffer.write(ch);
      }
    }
    if (buffer.isNotEmpty) tokens.add(buffer.toString());
    return tokens;
  }

  static PluginArg _legacyTokenToArg(String token) {
    switch (token) {
      case '{bin}':
        return const PluginArg(kind: PluginArgKind.executable);
      case '{in}':
        return const PluginArg(kind: PluginArgKind.input);
      case '{out}':
        return const PluginArg(kind: PluginArgKind.output);
      case '{outdir}':
        return const PluginArg(kind: PluginArgKind.outputDir);
      case '{cue}':
      case '{out_cue}':
        return const PluginArg(kind: PluginArgKind.cue);
      default:
        return PluginArg(kind: PluginArgKind.literal, value: token);
    }
  }

  Map<String, dynamic> toJson() => {
        'schemaVersion': schemaVersion,
        'id': id,
        'name': name,
        'version': version.toString(),
        'minCoreVersion': minCoreVersion?.toString() ?? '',
        'description': description,
        'publisher': publisher.toJson(),
        'routes': routes.map((r) => r.toJson()).toList(),
        if (hasExecution) 'execution': execution.toJson(),
        if (actions.isNotEmpty)
          'actions': actions.map((a) => a.toJson()).toList(),
        if (ui != null)
          'ui': ui!.toJson()
        else if (uiFile.isNotEmpty)
          'ui': uiFile,
        'extensions': extensions.map((e) => e.toJson()).toList(),
        if (category.isNotEmpty) 'category': category,
      };

  /// Publisher display name; kept for UI code that predates the publisher model.
  String get author => publisher.name;

  /// Legacy alias for [execution.environments].
  Map<String, PluginEnvironment> get binaries => execution.environments;

  /// Legacy alias for [routes].
  List<PluginRoute> get conversions => routes;

  PluginEnvironment? get currentPlatformBinary => execution.currentEnvironment;

  /// Every execution the manifest declares, including per-action executions.
  List<PluginExecution> get executions => [
        if (hasExecution) execution,
        for (final action in actions) action.execution,
      ];

  PluginAction? findAction(String actionId) {
    for (final action in actions) {
      if (action.id == actionId) return action;
    }
    return null;
  }

  /// Full structural validation. Returns an empty list when the manifest is
  /// valid; otherwise one human-readable message per problem.
  List<String> validate() {
    final errors = <String>[];

    if (schemaVersion > kPluginSchemaVersion) {
      errors.add(
          'Plugin "schemaVersion" $schemaVersion is newer than this build supports ($kPluginSchemaVersion).');
    }

    if (id.trim().isEmpty) {
      errors.add('Plugin "id" is required.');
    } else if (!kPluginIdPattern.hasMatch(id)) {
      errors.add(
          'Plugin "id" must match ^[a-z0-9_-]+\$ (lowercase letters, digits, "_" or "-").');
    }

    if (name.trim().isEmpty) {
      errors.add('Plugin "name" is required.');
    }

    if (version.major == 0 &&
        version.minor == 0 &&
        version.patch == 0 &&
        version.toString() != '0.0.0') {
      errors.add('Plugin "version" must be a valid SemVer (e.g. "1.2.0").');
    }

    if (publisher.id.trim().isEmpty) {
      errors.add('Plugin "publisher.id" is required.');
    }

    if (schemaVersion >= 3) {
      if (hasExecution && actions.isNotEmpty) {
        errors.add(
            'Plugin must declare either "execution" or "actions", not both.');
      } else if (!hasExecution && actions.isEmpty) {
        errors.add(
            'Plugin must declare either "execution" or a non-empty "actions" array.');
      }
    } else if (!hasExecution) {
      errors.add('Plugin "execution" is required.');
    }

    final actionIds = <String>{};
    if (hasExecution) {
      _validateExecution(execution, 'Plugin "execution"', errors);
    }
    for (final action in actions) {
      final label = 'Action "${action.id}"';
      if (!RegExp(r'^[a-z][a-z0-9_-]*$').hasMatch(action.id)) {
        errors.add(
            'Action id must match ^[a-z][a-z0-9_-]*\$ (got "${action.id}").');
      }
      if (!actionIds.add(action.id)) {
        errors.add('Duplicate action id "${action.id}".');
      }
      _validateExecution(action.execution, '$label execution', errors);
      for (final route in action.routes) {
        if (route.from.trim().isEmpty || route.to.trim().isEmpty) {
          errors.add('$label route "from"/"to" must not be empty.');
        }
      }
    }

    final elementIds = <String>{};
    final tabIds = <String>{};
    if (ui != null) {
      if (ui!.tabs.isEmpty) {
        errors.add('Plugin "ui.tabs" must contain at least one tab.');
      }
      for (final tab in ui!.tabs) {
        if (!RegExp(r'^[a-z][a-z0-9_-]*$').hasMatch(tab.id)) {
          errors.add(
              'UI tab id must match ^[a-z][a-z0-9_-]*\$ (got "${tab.id}").');
        }
        if (!tabIds.add(tab.id)) {
          errors.add('Duplicate UI tab id "${tab.id}".');
        }
        if (tab.label.trim().isEmpty) {
          errors.add('UI tab "${tab.id}" is missing a label.');
        }
        if (tab.sections.isEmpty) {
          errors.add('UI tab "${tab.id}" must contain a section.');
        }
        for (final section in tab.sections) {
          if (section.elements.isEmpty) {
            errors.add('UI tab "${tab.id}" has an empty section.');
          }
          for (final element in section.elements) {
            const types = {
              'filePicker',
              'folderPicker',
              'dropdown',
              'checkbox',
              'textField',
              'button',
              'note',
            };
            if (!types.contains(element.type)) {
              errors.add('UI element has unknown type "${element.type}".');
            }
            if (element.id.isNotEmpty) {
              if (!RegExp(r'^[a-z][a-z0-9_]*$').hasMatch(element.id)) {
                errors.add(
                    'UI element id must match ^[a-z][a-z0-9_]*\$ (got "${element.id}").');
              }
              if (!elementIds.add(element.id)) {
                errors.add('Duplicate UI element id "${element.id}".');
              }
            }
            if (element.type != 'note' && element.id.trim().isEmpty) {
              errors.add(
                  'UI element of type "${element.type}" is missing an id.');
            }
            if (element.type != 'note' && element.label.trim().isEmpty) {
              errors.add('UI element "${element.id}" is missing a label.');
            }
            if (element.type == 'dropdown' && element.options.isEmpty) {
              errors.add('UI dropdown "${element.id}" must declare options.');
            }
            if (element.type == 'button' && element.action.isEmpty) {
              errors.add('UI button "${element.id}" is missing an action.');
            }
            if (element.type == 'button' &&
                element.action.isNotEmpty &&
                !actionIds.contains(element.action)) {
              errors.add(
                  'UI button "${element.id}" references unknown action "${element.action}".');
            }
            if (element.type == 'note' && element.text.isEmpty) {
              errors.add('UI note is missing text.');
            }
          }
        }
      }
    }

    // A sidecar UI is loaded by the host before execution; field references
    // cannot be resolved until then.
    if (ui != null || uiFile.isEmpty) {
      for (final exec in executions) {
        for (final arg in exec.args) {
          if ((arg.kind == PluginArgKind.field ||
                  arg.kind == PluginArgKind.fieldList) &&
              arg.field.isNotEmpty &&
              !elementIds.contains(arg.field)) {
            errors.add(
                'Plugin execution references unknown UI field "${arg.field}".');
          }
        }
      }
    }

    for (final route in routes) {
      if (route.from.trim().isEmpty || route.to.trim().isEmpty) {
        errors.add('Plugin route "from"/"to" must not be empty.');
      }
    }

    for (final ext in extensions) {
      if (ext.ext.trim().isEmpty) {
        errors.add('Extension "ext" cannot be empty.');
      }
      if (ext.format.trim().isEmpty) {
        errors.add('Extension "format" cannot be empty.');
      }
    }

    return errors;
  }

  void _validateExecution(
    PluginExecution exec,
    String label,
    List<String> errors,
  ) {
    if (exec.kind == PluginExecutionKind.library) {
      errors.add('$label uses unsupported execution kind "library".');
      return;
    }
    if (exec.kind == PluginExecutionKind.process) {
      if (exec.environments.isEmpty) {
        errors.add(
            '$label.environments must declare at least one platform binary.');
      }
      if (exec.args.isEmpty) {
        errors.add('$label.args must contain at least one argument.');
      } else if (schemaVersion >= 3 &&
          exec.args.first.kind != PluginArgKind.executable) {
        errors.add('$label.args must start with an "executable" argument.');
      }
      exec.environments.forEach((key, env) {
        if (env.executable.trim().isEmpty) {
          errors.add('Plugin binary for "$key" is missing an "executable".');
        } else if (_isUnsafeRelativePath(env.executable)) {
          errors.add(
              'Plugin binary for "$key" must be a relative path inside the plugin (got "${env.executable}").');
        }
        if (env.sha256.trim().isEmpty) {
          errors
              .add('Plugin binary for "$key" is missing a "sha256" checksum.');
        } else if (!_isHex64(env.sha256)) {
          errors.add(
              'Plugin binary for "$key" has a malformed "sha256" (expected 64 hex chars).');
        }
      });
    } else if (exec.kind == PluginExecutionKind.python) {
      if (exec.runtime.name != 'python') {
        errors.add('$label.runtime.name must be "python".');
      }
      if (exec.entrypoint.trim().isEmpty ||
          _isUnsafeRelativePath(exec.entrypoint)) {
        errors.add(
            '$label.entrypoint must be a relative path inside the plugin.');
      } else if (!exec.entrypoint.toLowerCase().endsWith('.py')) {
        errors.add('$label.entrypoint must end in .py.');
      }
    } else if (exec.kind == PluginExecutionKind.javascript) {
      if (exec.runtime.name != 'node' && exec.runtime.name != 'quickjs') {
        errors.add('$label.runtime.name must be "node" or "quickjs".');
      }
      final lower = exec.entrypoint.toLowerCase();
      if (exec.entrypoint.trim().isEmpty ||
          _isUnsafeRelativePath(exec.entrypoint)) {
        errors.add(
            '$label.entrypoint must be a relative path inside the plugin.');
      } else if (!lower.endsWith('.js') &&
          !lower.endsWith('.mjs') &&
          !lower.endsWith('.cjs')) {
        errors.add('$label.entrypoint must end in .js, .mjs or .cjs.');
      }
    } else if (exec.kind == PluginExecutionKind.wasm) {
      if (exec.module.trim().isEmpty || _isUnsafeRelativePath(exec.module)) {
        errors.add('$label.module must be a relative path inside the plugin.');
      } else if (!exec.module.toLowerCase().endsWith('.wasm')) {
        errors.add('$label.module must end in .wasm.');
      }
    }

    if (exec.kind != PluginExecutionKind.process) {
      for (final arg in exec.args) {
        if (arg.kind == PluginArgKind.executable) {
          errors.add('$label must not use the "executable" argument kind.');
          break;
        }
      }
    }

    if (exec.successExitCodes.isEmpty) {
      errors.add('$label.successExitCodes must not be empty.');
    }

    const permissions = {
      'fs.read:input',
      'fs.read:plugin',
      'fs.write:output',
      'fs.write:plugin',
      'net:download',
      'process:spawn',
    };
    final seenPermissions = <String>{};
    for (final permission in exec.permissions) {
      if (!permissions.contains(permission)) {
        errors.add('$label has unknown permission "$permission".');
      }
      if (!seenPermissions.add(permission)) {
        errors.add('$label lists duplicate permission "$permission".');
      }
    }
    if (exec.limits.wallClockSeconds < 0 ||
        exec.limits.cpuSeconds < 0 ||
        exec.limits.memoryMb < 0) {
      errors.add('$label.limits values must be non-negative.');
    } else if (exec.limits.memoryMb > 0 && exec.limits.memoryMb < 16) {
      errors.add('$label.limits.memoryMb must be at least 16.');
    }

    for (var i = 0; i < exec.args.length; i++) {
      final arg = exec.args[i];
      if (arg.kind == PluginArgKind.literal && arg.value.isEmpty) {
        errors.add('$label.args contains an empty literal.');
      }
      if (arg.kind == PluginArgKind.executable && i != 0) {
        errors.add(
            '$label.args may only use the "executable" token as its first argument.');
      }
      if ((arg.kind == PluginArgKind.field ||
              arg.kind == PluginArgKind.fieldList) &&
          arg.field.isEmpty) {
        errors
            .add('$label.args ${arg.kind.name} requires a non-empty "field".');
      }
    }
  }

  /// True when every execution the manifest declares can run on this host.
  bool get supportsHostPlatform {
    final all = executions;
    return all.isNotEmpty && all.every((e) => e.supportsCurrentPlatform);
  }

  static bool _isUnsafeRelativePath(String path) {
    if (path.trim().isEmpty) return true;
    if (path.startsWith('/') || path.startsWith('\\')) return true;
    if (RegExp(r'^[a-zA-Z]:').hasMatch(path)) return true; // Windows drive
    final segments = path.split(RegExp(r'[\\/]+'));
    return segments.contains('..');
  }

  static bool _isHex64(String value) =>
      RegExp(r'^[0-9a-fA-F]{64}$').hasMatch(value.trim());
}

/// Resolves the host platform key used to select a plugin binary, e.g.
/// `linux_x64`, `linux_arm64`, `macos_arm64`, `macos_x64`, `windows_x64`.
String currentPlatformKey() {
  if (Platform.isWindows) {
    return _isArm64() ? 'windows_arm64' : 'windows_x64';
  } else if (Platform.isLinux) {
    return _isArm64() ? 'linux_arm64' : 'linux_x64';
  } else if (Platform.isMacOS) {
    return _isArm64() ? 'macos_arm64' : 'macos_x64';
  } else if (Platform.isAndroid) {
    return _isArm64() ? 'android_arm64' : 'android_x64';
  }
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
