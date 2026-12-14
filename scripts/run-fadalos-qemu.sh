#!/usr/bin/env bash
set -euo pipefail

ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
EFI_ROOT=${EFI_ROOT:-"$ROOT/.toolchains/gnu-efi-amd64"}
IMAGE=${FADAL_IMAGE:-"$ROOT/kernel/uefi/out/fadal-laptop.img"}
QEMU=${QEMU:-qemu-system-x86_64}
OVMF_CODE=${OVMF_CODE:-/usr/share/OVMF/OVMF_CODE_4M.fd}
OVMF_VARS_TEMPLATE=${OVMF_VARS:-/usr/share/OVMF/OVMF_VARS_4M.fd}
MEMORY=${FADAL_MEMORY:-2048}
SMP=${FADAL_SMP:-2}

command -v "$QEMU" >/dev/null || { echo "error: QEMU not found: $QEMU" >&2; exit 1; }
test -f "$OVMF_CODE" || { echo "error: OVMF code not found: $OVMF_CODE" >&2; exit 1; }
test -f "$OVMF_VARS_TEMPLATE" || { echo "error: OVMF vars not found: $OVMF_VARS_TEMPLATE" >&2; exit 1; }

if [[ ! -f "$IMAGE" ]]; then
  make -C "$ROOT/kernel/uefi" image \
    EFI_ROOT="$EFI_ROOT" \
    UEFI_IMAGE="$IMAGE" \
    UEFI_KERNEL="$ROOT/kernel/uefi/out/fadal-uefi.krn"
fi

test -f "$IMAGE" || { echo "error: FadalOS image not found: $IMAGE" >&2; exit 1; }

STATE_DIR=${FADAL_QEMU_STATE:-"$ROOT/kernel/uefi/out/qemu-state"}
mkdir -p "$STATE_DIR"
VARS="$STATE_DIR/OVMF_VARS.fd"
if [[ ! -f "$VARS" ]]; then cp "$OVMF_VARS_TEMPLATE" "$VARS"; fi

exec "$QEMU" \
  -machine q35 \
  -m "$MEMORY" \
  -smp "$SMP" \
  -drive "if=pflash,format=raw,readonly=on,file=$OVMF_CODE" \
  -drive "if=pflash,format=raw,file=$VARS" \
  -drive "format=raw,file=$IMAGE" \
  -netdev user,id=fadalnet,restrict=off,dns=10.0.2.3 \
  -device e1000,netdev=fadalnet \
  -display gtk \
  "$@"
