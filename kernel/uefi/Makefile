# Build a PE/COFF x86_64 UEFI application with GNU-EFI.
# Expected source files in this directory:
#   boot.c   - efi_main() and the UEFI-to-kernel handoff
#   boot.ld  - GNU-EFI linker script, usually elf_x86_64_efi.lds

CC := $(firstword $(wildcard /usr/bin/x86_64-linux-gnu-gcc /usr/bin/gcc))
LD := $(firstword $(wildcard /usr/bin/x86_64-linux-gnu-ld /usr/bin/ld))
OBJCOPY := $(firstword $(wildcard /usr/bin/x86_64-linux-gnu-objcopy /usr/bin/objcopy))
OBJDUMP := $(firstword $(wildcard /usr/bin/x86_64-linux-gnu-objdump /usr/bin/objdump))
NM := $(firstword $(wildcard /usr/bin/x86_64-linux-gnu-nm /usr/bin/nm))
FILE ?= file

OUT ?= out
BOOT_C ?= boot.c
BOOT_SO := $(OUT)/boot.so
BOOT_OBJ := $(OUT)/boot.o
PAGE_TABLES_OBJ := $(OUT)/page_tables.o
BOOT_EFI ?= $(OUT)/BOOTX64.EFI
PAYLOAD_C ?= payload.c
PAYLOAD_LD ?= payload.ld
PAYLOAD_OBJ := $(OUT)/payload.o
TLS_FOUNDATION_OBJ := $(OUT)/tls_foundation.o
TLS12_OBJ := $(OUT)/tls12.o
X509_DER_OBJ := $(OUT)/x509_der.o
RSA2048_OBJ := $(OUT)/rsa2048.o
PAYLOAD_ELF := $(OUT)/fadal64.elf
PAYLOAD_BIN ?= $(OUT)/fadal-uefi.krn
PATCH_HEADER ?= ../../tools/patch-fadal64-header.py
PAYLOAD_MAX_BYTES ?= 67108864
PF_TEST_C ?= page_protection_test.c
PF_TEST_OBJ := $(OUT)/page_protection_test.o
PF_TEST_SO := $(OUT)/page_protection_test.so
PF_TEST_EFI ?= $(OUT)/PFTESTX64.EFI
PF_TEST_IMAGE ?= $(OUT)/page-protection.img
FOCUS_TEST_SCRIPT ?= ../../scripts/test-uefi-keyboard-focus.py
FOCUS_TEST_IMAGE ?= ../out/fadal-uefi.img
HOME_TEST_IMAGE ?= $(OUT)/persistent-home.img
NETWORK_AUDIT_IMAGE ?= $(OUT)/network-audit.img
NETWORK_AUDIT_SCRIPT ?= ../../scripts/test-uefi-network-audit.py
FOCUS_TEST_SCREEN ?= $(OUT)/keyboard-focus.ppm
TERMINAL_SCROLL_SCREEN ?= $(OUT)/terminal-scrollback.ppm
TERMINAL_TAIL_SCREEN ?= $(OUT)/terminal-tail.ppm
WINDOW_CONTROLS_SCREEN ?= $(OUT)/window-controls.ppm
WINDOW_RESIZE_SCREEN ?= $(OUT)/window-resize.ppm
QEMU ?= qemu-system-x86_64
HOST_CC ?= cc
OVMF_CODE ?= /usr/share/OVMF/OVMF_CODE_4M.fd
OVMF_VARS ?= /usr/share/OVMF/OVMF_VARS_4M.fd

# Set EFI_ROOT to a staged GNU-EFI tree when the host package is unavailable.
# For example: EFI_ROOT=$$PWD/.toolchains/gnu-efi-amd64
EFI_ROOT ?=
EFI_INC ?= $(if $(EFI_ROOT),$(EFI_ROOT)/usr/include/efi,/usr/include/efi)
EFI_ARCH_INC ?= $(EFI_INC)/x86_64
EFI_CRT ?= $(firstword $(wildcard \
	$(if $(EFI_ROOT),$(EFI_ROOT)/usr/lib/crt0-efi-x86_64.o,) \
	/usr/lib/crt0-efi-x86_64.o \
	/usr/lib64/crt0-efi-x86_64.o \
	/usr/lib/x86_64-linux-gnu/crt0-efi-x86_64.o))
