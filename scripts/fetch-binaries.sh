#!/usr/bin/env bash
# fetch-binaries.sh — Download OpenROM third-party tool binaries from SourceForge
# and verify each one against the published checksums.sha256 before use.
#
# The six default utilities OpenROM Core bundles are always fetched. The
# optional chdman-simd accelerator is fetched only with --with-simd on x86_64.
# Specialized tools (nkit, saturn-patcher, XGDTool, extract-xiso) were decoupled
# in v4.0.0 and now ship as `.orplug` plugins from the OpenROM Extension Store;
# they are never downloaded here even if a stale checksum entry mentions them.
#
# Usage:
#   scripts/fetch-binaries.sh --os <os> [--arch <arch>] [--with-simd] --dest <dir>
#
#   --os         linux | macos | windows
#   --arch       x86_64 | arm64   (omit to fetch every arch published for the OS)
#   --with-simd  also fetch the optional chdman-simd binary (x86_64 only)
#   --dest       destination directory (files are placed flat, by basename)
#
# Environment:
#   OPENROM_BINS_BASE_URL        override the binary download base URL
#   OPENROM_BINS_REF             OpenROM-bins ref for the default checksums URL
#                                (default: main)
#   OPENROM_BINS_CHECKSUMS_URL   override the checksums URL entirely (wins)
#
# Examples:
#   scripts/fetch-binaries.sh --os windows --arch x86_64 --dest assets/windows
#   scripts/fetch-binaries.sh --os linux   --arch arm64  --dest assets/linux/arm64
#   scripts/fetch-binaries.sh --os macos   --arch arm64  --dest assets/macos/arm64
#   scripts/fetch-binaries.sh --os linux   --arch x86_64 --with-simd --dest assets/linux/x86_64
#
# Exit codes:
#   0 success
#   1 bad arguments / missing dependency / ambiguous arch
#   2 no matching binaries in checksums.sha256
#   3 download failed
#   4 checksum verification mismatch

set -euo pipefail

BASE_URL="${OPENROM_BINS_BASE_URL:-https://downloads.sourceforge.net/project/openrom-binaries}"

# The complete set of utilities bundled by default with OpenROM Core.
CORE_TOOLS="chdman nodtool maxcso xdelta3 ecm unecm"

# Opt-in extras. They are never fetched for default/minimal installs, so
# ARM64 and space-constrained builds stay clean.
SIMD_TOOLS="chdman-simd"

BINS_REF="${OPENROM_BINS_REF:-main}"
if [[ ! "$BINS_REF" =~ ^[A-Za-z0-9._/-]{1,100}$ ]]; then
    echo "Error: invalid OPENROM_BINS_REF: $BINS_REF" >&2
    exit 1
fi
CHECKSUMS_URL="${OPENROM_BINS_CHECKSUMS_URL:-https://raw.githubusercontent.com/OpenROMs/bins/${BINS_REF}/checksums.sha256}"

OS=""
ARCH=""
WITH_SIMD=0
DEST=""

usage() {
    sed -n '2,35p' "${BASH_SOURCE[0]}" | sed 's/^# \{0,1\}//'
    exit 1
}

while [[ $# -gt 0 ]]; do
    case "$1" in
        --os)   OS="$2"; shift 2 ;;
        --arch) ARCH="$2"; shift 2 ;;
        --with-simd) WITH_SIMD=1; shift ;;
        --dest) DEST="$2"; shift 2 ;;
        -h|--help) usage ;;
        *) echo "Unknown option: $1" >&2; usage ;;
    esac
done

[[ -n "$OS" && -n "$DEST" ]] || usage

case "$OS" in
    linux|macos|windows) ;;
    *) echo "Invalid --os: $OS (expected linux, macos or windows)" >&2; exit 1 ;;
esac

TOOLS="$CORE_TOOLS"
if [[ "$WITH_SIMD" -eq 1 ]]; then
    if [[ "$ARCH" != "x86_64" ]]; then
        echo "Error: --with-simd requires --arch x86_64 (chdman-simd is x86_64-only)" >&2
        exit 1
    fi
    TOOLS="$CORE_TOOLS $SIMD_TOOLS"
fi

# Prefer curl, fall back to wget.
if command -v curl >/dev/null 2>&1; then
    download() { curl -sS --retry 5 --retry-delay 2 -fL --connect-timeout 30 "$1" -o "$2"; }
