// OpenROM — Universal ROM Compression Suite
// M5 Dev | GPL v3

import 'dart:convert';

import 'package:flutter_test/flutter_test.dart';
import 'package:gui/core/plugin/plugin_manifest.dart';

/// These tests cover the *view* only: the JSON shapes here are what
/// `PluginManifest::to_json()` emits after the core has parsed, normalised and
/// validated a manifest. Schema rules, legacy migration and SemVer live in
/// `core/src/plugin.cpp` and are covered by `core/tests/test_plugin.cpp`.

PluginManifest _manifest(String raw) =>
    PluginManifest.fromJson(jsonDecode(raw) as Map<String, dynamic>);

void main() {
  test('reads v3 actions, routes and inline UI', () {
    final manifest = _manifest('''
    {
      "schemaVersion": 3,
      "id": "3ds-decryptor",
      "name": "3DS Decryptor",
      "version": "0.1.0",
      "minCoreVersion": "4.2.0",
      "publisher": {"id": "example", "name": "Example", "verified": true},
      "actions": [
        {
          "id": "decrypt",
          "label": "Decrypt",
          "routes": [{"from": "3DS", "to": "3DS-DECRYPTED"}],
          "execution": {
            "kind": "process",
            "environments": {"linux_x64": {"executable": "bin/tool", "sha256": "aa"}},
            "args": [
              {"kind": "executable"},
              {"kind": "field", "field": "input"}
            ],
            "successExitCodes": [0],
            "timeoutSeconds": 1800
          }
        }
      ],
      "ui": {
        "title": "3DS Decryptor",
        "tabs": [{
          "id": "main",
          "label": "3DS",
          "sections": [{
            "title": "Options",
            "elements": [
              {"type": "dropdown", "id": "verbosity", "label": "Logging", "default": "--verbose",
               "options": [{"value": "--verbose", "label": "Verbose"}]},
              {"type": "checkbox", "id": "verify", "label": "Verify", "default": true},
              {"type": "note", "text": "Needs boot9.bin."}
            ]
          }]
        }]
      }
    }
    ''');

    expect(manifest.schemaVersion, 3);
    expect(manifest.id, '3ds-decryptor');
    expect(manifest.version, '0.1.0');
    expect(manifest.minCoreVersion, '4.2.0');
    expect(manifest.hasExecution, isFalse);
    expect(manifest.actions, hasLength(1));
    expect(manifest.actions.single.routes.single.to, '3DS-DECRYPTED');
    expect(manifest.actions.single.execution.timeoutSeconds, 1800);
    expect(
        manifest.actions.single.execution.environments['linux_x64']!.executable,
        'bin/tool');

    final elements = manifest.ui!.tabs.single.sections.single.elements;
    expect(elements, hasLength(3));
    expect(elements.first.defaultValue, '--verbose');
    expect(elements.first.options.single.label, 'Verbose');
    expect(elements[1].defaultBool, isTrue);
    expect(elements.last.text, 'Needs boot9.bin.');

    // Publisher, author alias and the "every execution" view the panel uses.
    expect(manifest.publisher.verified, isTrue);
    expect(manifest.author, 'Example');
    expect(manifest.executions, hasLength(1));
  });

  test('reads the inline UI the core resolved from a sidecar', () {
    final manifest = _manifest('''
    {
      "schemaVersion": 3,
      "id": "xbtools-routing",
      "name": "XBTools",
      "version": "0.2.0",
      "publisher": {"id": "example", "name": "Example"},
      "routes": [{"from": "XISO", "to": "ZAR"}],
      "actions": [{
        "id": "to-zar",
        "execution": {
          "kind": "process",
          "environments": {"linux_x64": {"executable": "bin/xbtools"}},
          "args": [{"kind": "executable"}],
          "successExitCodes": [0, 2]
        }
      }],
      "ui": {"tabs": [{"id": "main", "label": "Main", "sections": [{"elements": []}]}]}
    }
    ''');

    // The core inlines `ui.json` into `ui`; the view never sees a file path.
    expect(manifest.ui, isNotNull);
    expect(manifest.ui!.tabs.single.label, 'Main');
    expect(manifest.actions.single.execution.successExitCodes, [0, 2]);
  });

  test('reads python and wasm executions', () {
    final python = _manifest('''
    {
      "schemaVersion": 3,
      "id": "nkit-verify",
      "name": "NKit Verify",
      "version": "0.1.0",
      "publisher": {"id": "example", "name": "Example"},
      "execution": {
        "kind": "python",
        "runtime": {"name": "python", "version": ">=3.11"},
        "entrypoint": "scripts/verify.py",
        "args": [{"kind": "input"}, {"kind": "output"}],
        "permissions": ["fs.read:input", "fs.write:output"],
        "limits": {"wallClockSeconds": 300, "memoryMb": 512}
      }
    }
    ''');
    expect(python.execution.kind, PluginExecutionKind.python);
    expect(python.execution.runtime.version, '>=3.11');
    expect(python.execution.entrypoint, 'scripts/verify.py');
    expect(python.execution.limits.memoryMb, 512);

    final wasm = _manifest('''
    {
      "schemaVersion": 3,
      "id": "crc32-check",
      "name": "CRC32 Check",
      "version": "0.1.0",
      "publisher": {"id": "example", "name": "Example"},
      "execution": {
        "kind": "wasm",
        "module": "plugin.wasm",
        "imports": ["env.read_chunk"]
      }
    }
    ''');
    expect(wasm.execution.kind, PluginExecutionKind.wasm);
    expect(wasm.execution.module, 'plugin.wasm');
    expect(wasm.execution.imports.single, 'env.read_chunk');
  });

  test('reads a legacy manifest as the core normalises it', () {
    // A v1 archive on disk (binaries + conversions + command template) is
    // converted by the core into this canonical shape before the GUI sees it.
    final legacy = _manifest('''
    {
      "schemaVersion": 1,
      "id": "legacy",
      "name": "Legacy",
      "version": "1.0.0",
      "publisher": {"id": "someone", "name": "Someone"},
      "routes": [{"from": "ISO", "to": "CUE"}],
      "execution": {
        "kind": "process",
        "environments": {"linux_x64": {"executable": "bin/tool", "sha256": "aa"}},
        "args": [
          {"kind": "executable"},
          {"kind": "input"},
          {"kind": "output"}
        ]
      }
    }
    ''');

    expect(legacy.schemaVersion, 1);
    expect(legacy.hasExecution, isTrue);
    expect(legacy.author, 'Someone');
    expect(legacy.routes.single.key, 'ISO->CUE');
    expect(legacy.execution.args.map((a) => a.kind), [
      PluginArgKind.executable,
      PluginArgKind.input,
      PluginArgKind.output,
    ]);
  });

  test('keeps unmodelled fields reachable through the raw map', () {
    final manifest = _manifest('''
    {
      "schemaVersion": 3,
      "id": "future",
      "name": "Future",
      "version": "1.0.0",
      "publisher": {"id": "example", "name": "Example"},
      "execution": {"kind": "wasm", "module": "plugin.wasm"},
      "homepage": "https://example.invalid"
    }
    ''');

    expect(manifest.json['homepage'], 'https://example.invalid');
    expect(manifest.minCoreVersion, isNull);
  });
}