EFI_LDSCRIPT ?= $(firstword $(wildcard \
	$(if $(EFI_ROOT),$(EFI_ROOT)/usr/lib/elf_x86_64_efi.lds,) \
	/usr/lib/elf_x86_64_efi.lds \
	/usr/lib64/elf_x86_64_efi.lds \
	/usr/lib/x86_64-linux-gnu/elf_x86_64_efi.lds))
EFI_LIBDIR ?= $(if $(EFI_CRT),$(dir $(EFI_CRT)),/usr/lib)
BOOT_LD ?= $(EFI_LDSCRIPT)

# GNU-EFI requires the Microsoft x64 ABI for UEFI callbacks, a short wchar_t,
# no red zone, and accumulated outgoing arguments.
CFLAGS ?= -O2
CFLAGS += -ffreestanding -fPIC -fno-stack-protector \
	-fno-asynchronous-unwind-tables -fno-unwind-tables \
	-fshort-wchar -mno-red-zone -maccumulate-outgoing-args -m64 \
	-Wall -Wextra -Werror \
	-I$(EFI_INC) -I$(EFI_ARCH_INC) \
	-DEFI_FUNCTION_WRAPPER

LDFLAGS ?=
LDFLAGS += -nostdlib -znocombreloc -shared -Bsymbolic

OBJCOPY_FLAGS := \
	-j .text -j .stext -j .data -j .rodata -j .sdata \
	-j .dynamic -j .dynsym -j .rel -j .rela -j .reloc \
	-j .eh_frame -j .bss --subsystem=10 \
	--target=efi-app-x86_64

.PHONY: all check check-toolchain payload image page-protection-efi \
	test-page-protection test-keyboard-focus test-terminal-input test-terminal-selection \
	test-terminal-completion test-window-controls test-launcher-cards test-window-resize \
		 test-persistent-home test-network-audit test-tls-foundation test-tls12 test-x509-der test-rsa2048 clean help

TLS_FOUNDATION_TEST := $(OUT)/tls_foundation_test
TLS12_TEST := $(OUT)/tls12_test
X509_DER_TEST := $(OUT)/x509_der_test
RSA2048_TEST := $(OUT)/rsa2048_test

all: $(BOOT_EFI)

payload: $(PAYLOAD_BIN)

$(TLS_FOUNDATION_TEST): tls_foundation_test.c tls_foundation.c tls_foundation.h net.h | $(OUT)
	$(HOST_CC) -std=c99 -Wall -Wextra -Werror -I. tls_foundation_test.c tls_foundation.c -o $@

test-tls-foundation: $(TLS_FOUNDATION_TEST)
	$(TLS_FOUNDATION_TEST)

$(TLS12_TEST): tls12_test.c tls12.c tls12.h tls_foundation.c tls_foundation.h net.h | $(OUT)
	$(HOST_CC) -std=c99 -Wall -Wextra -Werror -I. tls12_test.c tls12.c tls_foundation.c -o $@

test-tls12: $(TLS12_TEST)
	$(TLS12_TEST)

$(X509_DER_TEST): x509_der_test.c x509_der.c x509_der.h net.h | $(OUT)
	$(HOST_CC) -std=c99 -Wall -Wextra -Werror -I. x509_der_test.c x509_der.c -o $@

test-x509-der: $(X509_DER_TEST)
	$(X509_DER_TEST)

$(RSA2048_TEST): rsa2048_test.c rsa2048.c rsa2048.h tls_foundation.c tls_foundation.h net.h | $(OUT)
	$(HOST_CC) -std=c99 -Wall -Wextra -Werror -I. rsa2048_test.c rsa2048.c tls_foundation.c -o $@

