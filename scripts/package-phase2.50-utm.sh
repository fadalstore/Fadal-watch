#!/usr/bin/env bash
set -Eeuo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BIOS_IMAGE="${1:-$ROOT/kernel/out/fadal-kernel.img}"
UEFI_IMAGE="${2:-$ROOT/kernel/out/fadal-uefi.img}"
OUT_ZIP="${3:-$ROOT/FadalOS-Phase2.50-UTM-iOS.zip}"
README="$ROOT/docs/PHASE2.50_UTM_PACKAGE_README.md"
BIOS_SOURCE="$ROOT/utm/FadalWatch-BIOS.utm"
UEFI_SOURCE="$ROOT/utm/FadalWatch-UEFI.utm"
UPDATER="$ROOT/scripts/update-fadalwatch.sh"
UPDATE_NOTE="$ROOT/UPDATE-FADALOS.md"

fail() { echo "error: $*" >&2; exit 1; }
for path in "$BIOS_IMAGE" "$UEFI_IMAGE" "$README" "$UPDATER" "$UPDATE_NOTE" \
            "$BIOS_SOURCE/config.plist" "$UEFI_SOURCE/config.plist"; do
    [[ -s "$path" ]] || fail "required package input missing: $path"
done
for command_name in zip unzip sha256sum realpath; do
    command -v "$command_name" >/dev/null 2>&1 || fail "$command_name is required"
done

BIOS_IMAGE="$(realpath "$BIOS_IMAGE")"
UEFI_IMAGE="$(realpath "$UEFI_IMAGE")"
OUT_DIR="$(cd "$(dirname "$OUT_ZIP")" && pwd)"
OUT_NAME="$(basename "$OUT_ZIP")"
OUT_ZIP="$OUT_DIR/$OUT_NAME"
SIDECAR="$OUT_ZIP.sha256"
STAGE="$(mktemp -d)"
VERIFY="$(mktemp -d)"
TEMP_ZIP="$OUT_DIR/.$OUT_NAME.tmp.$$"
trap 'rm -rf "$STAGE" "$VERIFY" "$TEMP_ZIP"' EXIT

cp -a "$UEFI_SOURCE" "$BIOS_SOURCE" "$STAGE/"
cp "$UEFI_IMAGE" "$STAGE/FadalWatch-UEFI.utm/Data/fadal-uefi.img"
cp "$BIOS_IMAGE" "$STAGE/FadalWatch-BIOS.utm/Data/fadal-kernel.img"
cp "$README" "$STAGE/README.md"
mkdir -p "$STAGE/scripts"
cp "$UPDATER" "$STAGE/scripts/update-fadalwatch.sh"
cp "$UPDATE_NOTE" "$STAGE/UPDATE-FADALOS.md"
(
    cd "$STAGE"
    sha256sum FadalWatch-UEFI.utm/Data/fadal-uefi.img \
              FadalWatch-BIOS.utm/Data/fadal-kernel.img > SHA256SUMS
    find . -depth -exec touch -h -t 202612150000 {} +
    zip -qr -9 -X "$TEMP_ZIP" README.md UPDATE-FADALOS.md \
        SHA256SUMS scripts/update-fadalwatch.sh FadalWatch-UEFI.utm FadalWatch-BIOS.utm
)

unzip -tq "$TEMP_ZIP"
unzip -q "$TEMP_ZIP" -d "$VERIFY"
(cd "$VERIFY" && sha256sum -c SHA256SUMS)
cmp -s "$BIOS_IMAGE" "$VERIFY/FadalWatch-BIOS.utm/Data/fadal-kernel.img" || fail "BIOS image mismatch"
cmp -s "$UEFI_IMAGE" "$VERIFY/FadalWatch-UEFI.utm/Data/fadal-uefi.img" || fail "UEFI image mismatch"

# Never replace a prior versioned release accidentally.
if [[ -e "$OUT_ZIP" || -e "$SIDECAR" ]]; then
    fail "release already exists; refusing overwrite: $OUT_ZIP"
fi
mv "$TEMP_ZIP" "$OUT_ZIP"
sha256sum "$OUT_NAME" > "$SIDECAR.tmp"
mv "$SIDECAR.tmp" "$SIDECAR"
echo "UTM package created: $OUT_ZIP"
echo "Archive checksum: $(awk '{print $1}' "$SIDECAR")"