elif command -v wget >/dev/null 2>&1; then
    download() { wget -q --tries=5 --timeout=30 -O "$2" "$1"; }
else
    echo "Error: curl or wget is required" >&2; exit 1
fi

sha256_of() {
    if command -v sha256sum >/dev/null 2>&1; then
        sha256sum "$1" | awk '{print $1}'
    elif command -v shasum >/dev/null 2>&1; then
        shasum -a 256 "$1" | awk '{print $1}'
    else
        python3 -c "import hashlib,sys;print(hashlib.sha256(open(sys.argv[1],'rb').read()).hexdigest())" "$1"
    fi
}

tmp_checksums="$(mktemp)"
tmp_entries="$(mktemp)"
trap 'rm -f "$tmp_checksums" "$tmp_entries"' EXIT

echo "Fetching checksums from $CHECKSUMS_URL"
if ! download "$CHECKSUMS_URL" "$tmp_checksums"; then
    echo "Error: could not download checksums.sha256" >&2
    exit 3
fi

mkdir -p "$DEST"

# Match "<sha>  <os>/<arch>/<file>"; filter by arch when provided, and keep
# only the selected tools (the checksums file may still list decoupled ones or
# optional SIMD tools that were not requested).
arch_filter="[^/]+"
[[ -n "$ARCH" ]] && arch_filter="$ARCH"

# Write matches to a temp file (avoids bash-4 `mapfile`, unavailable on macOS).
tr -d '\r' < "$tmp_checksums" \
    | awk -v os="$OS" -v arch="$arch_filter" -v core="$TOOLS" '
        BEGIN { n = split(core, tools, " "); for (i = 1; i <= n; i++) allowed[tools[i]] = 1 }
        $2 ~ "^"os"/"arch"/" {
            fname = $2; sub(/^.*\//, "", fname); sub(/\.exe$/, "", fname)
            if (fname in allowed) print $1" "$2
        }' > "$tmp_entries"

count=$(wc -l < "$tmp_entries" | tr -d ' ')
if [ "$count" -eq 0 ]; then
    echo "Error: no matching binaries found for $OS/${ARCH:-*}" >&2
    exit 2
fi

if [[ "$WITH_SIMD" -eq 1 ]] && ! awk '{print $2}' "$tmp_entries" | grep -qx "$OS/$ARCH/chdman-simd\(.exe\)\?"; then
    echo "Error: chdman-simd is not published for $OS/$ARCH in the binaries checksums" >&2
    echo "       (publish it from OpenROMs/chdman-simd or omit --with-simd)" >&2
    exit 2
fi

# Without --arch, a destination holds files flat by basename. Fetching two
# architectures at once would silently overwrite same-named files, so refuse.
if [ -z "$ARCH" ]; then
    arch_count=$(awk '{ n=split($2, parts, "/"); print parts[2] }' "$tmp_entries" \
        | sort -u | wc -l | tr -d ' ')
    if [ "$arch_count" -gt 1 ]; then
        arch_list=$(awk '{ n=split($2, parts, "/"); print parts[2] }' "$tmp_entries" \
            | sort -u | paste -sd ', ' -)
        echo "Error: $OS publishes $arch_count architectures ($arch_list);" >&2
        echo "       pass --arch <arch> to choose one (they share a flat dest)." >&2
        exit 1
    fi
fi

echo "Fetching $count binaries for $OS/${ARCH:-*} into $DEST"

while IFS= read -r entry; do
    [ -z "$entry" ] && continue
    expected_sha="${entry%% *}"
    rel_path="${entry##* }"
    filename="$(basename "$rel_path")"
    url="$BASE_URL/$rel_path"
    out="$DEST/$filename"

    echo "  ↓ $rel_path"
    if ! download "$url" "$out"; then
        echo "Error: download failed for $url" >&2
        rm -f "$out"
        exit 3
    fi

    actual_sha="$(sha256_of "$out")"
    if [[ "$actual_sha" != "$expected_sha" ]]; then
        echo "Error: checksum mismatch for $rel_path" >&2
        echo "  expected: $expected_sha" >&2
        echo "  actual:   $actual_sha" >&2
        rm -f "$out"
        exit 4
    fi

    if [[ "$(uname -s 2>/dev/null)" != "Windows_NT" ]]; then
        chmod +x "$out"
    fi
    echo "  ✓ $filename"
done < "$tmp_entries"

echo "Done: $count binaries verified in $DEST"