test-rsa2048: $(RSA2048_TEST)
	$(RSA2048_TEST)

$(OUT):
	mkdir -p $@

check-toolchain:
	@test -d "$(EFI_INC)" || \
		(echo "error: GNU-EFI headers not found at $(EFI_INC)" >&2; \
		echo "install gnu-efi or override EFI_INC" >&2; exit 1)
	@test -n "$(EFI_CRT)" && test -f "$(EFI_CRT)" || \
		(echo "error: crt0-efi-x86_64.o not found" >&2; \
		echo "override EFI_CRT with its installed path" >&2; exit 1)
	@test -n "$(EFI_LDSCRIPT)" && test -f "$(EFI_LDSCRIPT)" || \
		(echo "error: elf_x86_64_efi.lds not found" >&2; \
		echo "override EFI_LDSCRIPT with its installed path" >&2; exit 1)
	@test -f "$(EFI_LIBDIR)/libefi.a" || \
		(echo "error: libefi.a not found in $(EFI_LIBDIR)" >&2; exit 1)
	@test -f "$(EFI_LIBDIR)/libgnuefi.a" || \
		(echo "error: libgnuefi.a not found in $(EFI_LIBDIR)" >&2; exit 1)
	@command -v $(CC) >/dev/null || \
		(echo "error: compiler not found: $(CC)" >&2; exit 1)
	@command -v $(LD) >/dev/null || \
		(echo "error: linker not found: $(LD)" >&2; exit 1)
	@command -v $(OBJCOPY) >/dev/null || \
		(echo "error: objcopy not found: $(OBJCOPY)" >&2; exit 1)

$(BOOT_OBJ): $(BOOT_C) page_tables.h net.h | check-toolchain $(OUT)
	$(CC) $(CFLAGS) -c -o $@ $<

$(PAGE_TABLES_OBJ): page_tables.c page_tables.h | check-toolchain $(OUT)
	$(CC) $(CFLAGS) -c -o $@ page_tables.c

$(BOOT_SO): $(BOOT_OBJ) $(PAGE_TABLES_OBJ) $(BOOT_LD) check-toolchain | $(OUT)
	$(LD) $(LDFLAGS) -T "$(BOOT_LD)" \
		-L"$(EFI_LIBDIR)" -o $@ "$(EFI_CRT)" $(BOOT_OBJ) $(PAGE_TABLES_OBJ) -lefi -lgnuefi

$(BOOT_EFI): $(BOOT_SO) | $(OUT)
	$(OBJCOPY) $(OBJCOPY_FLAGS) $< $@
	@test "$$($(FILE) -b $@ | grep -E -i 'PE32\\+.*x86-64|EFI application')" != "" || \
		(echo "error: $@ is not a PE32+ x86_64 EFI application" >&2; exit 1)

$(PAYLOAD_OBJ): $(PAYLOAD_C) net.h | $(OUT)
	$(CC) -O2 -ffreestanding -fPIC -fno-stack-protector -fno-asynchronous-unwind-tables \
		-fno-unwind-tables -mno-red-zone -m64 -Wall -Wextra -Werror -c -o $@ $<

$(TLS_FOUNDATION_OBJ): tls_foundation.c tls_foundation.h net.h | $(OUT)
	$(CC) -O2 -ffreestanding -fPIC -fno-stack-protector -fno-asynchronous-unwind-tables \
		-fno-unwind-tables -mno-red-zone -m64 -Wall -Wextra -Werror -c -o $@ $<

$(TLS12_OBJ): tls12.c tls12.h tls_foundation.h net.h | $(OUT)
	$(CC) -O2 -ffreestanding -fPIC -fno-stack-protector -fno-asynchronous-unwind-tables \
		-fno-unwind-tables -mno-red-zone -m64 -Wall -Wextra -Werror -c -o $@ $<

$(X509_DER_OBJ): x509_der.c x509_der.h net.h | $(OUT)
	$(CC) -O2 -ffreestanding -fPIC -fno-stack-protector -fno-asynchronous-unwind-tables \
		-fno-unwind-tables -mno-red-zone -m64 -Wall -Wextra -Werror -c -o $@ $<

