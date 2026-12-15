#!/usr/bin/env bash
set -Eeuo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
TREE="${1:-$ROOT/fadal-watch}"

mkdir -p "$TREE" "$TREE/arch/x86_64" "$TREE/arch/i386" \
    "$TREE/block" "$TREE/crypto" "$TREE/drivers" "$TREE/fs" \
    "$TREE/include" "$TREE/init" "$TREE/ipc" "$TREE/mm" "$TREE/net" \
    "$TREE/security" "$TREE/tools" "$TREE/docs"

link() {
    local source="$1" target="$2"
    rm -f "$TREE/$target"
    mkdir -p "$(dirname "$TREE/$target")"
    ln -s "$source" "$TREE/$target"
}

# Architecture entry points.
link "../../../kernel/uefi" "arch/x86_64/uefi"
link "../../../kernel" "arch/i386/bios"
# Native subsystem views. The real implementation remains in the established
# kernel paths so existing Makefiles and UTM tooling remain unchanged.
link "../../kernel" "block/kernel-block-storage"
link "../../kernel/uefi/tls_foundation.c" "crypto/tls_foundation.c"
link "../../kernel/uefi/tls_foundation.h" "crypto/tls_foundation.h"
link "../../kernel/uefi/tls12.c" "crypto/tls12.c"
link "../../kernel/uefi/tls12.h" "crypto/tls12.h"
link "../../kernel/uefi/rsa2048.c" "crypto/rsa2048.c"
link "../../kernel/uefi/rsa2048.h" "crypto/rsa2048.h"
link "../../kernel/uefi/x509_der.c" "crypto/x509_der.c"
link "../../kernel/uefi/x509_der.h" "crypto/x509_der.h"
link "../certs" "certs"
link "../../kernel" "drivers/native-drivers"
link "../../kernel" "fs/fadal-filesystems"
link "../../kernel/uefi/net.h" "include/net.h"
link "../../kernel/uefi" "net/uefi-network"
link "../scripts" "scripts"
link "../docs" "documentation"
link "../utm" "utm"
link "../../kernel" "kernel/legacy-freestanding"

for directory in block drivers fs include init ipc mm net security tools docs; do
    [[ -e "$TREE/$directory/README.md" || -L "$TREE/$directory" ]] || \
        printf '%s\n' "# $directory" "" "Reserved FadalOS subsystem directory." > "$TREE/$directory/README.md"
done

cat > "$TREE/README.md" <<'EOF'
# fadal-watch source tree

This is the Linux-style navigation tree for FadalOS/Fadal-watch. It is a
freestanding x86 operating system project; it is not a Linux userspace guest.

The folders give each subsystem a stable place to discover the code:

- `arch/x86_64/uefi` — Fadal64 UEFI desktop, Files, Terminal and network path.
- `arch/i386/bios` — BIOS freestanding kernel and legacy hardware path.
- `block`, `fs`, `drivers`, `mm`, `ipc`, `init` — kernel subsystem entry points.
- `crypto` — SHA-256/HMAC/HKDF, TLS 1.2 PRF, RSA and bounded X.509 code.
- `certs` — CA bundle and certificate artifacts.
- `net` — UEFI and native networking entry points.
- `scripts`, `documentation`, `utm` — build, tests, docs and UTM profiles.

The implementation stays in the existing repository paths and this tree uses
relative links, so current Makefiles and release tooling remain compatible.
Run `make -C ..` from this folder, or use the root build instructions.
EOF

cat > "$TREE/Makefile" <<'EOF'
ROOT := ..

.PHONY: help bios uefi test package
help:
	@echo "fadal-watch Linux-style source tree"
	@echo "make bios    - build the freestanding BIOS image"
	@echo "make uefi    - build the UEFI payload (toolchain required)"
	@echo "make test    - run crypto regression tests"
	@echo "make package - show the versioned UTM package command"

bios:
	$(MAKE) -C $(ROOT)/kernel all CC=$${FADAL_CC:-x86_64-linux-gnu-gcc} AS=$${FADAL_AS:-x86_64-linux-gnu-as} LD=$${FADAL_LD:-x86_64-linux-gnu-ld} OBJCOPY=$${FADAL_OBJCOPY:-x86_64-linux-gnu-objcopy}

uefi:
	$(MAKE) -C $(ROOT)/kernel/uefi EFI_ROOT=$${EFI_ROOT:-$(ROOT)/.toolchains/gnu-efi-amd64} payload

test:
	$(MAKE) -C $(ROOT)/kernel/uefi test-tls-foundation test-tls12 test-x509-der test-rsa2048

package:
	@echo "Use ../scripts/package-phase2.49-utm.sh after both images pass tests."
EOF

find "$TREE" -maxdepth 3 -type l -o -type f | sort > "$TREE/SOURCE-MANIFEST"
printf 'fadal-watch tree prepared at %s\n' "$TREE"
