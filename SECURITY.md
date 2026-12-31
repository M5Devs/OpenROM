# Security & Privacy

OpenROM is a local desktop application. This document covers our security practices, privacy policy, and bundled tool transparency. It is mirrored on the documentation site at [docs.openrom.dpdns.org/project/security](https://docs.openrom.dpdns.org/project/security/).

---

## Privacy

### What We Collect
Nothing by default. OpenROM does not collect, transmit, or store any personal
data unless you explicitly opt in to crash reporting.

### What Stays on Your Device
| What | Where | Why |
|------|-------|-----|
| Application settings | OS config directory | Save your preferences |
| Conversion logs | OS config directory `/logs/` | Debug and audit trail |

**OS config directory locations:**
- Windows: `%APPDATA%\OpenROM\`
- macOS: `~/Library/Application Support/OpenROM/`
- Linux: `~/.config/OpenROM/`

You can delete these files at any time.

### Your ROM Files
- Processed **entirely on your local machine**
- Never uploaded, scanned externally, or shared
- Temporary files are deleted automatically after each job

### Network Access
OpenROM makes no network requests by default.
Three optional online features exist, all disabled
by default and requiring explicit user opt-in:
- Auto-update check (GitHub releases API)
- RetroAchievements hash lookup (retroachievements.org API)
- Hasheous hash lookup (hasheous.org API — only the ROM SHA-1 is sent)
None of these features collect personal data. No telemetry,
no analytics, no cloud sync — ever.

### Crash Reporting (Sentry, strictly opt-in)

Crash reporting is **off by default** and only runs after you enable it. On
first launch OpenROM asks once; the answer is stored as
`crash_reporting_enabled` in `config.json` and can be changed at any time under
**Settings → Privacy**.

When enabled, a crash report sent to Sentry contains only:

- the OpenROM version;
- the operating system and CPU architecture;
- anonymized stack traces.

A `before_send` hook removes file paths, ROM filenames, usernames and
command-line arguments before anything leaves your machine. The `user`,
`request`, `breadcrumbs`, `extra`, `tags`, `modules` and `debug_meta` sections
are dropped entirely. Local builds without a compiled-in DSN never initialize
the SDK and make zero network calls.

---

## Antivirus False Positives

Some antivirus tools may flag OpenROM's release ZIP. This is a **known false positive** caused by bundled emulation binaries — not actual malware.

### Why It Happens
OpenROM bundles open-source tools (`chdman`, `maxcso`, `ecm`, `xdelta3`, etc.) as native executables. Antivirus heuristic engines sometimes flag:
- ZIPs containing multiple executables (`spreader` heuristic)
- Compression tools that use SIMD/AVX2 instructions (`ml.score` trigger)
- Tools that launch child processes (`sets-process-name` heuristic)

All of these are normal behaviors for emulation and ROM tools — not indicators of malware.

### Verified Detection History
| Release | VirusTotal Score | Notes |
|---------|-----------------|-------|
| v2.6.0 (PyInstaller) | 27/67 | PyInstaller heuristic |
| v2.6.1 (Nuitka) | 14/67 | Nuitka onefile heuristic |
| v3.5.0+ (Dart, through v4.1.1) | 0-2/67 | Dart native binary — near zero flags |

### Which Tools Are Flagged and Why
| Tool | Flagged By | Reason |
|------|-----------|--------|
| `ecm.exe` | MaxSecure only | `suspicious.gen` — heuristic false positive on compression tools |
| `maxcso.exe` | Trapmine only | `ml.score` — ML heuristic triggered by SIMD-heavy compression code |

### How to Verify Yourself
If you don't trust our binaries — don't. Verify the SHA256 checksums below, or build the tools yourself from their open-source repositories.

---

## Bundled Tools — Transparency

Every binary bundled with OpenROM is open source, built from source, and verifiable.

| Tool | License | Source | Build |
|------|---------|--------|-------|
| `chdman` | GPL v2 | [mamedev/mame](https://github.com/mamedev/mame) | MAME official releases |
| `maxcso` | ISC | [unknownbrackets/maxcso](https://github.com/unknownbrackets/maxcso) | GitHub Actions |
| `ecm` / `unecm` | GPL v2 | [alucryd/ecm-tools](https://github.com/alucryd/ecm-tools) | Built from source |
| `nintool` | GPL v2 | [OpenROMs/nintool](https://github.com/OpenROMs/nintool) | GitHub Actions |
| `xdelta3` | Apache 2.0 | [jmacd/xdelta](https://github.com/jmacd/xdelta) | GitHub Actions |

### Don't Trust Our Binaries?

Build them yourself:

```bash
# nintool
git clone https://github.com/OpenROMs/nintool
cd nintool && cmake -B build -DCMAKE_BUILD_TYPE=Release && cmake --build build

# maxcso
git clone https://github.com/unknownbrackets/maxcso
cd maxcso && make

# xdelta3
git clone https://github.com/jmacd/xdelta
cd xdelta/xdelta3 && ./configure && make

# chdman — part of MAME build
# https://github.com/mamedev/mame
```

---

## SHA256 Checksums

Verify the bundled binaries against these checksums before running OpenROM.

### Windows
```
2d9b9c1186522364b146bdfb9035610dda82052d781e6c556f220e2beab0b2a7  chdman.exe
55220ccb6bd5ad1842763cb96a4c399781dc1ddb4d33bc319d63f2ab721bfc9d  chdman-simd.exe
fa2619e83c9c722e43cce35def3461700c3dd448f5e6c5795c8ca82b8f85482d  ecm.exe
05f90b74c4ccdb48f93f9e4c51cc96eb959fd7596d79ba80cf6d8008495fadfb  maxcso.exe
de81079ade595d02d6a372860aeb8334fd6529c1aec9f513f5072b14e9501c2d  nintool.exe
6309fa85e073eeb8cac2fd9cd9630daa0ce9af9444e48891796a3987eadb7b93  unecm.exe
732980d52f9220dc81817ccdd0c295eadce8a0048a24c2a771a73f791ac824e9  xdelta3.exe
```

`chdman-simd` is only installed when the build uses `--with-simd`.

**Verify on Windows (PowerShell):**
```powershell
Get-FileHash .\assets\windows\chdman.exe -Algorithm SHA256
```

### Linux
```
b63f176c2c07eaab20c0d04104db3d893f0675d31fabb72d09d765a28164aaf1  chdman
a66e1a1e98cdba628e00f7b99aacdaafc9820def25040537d1560ebc73efe1b1  chdman-simd
b96ab5a109f1821aed51aa6eb0233d2986672c65ca43c8aba8cd1310dd35d46a  ecm
1e4a395b104ed4ffe8127bcf665e98738b5061bc6548552c5338552f14699ba3  maxcso
5d2a71b213ecb4124063b4ebf41a1ae74765e58494e8221e197b96f9cca13ac8  nintool
87be49cc4c488064824324eaea4ba58b759adda3ad30835ed9ee6d4e2377959e  unecm
709508773841aa1e96d39e86b143c4aee496be8eb42a3185bf42fc480dc26ebd  xdelta3
```

`chdman-simd` is only installed when the build uses `--with-simd`.

**Verify on Linux:**
```bash
sha256sum assets/linux/chdman
```

### macOS (Apple Silicon — arm64)
```
fa6a09e17df0188c355fd7a39bbd3e5d3d155c19de68eec450076615eb070cd7  chdman
918ad7a71cb6ff0ba052889f3144bdb9a298257826c97ac61e1bd58c9cd7ba49  ecm
1b3bf24ee995f7313b5ba9d89afcd40e69bdf331020f42635ad1996a2c9b9e3e  maxcso
58595b4d3917c2a97bf92a09a2998f771b2cc7c79d7ecd2c8f7890b2c721739a  nintool
05de28fd927049c65dff803ac315fc0d280973462abb794a8318ec7af57e97ad  unecm
3fdddeb62484b36397535ad2a0eb1aa4630353a5b0fd374b17cca5bab3704610  xdelta3
```

### macOS (Intel — x86_64)
```
2f572d227ec2567d1bb3be5882622743938169518efa89273b754c4988498c40  chdman
83294c9c7963e4943831b7adbc9bad949e346b3b9e610105b7c2f212c55c805c  chdman-simd
9b002ae61a093adb733b1a79bbf1115cb1faf8ca6b28e260778f3dcc21c1f2d9  ecm
5e61a500d54e565cb88266d2346cdb9cc864e15316a59933872cee5ffc3dbd0d  maxcso
10add3887826bdad944001b269887dbb0c71a9e7f35bb90dc055e7b46aecc1cc  nintool
f8591f040e00499216f4a363fc88dc7388d1f33abb1239d1e11cb9ffe90d9624  unecm
4fbffa4353ddf163ae94b96dc45b1791937945741f1e17917e0dc8792a479b98  xdelta3
```

`chdman-simd` is only installed when the build uses `--with-simd`.

**Verify on macOS:**
```bash
shasum -a 256 assets/macos/arm64/chdman
```

---

## Reporting a Vulnerability

If you discover a security vulnerability in OpenROM:

1. **Do not open a public GitHub issue**
2. Use **GitHub Security Advisories** (private & encrypted):
   👉 [github.com/M5Devs/OpenROM/security/advisories/new](https://github.com/M5Devs/OpenROM/security/advisories/new)

We aim to respond within **72 hours** and release a fix as soon as possible.

---

## Third-Party Tools — Licenses

OpenROM bundles third-party tools. Their licenses are installed alongside the app:

```
$INSTALL_DIR/licenses/
```

Each tool's license is also available at its source repository linked above.

---

*Last updated: 2026-12-29*
*M5 Dev — [github.com/M5Devs/OpenROM](https://github.com/M5Devs/OpenROM)*