$(RSA2048_OBJ): rsa2048.c rsa2048.h net.h | $(OUT)
	$(CC) -O2 -ffreestanding -fPIC -fno-stack-protector -fno-asynchronous-unwind-tables \
		-fno-unwind-tables -mno-red-zone -m64 -Wall -Wextra -Werror -c -o $@ $<

$(PAYLOAD_ELF): $(PAYLOAD_OBJ) $(TLS_FOUNDATION_OBJ) $(TLS12_OBJ) $(X509_DER_OBJ) $(RSA2048_OBJ) $(PAYLOAD_LD) | $(OUT)
	$(LD) -nostdlib -z max-page-size=0x1000 -z common-page-size=0x1000 \
		-T $(PAYLOAD_LD) -o $@ $(PAYLOAD_OBJ) $(TLS_FOUNDATION_OBJ) $(TLS12_OBJ) $(X509_DER_OBJ) $(RSA2048_OBJ)

$(PAYLOAD_BIN): $(PAYLOAD_ELF) $(PATCH_HEADER)
	$(OBJCOPY) -O binary $< $@
	NM="$(NM)" python3 $(PATCH_HEADER) $@ $(PAYLOAD_ELF)
	@test "$$(stat -c '%s' $@)" -le "$(PAYLOAD_MAX_BYTES)"

$(PF_TEST_OBJ): $(PF_TEST_C) page_tables.h | check-toolchain $(OUT)
	$(CC) $(CFLAGS) -c -o $@ $<

$(PF_TEST_SO): $(PF_TEST_OBJ) $(PAGE_TABLES_OBJ) $(BOOT_LD) check-toolchain | $(OUT)
	$(LD) $(LDFLAGS) -T "$(BOOT_LD)" \
		-L"$(EFI_LIBDIR)" -o $@ "$(EFI_CRT)" $(PF_TEST_OBJ) $(PAGE_TABLES_OBJ) -lefi -lgnuefi

$(PF_TEST_EFI): $(PF_TEST_SO) | $(OUT)
	$(OBJCOPY) $(OBJCOPY_FLAGS) $< $@
	@test "$$($(FILE) -b $@ | grep -E -i 'PE32\\+.*x86-64|EFI application')" != "" || \
		(echo "error: $@ is not a PE32+ x86_64 EFI application" >&2; exit 1)

page-protection-efi: $(PF_TEST_EFI)

test-page-protection: $(PF_TEST_EFI) | $(OUT)
	@printf 'test-only payload; ignored by page-protection EFI app\n' > "$(OUT)/unused-test-payload.krn"
	@rm -f "$(PF_TEST_IMAGE)"
	UEFI_IMAGE="$(abspath $(PF_TEST_IMAGE))" \
	UEFI_BOOTLOADER="$(abspath $(PF_TEST_EFI))" \
	UEFI_KERNEL="$(abspath $(OUT)/unused-test-payload.krn)" \
		../../tools/create-uefi-image.sh
	../../scripts/test-uefi-page-protection.sh \
		--image "$(abspath $(PF_TEST_IMAGE))" --qemu "$(QEMU)" \
		--ovmf-code "$(OVMF_CODE)" --ovmf-vars "$(OVMF_VARS)"

test-keyboard-focus: check payload
	@rm -f "$(FOCUS_TEST_IMAGE)"
	UEFI_IMAGE="$(abspath $(FOCUS_TEST_IMAGE))" \
		$(MAKE) image UEFI_KERNEL="$(abspath $(PAYLOAD_BIN))"
	python3 "$(FOCUS_TEST_SCRIPT)" --image "$(abspath $(FOCUS_TEST_IMAGE))" \
		--qemu "$(QEMU)" --ovmf-code "$(OVMF_CODE)" \
		--ovmf-vars "$(OVMF_VARS)" \
		--screenshot "$(abspath $(FOCUS_TEST_SCREEN))"

