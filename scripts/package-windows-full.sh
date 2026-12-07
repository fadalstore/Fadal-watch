#!/usr/bin/env bash
set -euo pipefail

ROOT=$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)
OUT_ZIP=${1:-"$ROOT/FadalOS-Phase2.39-Windows-x64-Full.zip"}
CC=${MINGW_CC:-x86_64-w64-mingw32-gcc}
QEMU_URL="https://qemu.weilnetz.de/w64/qemu-w64-setup-20261201.exe"
QEMU_SHA512="ff4f511e5807c0d6ea4138f0c2b1299506ab40f8bf4cb77dd80b3afa7dd603e24aed97a34639b610ae340d60bddeb0257462695d83e76a8abeb253662485111f"
CACHE="${QEMU_CACHE:-$ROOT/.cache/qemu-w64-setup-20261201.exe}"
TMP=$(mktemp -d)
trap 'rm -rf "$TMP"' EXIT
fail() { echo "error: $*" >&2; exit 1; }
command -v "$CC" >/dev/null || fail "MinGW compiler not found: $CC"
command -v curl >/dev/null || fail "curl is required"
command -v sha512sum >/dev/null || fail "sha512sum is required"
command -v zip >/dev/null || fail "zip is required"
command -v unzip >/dev/null || fail "unzip is required"
[[ -s /usr/share/OVMF/OVMF_CODE_4M.fd ]] || fail "OVMF_CODE_4M.fd is required for the graphical UEFI package"
[[ ! -e "$OUT_ZIP" ]] || fail "refusing to overwrite existing archive: $OUT_ZIP"
mkdir -p "$(dirname "$CACHE")"
if [[ ! -s "$CACHE" ]]; then
  echo "Downloading official QEMU Windows x64 installer (~196 MB)..."
  curl -L --fail --retry 3 --retry-delay 3 -o "$CACHE.tmp" "$QEMU_URL"
  mv "$CACHE.tmp" "$CACHE"
fi
actual=$(sha512sum "$CACHE" | awk '{print $1}')
[[ "$actual" == "$QEMU_SHA512" ]] || fail "QEMU installer SHA-512 mismatch"
make -C "$ROOT/kernel" all >/dev/null
STAGE="$TMP/FadalOS-Phase2.39-Windows-x64"
mkdir -p "$STAGE"
"$CC" -Os -s -mwindows -Wall -Wextra -Werror -lshell32 -o "$STAGE/FadalWatch.exe" "$ROOT/windows/FadalWatch.c"
cp "$ROOT/windows/FadalWatch-Install-QEMU.cmd" "$STAGE/FadalWatch-Install-QEMU.cmd"
cp "$ROOT/kernel/out/fadal-kernel.img" "$STAGE/fadal-kernel.img"
cp "$ROOT/kernel/out/fadal-uefi.img" "$STAGE/fadal-uefi.img"
cp /usr/share/OVMF/OVMF_CODE_4M.fd "$STAGE/OVMF_CODE.fd"
cp "$ROOT/docs/WINDOWS_PACKAGE_README.md" "$STAGE/README.md"
cp "$CACHE" "$STAGE/qemu-w64-setup-20261201.exe"
cat > "$STAGE/FadalWatch-console.cmd" <<'EOF'
@echo off
setlocal
set "ROOT=%~dp0"
where qemu-system-i386.exe >nul 2>nul
if errorlevel 1 if exist "%ROOT%qemu-system-i386.exe" set "QEMU=%ROOT%qemu-system-i386.exe"
if not defined QEMU set "QEMU=qemu-system-i386.exe"
"%QEMU%" -accel tcg -machine pc -m 64M -boot c -drive format=raw,file="%ROOT%fadal-kernel.img" -netdev user,id=fadalnet,hostname=fadalos-windows -device rtl8139,netdev=fadalnet -display default -no-reboot -no-shutdown
EOF
(cd "$TMP" && sha256sum \
  "FadalOS-Phase2.39-Windows-x64/FadalWatch.exe" \
  "FadalOS-Phase2.39-Windows-x64/fadal-kernel.img" \
  "FadalOS-Phase2.39-Windows-x64/fadal-uefi.img" \
  "FadalOS-Phase2.39-Windows-x64/OVMF_CODE.fd" \
  "FadalOS-Phase2.39-Windows-x64/qemu-w64-setup-20261201.exe" \
  | sed 's#FadalOS-Phase2.39-Windows-x64/##' > "$STAGE/SHA256SUMS")
mkdir -p "$(dirname "$OUT_ZIP")"
(cd "$TMP" && zip -qr -9 -X "$OUT_ZIP" FadalOS-Phase2.39-Windows-x64)
unzip -tq "$OUT_ZIP"
sha256sum "$OUT_ZIP" > "$OUT_ZIP.sha256"
echo "Full Windows package created: $OUT_ZIP"
echo "Archive SHA-256: $(awk '{print $1}' "$OUT_ZIP.sha256")"
