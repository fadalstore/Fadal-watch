#!/usr/bin/env bash
set -Eeuo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
MODE="check"
REMOTE="${FADALWATCH_REMOTE:-origin}"
REF="${FADALWATCH_REF:-main}"

usage() {
    cat <<'EOF'
FadalOS updater (host-side, fail-closed)

Usage:
  scripts/update-fadalwatch.sh [--check]
  scripts/update-fadalwatch.sh --apply

--check  Fetch metadata and report whether source/dependencies need updating.
--apply  Require a clean checkout, fast-forward source, refresh locked host
         dependencies, rebuild both freestanding images, and verify outputs.

This updater does not execute code downloaded by FadalOS and does not claim to
update guest runtime libraries. FadalOS remains an independent freestanding OS.
EOF
}

while [[ $# -gt 0 ]]; do
    case "$1" in
        --check) MODE=check; shift ;;
        --apply) MODE=apply; shift ;;
        -h|--help) usage; exit 0 ;;
        *) echo "error: unknown option: $1" >&2; usage >&2; exit 2 ;;
    esac
done

command -v git >/dev/null 2>&1 || { echo "error: git is required" >&2; exit 1; }
cd "$ROOT"

CC_CMD="${FADAL_CC:-$(command -v x86_64-linux-gnu-gcc || command -v gcc)}"
AS_CMD="${FADAL_AS:-$(command -v x86_64-linux-gnu-as || command -v as)}"
LD_CMD="${FADAL_LD:-$(command -v x86_64-linux-gnu-ld || command -v ld)}"
OBJCOPY_CMD="${FADAL_OBJCOPY:-$(command -v x86_64-linux-gnu-objcopy || command -v objcopy)}"

git diff --quiet && git diff --cached --quiet || {
    echo "error: working tree has uncommitted changes; refusing update" >&2
    exit 1
}

git fetch --quiet "$REMOTE" "$REF"
LOCAL="$(git rev-parse HEAD)"
REMOTE_HEAD="$(git rev-parse "$REMOTE/$REF")"
if [[ "$LOCAL" == "$REMOTE_HEAD" ]]; then
    echo "source: up to date ($LOCAL)"
else
    echo "source: update available ($LOCAL -> $REMOTE_HEAD)"
fi

if [[ -f package.json && -f pnpm-lock.yaml ]]; then
    command -v pnpm >/dev/null 2>&1 || {
        echo "dependencies: pnpm missing; run scripts/install-dependencies.sh on the host" >&2
        [[ "$MODE" == check ]] && exit 0
        exit 1
    }
    echo "dependencies: pnpm lockfile present (frozen install on apply)"
else
    echo "dependencies: no host package lockfile selected for this freestanding build"
fi

[[ "$MODE" == apply ]] || exit 0

[[ "$LOCAL" != "$REMOTE_HEAD" ]] && git merge --ff-only "$REMOTE/$REF"
if [[ -f package.json && -f pnpm-lock.yaml ]]; then
    pnpm install --frozen-lockfile
fi

make -C kernel all CC="$CC_CMD" AS="$AS_CMD" LD="$LD_CMD" OBJCOPY="$OBJCOPY_CMD"
make -C kernel/uefi EFI_ROOT="${EFI_ROOT:-$ROOT/.toolchains/gnu-efi-amd64}" payload check
UEFI_IMAGE="$ROOT/kernel/out/fadal-uefi.img" \
UEFI_BOOTLOADER="$ROOT/kernel/uefi/out/BOOTX64.EFI" \
UEFI_KERNEL="$ROOT/kernel/uefi/out/fadal-uefi.krn" \
    "$ROOT/tools/create-uefi-image.sh" --force

[[ -s kernel/out/fadal-kernel.img && -s kernel/out/fadal-uefi.img ]] || {
    echo "error: rebuilt image missing" >&2
    exit 1
}
echo "update: source, locked dependencies, and freestanding images refreshed"
echo "update: review and package the verified images before distribution"