test-terminal-input: check payload
	@rm -f "$(FOCUS_TEST_IMAGE)"
	UEFI_IMAGE="$(abspath $(FOCUS_TEST_IMAGE))" \
		$(MAKE) image UEFI_KERNEL="$(abspath $(PAYLOAD_BIN))"
	python3 "$(FOCUS_TEST_SCRIPT)" --image "$(abspath $(FOCUS_TEST_IMAGE))" \
		--qemu "$(QEMU)" --ovmf-code "$(OVMF_CODE)" \
		--ovmf-vars "$(OVMF_VARS)" --terminal-input \
		--screenshot "$(abspath $(FOCUS_TEST_SCREEN))" \
		--scroll-screenshot "$(abspath $(TERMINAL_SCROLL_SCREEN))" \
			--tail-screenshot "$(abspath $(TERMINAL_TAIL_SCREEN))"

test-terminal-selection: check payload
	@rm -f "$(FOCUS_TEST_IMAGE)"
	UEFI_IMAGE="$(abspath $(FOCUS_TEST_IMAGE))" \
		$(MAKE) image UEFI_KERNEL="$(abspath $(PAYLOAD_BIN))"
	python3 "$(FOCUS_TEST_SCRIPT)" --image "$(abspath $(FOCUS_TEST_IMAGE))" \
		--qemu "$(QEMU)" --ovmf-code "$(OVMF_CODE)" \
		--ovmf-vars "$(OVMF_VARS)" --terminal-selection \
		--screenshot "$(abspath $(FOCUS_TEST_SCREEN))" \
		--selection-screenshot "$(abspath $(OUT)/terminal-selection.ppm)"

test-terminal-history: check payload
	@rm -f "$(FOCUS_TEST_IMAGE)"
	UEFI_IMAGE="$(abspath $(FOCUS_TEST_IMAGE))" \
		$(MAKE) image UEFI_KERNEL="$(abspath $(PAYLOAD_BIN))"
	python3 "$(FOCUS_TEST_SCRIPT)" --image "$(abspath $(FOCUS_TEST_IMAGE))" \
		--qemu "$(QEMU)" --ovmf-code "$(OVMF_CODE)" \
		--ovmf-vars "$(OVMF_VARS)" --terminal-history \
		--screenshot "$(abspath $(FOCUS_TEST_SCREEN))" \
		--history-screenshot "$(abspath $(OUT)/terminal-history.ppm)"

test-terminal-completion: check payload
	@rm -f "$(FOCUS_TEST_IMAGE)"
	UEFI_IMAGE="$(abspath $(FOCUS_TEST_IMAGE))" \
		$(MAKE) image UEFI_KERNEL="$(abspath $(PAYLOAD_BIN))"
	python3 "$(FOCUS_TEST_SCRIPT)" --image "$(abspath $(FOCUS_TEST_IMAGE))" \
		--qemu "$(QEMU)" --ovmf-code "$(OVMF_CODE)" \
		--ovmf-vars "$(OVMF_VARS)" --terminal-completion \
		--screenshot "$(abspath $(FOCUS_TEST_SCREEN))" \
		--completion-screenshot "$(abspath $(OUT)/terminal-completion.ppm)"

test-somali-commands: check payload
	@rm -f "$(FOCUS_TEST_IMAGE)"
	UEFI_IMAGE="$(abspath $(FOCUS_TEST_IMAGE))" \
		$(MAKE) image UEFI_KERNEL="$(abspath $(PAYLOAD_BIN))"
	python3 "$(FOCUS_TEST_SCRIPT)" --image "$(abspath $(FOCUS_TEST_IMAGE))" \
		--qemu "$(QEMU)" --ovmf-code "$(OVMF_CODE)" \
		--ovmf-vars "$(OVMF_VARS)" --somali-commands \
		--screenshot "$(abspath $(FOCUS_TEST_SCREEN))" \
		--somali-screenshot "$(abspath $(OUT)/somali-commands.ppm)"

