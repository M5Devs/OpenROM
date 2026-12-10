// OpenROM — Universal ROM Compression Suite
// M5 Dev | GPL v3

import 'dart:convert';

import 'package:flutter_test/flutter_test.dart';
import 'package:gui/core/plugin/plugin_manifest.dart';

String _withPlatform(String raw, String executable, {String sha = ''}) {
  final json = jsonDecode(raw) as Map<String, dynamic>;
  final platform = currentPlatformKey();
  final digest = sha.isEmpty ? 'a' * 64 : sha;
  for (final action in (json['actions'] as List<dynamic>? ?? [])) {
    final execution = (action as Map<String, dynamic>)['execution'];
    if (execution is Map<String, dynamic> && execution['kind'] == 'process') {
      execution['environments'] = {
        platform: {'executable': executable, 'sha256': digest},
      };
    }
  }
  final execution = json['execution'];
  if (execution is Map<String, dynamic> && execution['kind'] == 'process') {
    execution['environments'] = {
      platform: {'executable': executable, 'sha256': digest},
    };
  }
  return jsonEncode(json);
}

void main() {
  test('parses v3 actions, routes and inline UI', () {
    final raw = _withPlatform('''
    {
      "schemaVersion": 3,
      "id": "3ds-decryptor",
      "name": "3DS Decryptor",
      "version": "0.1.0",
      "minCoreVersion": "4.2.0",
      "publisher": {"id": "example", "name": "Example"},
      "actions": [
        {
          "id": "decrypt",
          "label": "Decrypt",
          "routes": [{"from": "3DS", "to": "3DS-DECRYPTED"}],
          "execution": {
            "kind": "process",
            "environments": {},
            "args": [
              {"kind": "executable"},
              {"kind": "field", "field": "input"},
              {"kind": "field", "field": "outdir"},
              {"kind": "field", "field": "verbosity"}
            ],
            "successExitCodes": [0],
            "timeoutSeconds": 1800
          }
        },
        {
          "id": "encrypt",
          "label": "Re-encrypt",
          "routes": [{"from": "3DS-DECRYPTED", "to": "3DS"}],
          "execution": {
            "kind": "process",
            "environments": {},
            "args": [
              {"kind": "executable"},
              {"kind": "field", "field": "input"},
              {"kind": "field", "field": "outdir"}
            ]
          }
        }
      ],
      "ui": {
        "title": "3DS Decryptor",
        "tabs": [{
          "id": "main",
          "label": "3DS",
          "sections": [{
            "title": "Input",
            "elements": [
              {"type": "filePicker", "id": "input", "label": "Image", "required": true},
              {"type": "folderPicker", "id": "outdir", "label": "Output", "required": true}
            ]
          }, {
            "title": "Options",
            "elements": [
              {"type": "dropdown", "id": "verbosity", "label": "Logging", "default": "--verbose", "options": [{"value": "--verbose", "label": "Verbose"}]},
              {"type": "note", "text": "Needs boot9.bin."}
            ]
          }, {
            "title": "Run",
            "elements": [
              {"type": "button", "id": "run_decrypt", "label": "Decrypt", "action": "decrypt", "primary": true},
              {"type": "button", "id": "run_encrypt", "label": "Re-encrypt", "action": "encrypt"}
            ]
          }]
        }]
      }
    }
    ''', 'bin/3ds-decryptor');
    final manifest =
        PluginManifest.fromJson(jsonDecode(raw) as Map<String, dynamic>);
    expect(manifest.schemaVersion, 3);
    expect(manifest.hasExecution, isFalse);
    expect(manifest.actions, hasLength(2));
    expect(manifest.findAction('decrypt')?.routes.single.to, '3DS-DECRYPTED');
    expect(manifest.ui?.tabs.single.sections, hasLength(3));
    expect(manifest.ui?.tabs.single.sections[1].elements.first.defaultValue,
        '--verbose');
    expect(manifest.validate(), isEmpty);
    expect(manifest.supportsHostPlatform, isTrue);
  });

  test('parses v3 UI sidecar path and top-level routes', () {
    final raw = _withPlatform('''
    {
      "schemaVersion": 3,
      "id": "xbtools-routing",
      "name": "XBTools",
      "version": "0.2.0",
      "publisher": {"id": "example", "name": "Example"},
      "routes": [{"from": "XISO", "to": "ZAR"}, {"from": "ZAR", "to": "XISO"}],
      "actions": [
        {
          "id": "to-zar",
          "routes": [{"from": "XISO", "to": "ZAR"}],
          "execution": {
            "kind": "process",
            "environments": {},
            "args": [
              {"kind": "executable"},
              {"kind": "literal", "value": "--zar"},
              {"kind": "field", "field": "input"},
              {"kind": "field", "field": "outdir"}
            ],
            "successExitCodes": [0, 2]
          }
        }
      ],
      "ui": "xbtools-routing.ui.json"
    }
    ''', 'bin/xbtools');
    final manifest =
        PluginManifest.fromJson(jsonDecode(raw) as Map<String, dynamic>);
    expect(manifest.uiFile, 'xbtools-routing.ui.json');
    expect(manifest.ui, isNull);
    expect(manifest.actions.single.execution.successExitCodes, [0, 2]);
    expect(manifest.validate(), isEmpty);
  });

  test('parses v3 python and wasm executions', () {
    final python = PluginManifest.fromJson(jsonDecode('''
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
    ''') as Map<String, dynamic>);
    expect(python.execution.kind, PluginExecutionKind.python);
    expect(python.execution.runtime.version, '>=3.11');
    expect(python.validate(), isEmpty);

    final wasm = PluginManifest.fromJson(jsonDecode('''
    {
      "schemaVersion": 3,
      "id": "crc32-check",
      "name": "CRC32 Check",
      "version": "0.1.0",
      "publisher": {"id": "example", "name": "Example"},
      "execution": {
        "kind": "wasm",
        "module": "plugin.wasm",
        "imports": ["env.read_chunk"],
        "args": [{"kind": "input"}, {"kind": "output"}],
        "permissions": ["fs.read:input", "fs.write:output"],
        "limits": {"wallClockSeconds": 120, "memoryMb": 256}
      }
    }
    ''') as Map<String, dynamic>);
    expect(wasm.execution.kind, PluginExecutionKind.wasm);
    expect(wasm.execution.module, 'plugin.wasm');
    expect(wasm.validate(), isEmpty);
  });

  test('rejects invalid v3 combinations and field references', () {
    final both = PluginManifest.fromJson(jsonDecode('''
    {
      "schemaVersion": 3,
      "id": "both",
      "name": "Both",
      "version": "1.0.0",
      "publisher": {"id": "example", "name": "Example"},
      "execution": {"kind": "wasm", "module": "plugin.wasm"},
      "actions": [{"id": "run", "execution": {"kind": "wasm", "module": "plugin.wasm"}}]
    }
    ''') as Map<String, dynamic>);
    expect(both.validate().join('\n'), contains('not both'));

    final unknownField = PluginManifest.fromJson(jsonDecode('''
    {
      "schemaVersion": 3,
      "id": "unknown-field",
      "name": "Unknown Field",
      "version": "1.0.0",
      "publisher": {"id": "example", "name": "Example"},
      "actions": [{
        "id": "run",
        "execution": {
          "kind": "process",
          "environments": {"linux_x64": {"executable": "bin/tool", "sha256": "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"}},
          "args": [{"kind": "executable"}, {"kind": "field", "field": "missing"}]
        }
      }],
      "ui": {"tabs": [{"id": "main", "label": "Main", "sections": [{"elements": [{"type": "filePicker", "id": "input", "label": "Input"}]}]}]}
    }
    ''') as Map<String, dynamic>);
    expect(unknownField.validate().join('\n'), contains('unknown UI field'));
  });

  test('keeps v1 and v2 manifests working', () {
    final v1 = PluginManifest.fromJson(jsonDecode('''
    {
      "id": "legacy",
      "name": "Legacy",
      "version": "1.0.0",
      "author": "Someone",
      "binaries": {"linux_x64": {"executable": "bin/tool", "sha256": "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"}},
      "conversions": [{"from": "ISO", "to": "CUE", "command": "{bin} {in} {out}"}]
    }
    ''') as Map<String, dynamic>);
    expect(v1.schemaVersion, 1);
    expect(v1.hasExecution, isTrue);
    expect(v1.execution.args, isNotEmpty);
    expect(v1.validate(), isEmpty);

    final v2 = PluginManifest.fromJson(jsonDecode('''
    {
      "schemaVersion": 2,
      "id": "v2",
      "name": "V2",
      "version": "1.0.0",
      "publisher": {"id": "example", "name": "Example"},
      "routes": [{"from": "ISO", "to": "CUE"}],
      "execution": {
        "kind": "process",
        "environments": {"linux_x64": {"executable": "bin/tool", "sha256": "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"}},
        "args": [{"kind": "executable"}, {"kind": "input"}, {"kind": "output"}]
      }
    }
    ''') as Map<String, dynamic>);
    expect(v2.schemaVersion, 2);
    expect(v2.hasExecution, isTrue);
    expect(v2.actions, isEmpty);
    expect(v2.validate(), isEmpty);
  });
}
