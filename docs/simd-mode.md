# SIMD Mode (Turbo CHD)

SIMD Mode is an **opt-in** acceleration path for CHD creation, extraction, and
verification on x86_64. It uses a separately built `chdman-simd` binary and is
never required for a normal OpenROM install.

## What it does

`chdman-simd` is MAME 0.289 `chdman` plus the
[OpenROMs/chdman-simd](https://github.com/OpenROMs/chdman-simd) patchset:

- a triple-buffer pipeline that decompresses upcoming CHD hunks while the
  current hunk is hashed;
- runtime-dispatched AVX2, SHA-NI, SSSE3, and SSE2 SHA-1 paths;
- `zlib-ng` inflate and tuned FLAC/LZMA paths;
- `FILE_FLAG_SEQUENTIAL_SCAN` and a multi-worker I/O queue.

The `.chd` output is byte-identical to standard `chdman`; only throughput
changes. Typical x86_64 gains are up to about 3x.

## Safety and fallback

OpenROM enables SIMD Mode only when all of these are true:

1. SIMD Mode is requested (`--simd` or `"simd": true` in `config.json`);
2. the host architecture is x86_64;
3. an executable `chdman-simd` is actually available.

Otherwise it logs a warning and uses the standard `chdman` binary. This covers
ARM64 hosts, minimal installs, and users who have not installed the optional
binary. CPUs without AVX2 or SHA-NI still use optimized SSE2 code paths inside
the same binary.

`--no-simd` forces the standard binary for one invocation, even if the persisted
config option is enabled. The GUI always sends an explicit `--simd` or
`--no-simd`, so its toggle wins over the config file.

## Packaging choice: optional `OpenROMs/bins` binary

OpenROM uses the **optional binary** wiring rather than shipping SIMD Mode as a
mandatory dependency or an `.orplug` route:

- Default and ARM64 installs fetch only the six standard tools. They stay small
  and never download an x86_64-only executable.
- Packagers who want Turbo CHD opt in while fetching binaries:

  ```bash
  scripts/fetch-binaries.sh --os linux --arch x86_64 --with-simd \
      --dest assets/linux/x86_64
  ```

  The script requests `chdman-simd` from
  [OpenROMs/bins](https://github.com/OpenROMs/bins) alongside the standard
  tools and verifies it against the published SHA-256 checksums. The bins
  project needs a `chdman-simd` entry published from the
  [OpenROMs/chdman-simd](https://github.com/OpenROMs/chdman-simd/releases)
  release assets before this opt-in succeeds; until then the fetch exits with
  a clear "no matching binaries" error instead of installing anything.
- `--with-simd` is rejected unless `--arch x86_64` is given.
- Users can also point `chdman-simd` at a custom path in `config.json`:

  ```json
  {
    "chdman": "",
    "chdman-simd": "/opt/openrom/chdman-simd",
    "simd": true
  }
  ```

The binary is resolved in the same order as every other bundled tool:
`config.json` override, bundled `assets/<os>/<arch>/chdman-simd`, then `PATH`.

## Verification

The `OpenROMs/chdman-simd` release pipeline runs `createcd`, `extractcd`,
`createhd`, and `verify` round-trips and compares `.chd` bytes against standard
`chdman`. The v1.0.0 release passed 17/17 checks with byte-identical payloads.