test-window-controls: check payload
	@rm -f "$(FOCUS_TEST_IMAGE)"
	UEFI_IMAGE="$(abspath $(FOCUS_TEST_IMAGE))" \
		$(MAKE) image UEFI_KERNEL="$(abspath $(PAYLOAD_BIN))"
	python3 "$(FOCUS_TEST_SCRIPT)" --image "$(abspath $(FOCUS_TEST_IMAGE))" \
		--qemu "$(QEMU)" --ovmf-code "$(OVMF_CODE)" \
		--ovmf-vars "$(OVMF_VARS)" --window-controls \
		--screenshot "$(abspath $(FOCUS_TEST_SCREEN))" \
		--window-screenshot "$(abspath $(WINDOW_CONTROLS_SCREEN))"

test-launcher-cards: check payload
	@rm -f "$(FOCUS_TEST_IMAGE)"
	UEFI_IMAGE="$(abspath $(FOCUS_TEST_IMAGE))" \
		$(MAKE) image UEFI_KERNEL="$(abspath $(PAYLOAD_BIN))"
	python3 "$(FOCUS_TEST_SCRIPT)" --image "$(abspath $(FOCUS_TEST_IMAGE))" \
		--qemu "$(QEMU)" --ovmf-code "$(OVMF_CODE)" \
		--ovmf-vars "$(OVMF_VARS)" --launcher-cards \
		--screenshot "$(abspath $(FOCUS_TEST_SCREEN))" \
		--launcher-screenshot "$(abspath $(OUT)/launcher-cards.ppm)"

test-window-resize: check payload
	@rm -f "$(FOCUS_TEST_IMAGE)"
	UEFI_IMAGE="$(abspath $(FOCUS_TEST_IMAGE))" \
		$(MAKE) image UEFI_KERNEL="$(abspath $(PAYLOAD_BIN))"
	python3 "$(FOCUS_TEST_SCRIPT)" --image "$(abspath $(FOCUS_TEST_IMAGE))" \
		--qemu "$(QEMU)" --ovmf-code "$(OVMF_CODE)" \
		--ovmf-vars "$(OVMF_VARS)" --window-resize \
		--screenshot "$(abspath $(FOCUS_TEST_SCREEN))" \
		--resize-screenshot "$(abspath $(WINDOW_RESIZE_SCREEN))"

test-persistent-home: check payload
	@rm -f "$(HOME_TEST_IMAGE)" "$(OUT)/persistent-home.actual" "$(OUT)/persistent-home.expected" "$(OUT)/persistent-home.deleted" "$(OUT)/persistent-home.nested-deleted"
	UEFI_IMAGE="$(abspath $(HOME_TEST_IMAGE))" \
		$(MAKE) image UEFI_KERNEL="$(abspath $(PAYLOAD_BIN))"
	python3 "$(FOCUS_TEST_SCRIPT)" --image "$(abspath $(HOME_TEST_IMAGE))" \
		--qemu "$(QEMU)" --ovmf-code "$(OVMF_CODE)" \
		--ovmf-vars "$(OVMF_VARS)" --persistent-home \
		--screenshot "$(abspath $(FOCUS_TEST_SCREEN))"
	mcopy -i "$(abspath $(HOME_TEST_IMAGE))@@1048576" \
		::/FADALHOME/PERSIST "$(abspath $(OUT)/persistent-home.actual)"
	@printf 'ok' > "$(OUT)/persistent-home.expected"
	cmp "$(OUT)/persistent-home.expected" "$(OUT)/persistent-home.actual"
	@echo "PASS: raw ESP home-file bytes match after the guest reboot."
	@if mcopy -i "$(abspath $(HOME_TEST_IMAGE))@@1048576" \
		::/FADALHOME/SCRATCH "$(abspath $(OUT)/persistent-home.deleted)" >/dev/null 2>&1; then \
		rm -f "$(OUT)/persistent-home.deleted"; \
		echo "FAIL: deleted home file is still present on the ESP." >&2; exit 1; \
	else \
		echo "PASS: deleted home file is absent from the raw ESP."; \
	fi
	@if mcopy -i "$(abspath $(HOME_TEST_IMAGE))@@1048576" \
		::/FADALHOME/GUARDDIR/CHILD/NOTE "$(abspath $(OUT)/persistent-home.nested-deleted)" >/dev/null 2>&1; then \
		rm -f "$(OUT)/persistent-home.nested-deleted"; \
		echo "FAIL: deleted nested file is still present on the ESP." >&2; exit 1; \
	else \
		echo "PASS: deleted nested file is absent from the raw ESP."; \
	fi
	mdir -i "$(abspath $(HOME_TEST_IMAGE))@@1048576" ::/FADALHOME/GUARDDIR/CHILD >/dev/null
	@echo "PASS: the persistent home subdirectory remains on the raw ESP."

