#!/usr/bin/env bash
set -euo pipefail

ROOT=$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)
OUT_ZIP=${1:-"$ROOT/FadalOS-Phase2.34-Windows-x64.zip"}
CC=${MINGW_CC:-x86_64-w64-mingw32-gcc}
TMP=$(mktemp -d)
trap 'rm -rf "$TMP"' EXIT

fail() { echo "error: $*" >&2; exit 1; }
command -v "$CC" >/dev/null 2>&1 || fail "MinGW compiler not found: $CC"
command -v zip >/dev/null 2>&1 || fail "zip is required"
command -v sha256sum >/dev/null 2>&1 || fail "sha256sum is required"
[[ -f "$ROOT/windows/FadalWatch.c" ]] || fail "Windows launcher source is missing"
[[ -f "$ROOT/windows/FadalWatch-Install-QEMU.cmd" ]] || fail "QEMU setup helper is missing"
[[ ! -e "$OUT_ZIP" ]] || fail "refusing to overwrite existing archive: $OUT_ZIP"

make -C "$ROOT/kernel" all >/dev/null
mkdir -p "$TMP/FadalOS-Phase2.34-Windows-x64"
"$CC" -Os -s -mwindows -Wall -Wextra -Werror -lshell32 \
  -o "$TMP/FadalOS-Phase2.34-Windows-x64/FadalWatch.exe" \
  "$ROOT/windows/FadalWatch.c"
cp "$ROOT/windows/FadalWatch-Install-QEMU.cmd" "$TMP/FadalOS-Phase2.34-Windows-x64/FadalWatch-Install-QEMU.cmd"
cp "$ROOT/kernel/out/fadal-kernel.img" "$TMP/FadalOS-Phase2.34-Windows-x64/fadal-kernel.img"
cp "$ROOT/docs/WINDOWS_PACKAGE_README.md" "$TMP/FadalOS-Phase2.34-Windows-x64/README.md"
cat > "$TMP/FadalOS-Phase2.34-Windows-x64/FadalWatch-console.cmd" <<'EOF'
@echo off
setlocal
set "ROOT=%~dp0"
where qemu-system-i386.exe >nul 2>nul
if errorlevel 1 if exist "%ROOT%qemu-system-i386.exe" set "QEMU=%ROOT%qemu-system-i386.exe"
if not defined QEMU set "QEMU=qemu-system-i386.exe"
"%QEMU%" -accel tcg -machine pc -m 64M -boot c -drive format=raw,file="%ROOT%fadal-kernel.img" -netdev user,id=fadalnet,hostname=fadalos-windows -device rtl8139,netdev=fadalnet -display default -no-reboot -no-shutdown
EOF
cat > "$TMP/FadalOS-Phase2.34-Windows-x64/SHA256SUMS" <<EOF
$(sha256sum "$TMP/FadalOS-Phase2.34-Windows-x64/FadalWatch.exe" "$TMP/FadalOS-Phase2.34-Windows-x64/fadal-kernel.img" | sed "s#$TMP/FadalOS-Phase2.34-Windows-x64/##")
EOF
mkdir -p "$(dirname "$OUT_ZIP")"
(cd "$TMP" && zip -qr -9 -X "$OUT_ZIP" FadalOS-Phase2.34-Windows-x64)
unzip -tq "$OUT_ZIP"
CHECKSUM=$(sha256sum "$OUT_ZIP" | awk '{print $1}')
printf '%s  %s\n' "$CHECKSUM" "$(basename "$OUT_ZIP")" > "$OUT_ZIP.sha256"
echo "Windows package created: $OUT_ZIP"
echo "Archive SHA-256: $CHECKSUM"
