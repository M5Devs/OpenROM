# `.orplug` manifest (schema v3)

OpenROM plugins are ZIP archives with a `plugin.json` manifest. Schema v3 adds
declarative actions, inline/sidecar UI and non-process execution runtimes while
keeping v1 and v2 manifests loadable.

## Minimal v3 manifest

```json
{
  "schemaVersion": 3,
  "id": "3ds-decryptor",
  "name": "3DS Decryptor",
  "version": "0.1.0",
  "minCoreVersion": "4.2.0",
  "publisher": { "id": "example", "name": "Example" },
  "actions": [
    {
      "id": "decrypt",
      "label": "Decrypt",
      "routes": [{ "from": "3DS", "to": "3DS-DECRYPTED" }],
      "execution": {
        "kind": "process",
        "environments": {
          "linux_x64": { "executable": "bin/3ds-decryptor", "sha256": "..." }
        },
        "args": [
          { "kind": "executable" },
          { "kind": "field", "field": "input" },
          { "kind": "field", "field": "outdir" }
        ],
        "successExitCodes": [0]
      }
    }
  ],
  "ui": "3ds-decryptor.ui.json"
}
```

A v3 manifest declares **either** a top-level `execution` **or** a non-empty
`actions` array. Action ids must be unique and match `^[a-z][a-z0-9_-]*$`.
`ui` may be an inline object or a relative sidecar path (for example
`<id>.ui.json`). The sidecar is loaded before validation and execution.

A top-level execution is run through the synthetic action id `default`. This is
what the GUI uses when a v3 manifest has no `actions` array.

## Running from the GUI

The installed-plugin card exposes a **Run** button for v3 manifests. OpenROM
loads the resolved UI, renders each tab/section/element, validates required
fields, and calls `openrom_run_plugin_action()` with the collected values.
Progress and process output stream back into the dialog. Script plugins show a
trust warning because their code runs outside the native sandbox.

## Execution kinds

| `kind` | Fields | Notes |
| --- | --- | --- |
| `process` | `environments`, `args`, `successExitCodes`, `timeoutSeconds` | Native binary selected by host platform. Paths and SHA-256 are verified. |
| `python` | `runtime`, `entrypoint`, `args`, `limits`, `permissions` | Runs through the host `python3` (or `OPENROM_PYTHON`). |
| `javascript` | `runtime`, `entrypoint`, `args`, `limits`, `permissions` | Runs through Node.js or QuickJS (`OPENROM_NODE` / `OPENROM_QJS`). |
| `wasm` | `module`, `imports`, `args`, `limits`, `permissions` | Manifest parsing/validation is supported; this build does not execute Wasm. |

Process arguments use `executable`, `literal`, `input`, `output`, `outputDir`,
`cue`, `field` and `fieldList`. Script and Wasm executions must not use
`executable`; they receive the entrypoint/module through the runtime.

## UI elements

Tabs contain sections, and sections contain elements:

- `filePicker` (`mode`: `open` or `save`, `extensions`, `multiple`)
- `folderPicker`
- `dropdown` (`options`: `{ "value", "label" }`)
- `checkbox`
- `textField` (`default`, `placeholder`)
- `button` (`action`, `primary`)
- `note` (`text`)

Every `field` / `fieldList` argument must reference a UI element id. A
`button.action` must reference an action id. Sidecar UI validation is deferred
until the sidecar has been loaded.

## Compatibility and security

- `schemaVersion` 1 (`binaries`, `conversions`, `command`, `author`) and 2
  (`routes`, `execution`) continue to parse and execute.
- Process executables must stay inside the plugin directory and are checked
  against their declared SHA-256 before launch.
- Unknown permissions and unsafe relative paths are rejected during validation.
- A manifest may not declare both a top-level execution and actions in v3.
- Duplicate permissions, blank action labels, and `memoryMb` values between 1
  and 15 are rejected.
- Runtime discovery uses `OPENROM_PYTHON`, `OPENROM_NODE` and `OPENROM_QJS`;
  missing runtimes fail with an actionable error instead of a generic launch
  failure.

## CLI

```bash
openrom --plugin-validate /path/to/plugin-directory
openrom --plugin-pack /path/to/plugin-directory
```

`--plugin-validate` loads `<id>.ui.json` sidecars automatically.