test-network-audit: check payload
	@rm -f "$(NETWORK_AUDIT_IMAGE)" "$(OUT)/network-audit-system.ppm"
	UEFI_IMAGE="$(abspath $(NETWORK_AUDIT_IMAGE))" \
		$(MAKE) image UEFI_KERNEL="$(abspath $(PAYLOAD_BIN))"
	python3 "$(NETWORK_AUDIT_SCRIPT)" --image "$(abspath $(NETWORK_AUDIT_IMAGE))" \
		--qemu "$(QEMU)" --ovmf-code "$(OVMF_CODE)" \
		--ovmf-vars "$(OVMF_VARS)" \
		--screenshot "$(abspath $(OUT)/network-audit-system.ppm)"

check: $(BOOT_EFI)
	@$(OBJDUMP) -f $(BOOT_EFI) | grep -E -q 'pei-x86-64|pe-x86-64' || \
		(echo "error: $(BOOT_EFI) has the wrong object format" >&2; exit 1)
	@echo "Fadal UEFI loader build passed: $(BOOT_EFI)"

image: $(BOOT_EFI) $(PAYLOAD_BIN)
	@test -n "$(UEFI_KERNEL)" || \
		(echo "usage: make image UEFI_KERNEL=path/to/fadal-uefi.krn" >&2; exit 1)
	UEFI_BOOTLOADER="$(BOOT_EFI)" \
	UEFI_KERNEL="$(UEFI_KERNEL)" \
		../../tools/create-uefi-image.sh

help:
	@echo "make                 build BOOTX64.EFI"
	@echo "make check           build and validate PE/COFF format"
	@echo "make image UEFI_KERNEL=...  build and package an ESP image"
	@echo "make page-protection-efi   build isolated EFI page-protection test"
	@echo "make test-page-protection  run test under QEMU/OVMF + isa-debug-exit"
	@echo "make test-keyboard-focus  test UEFI keyboard focus routing in QEMU/OVMF"
	@echo "make test-terminal-input  test line editing and scrollback in QEMU/OVMF"
	@echo "make test-terminal-completion  test Ctrl+Space unique command completion"
	@echo "make test-terminal-selection test mouse text selection and guest copy/paste"
	@echo "make test-window-controls test terminal window controls with QEMU/OVMF mouse"
	@echo "make test-launcher-cards test direct desktop launcher-card clicks with QEMU/OVMF mouse"
	@echo "make test-window-resize   test terminal edge/corner resize with QEMU/OVMF"
	@echo "make test-persistent-home test ESP-backed home files across a QEMU/OVMF reboot"
	@echo "make test-network-audit test UEFI SNP/HTTP capability reporting with QEMU/OVMF"
		@echo "make test-tls-foundation test SHA-256/HKDF TLS foundation vectors"
		@echo "make test-tls12 test TLS 1.2 SHA-256 PRF vector"
	@echo "make test-x509-der test bounded ASN.1 DER/X.509 shape validation"
	@echo "make test-rsa2048 test RSA-2048 PKCS#1 v1.5 SHA-256 verification"
	@echo "EFI_INC=... EFI_CRT=... EFI_LDSCRIPT=... EFI_LIBDIR=... override GNU-EFI paths"

clean:
	rm -rf $(OUT)
