CC ?= gcc
AS ?= as
LD ?= ld
OBJCOPY ?= objcopy
QEMU ?= qemu-system-i386
UEFI_IMAGE_TOOL ?= ../tools/create-uefi-image.sh

OUT := out
KERNEL_MAX_SECTORS := 120
FAT12_LBA := $(shell expr $(KERNEL_MAX_SECTORS) + 1)
FAT12_SECTORS := 64
FAT12_DATA_LBA := $(shell expr $(FAT12_LBA) + 4)
KERNEL_MAX_BYTES := $(shell expr $(KERNEL_MAX_SECTORS) \* 512)
UEFI_IMAGE ?= $(OUT)/fadal-uefi.img
UEFI_BOOTLOADER ?= $(OUT)/BOOTX64.EFI
UEFI_KERNEL ?= $(OUT)/fadal-uefi.krn
INSTALL_DIR ?= ../install

# Keep the BIOS image well below its fixed loader window as kernel features grow.
CFLAGS := -m32 -ffreestanding -fno-pie -fno-stack-protector -fno-builtin \
	-mno-sse -mno-sse2 -mno-mmx -msoft-float -fno-tree-vectorize \
	-fno-asynchronous-unwind-tables -fno-unwind-tables -DFAT12_DISK_LBA=$(FAT12_LBA) \
	-Wall -Wextra -Werror -Os -nostdinc
LDFLAGS := -m elf_i386 -T linker.ld -nostdlib

.PHONY: all clean check test-memory-window test-kernel-size test-loader-limit independence run run-vga install uefi-image phase1b-objects

all: $(OUT)/fadal-kernel.img

$(OUT):
	mkdir -p $(OUT)

$(OUT)/boot.o: boot.S $(OUT)/kernel.bin | $(OUT)
	@bytes=$$(stat -c%s $(OUT)/kernel.bin); \
	sectors=$$(( (bytes + 511) / 512 )); \
	$(AS) --32 --defsym MAX_KERNEL_SECTORS=$(KERNEL_MAX_SECTORS) \
		--defsym KERNEL_SECTORS=$$sectors -o $@ $<; \
	echo "BIOS boot sector embeds $$sectors kernel sectors (maximum $(KERNEL_MAX_SECTORS))"

$(OUT)/kernel.o: kernel.c fat12.h ata.h ramdisk.h slab.h vfs.h rtl8139.h fnet.h gitpack.h http.h identity.h auth.h fadalpkg.h fcap.h fsh_probe_abi.h | $(OUT)
	$(CC) $(CFLAGS) -c -o $@ $<

$(OUT)/fat12.o: fat12.c fat12.h | $(OUT)
	$(CC) $(CFLAGS) -c -o $@ $<


$(OUT)/ata.o: ata.c ata.h | $(OUT)
	$(CC) $(CFLAGS) -c -o $@ $<

$(OUT)/blockdev.o: blockdev.c blockdev.h ata.h | $(OUT)
	$(CC) $(CFLAGS) -c -o $@ $<

$(OUT)/fadalfs.o: fadalfs.c fadalfs.h blockdev.h ata.h | $(OUT)
	$(CC) $(CFLAGS) -c -o $@ $<

$(OUT)/ramdisk.o: ramdisk.c ramdisk.h | $(OUT)
	$(CC) $(CFLAGS) -c -o $@ $<

$(OUT)/slab.o: slab.c slab.h | $(OUT)
	$(CC) $(CFLAGS) -c -o $@ $<

$(OUT)/vfs.o: vfs.c vfs.h fat12.h ramfs.h | $(OUT)
	$(CC) $(CFLAGS) -c -o $@ $<

$(OUT)/fadalpkg.o: fadalpkg.c fadalpkg.h vfs.h | $(OUT)
	$(CC) $(CFLAGS) -c -o $@ $<

$(OUT)/fcap.o: fcap.c fcap.h | $(OUT)
	$(CC) $(CFLAGS) -c -o $@ $<

$(OUT)/ramfs.o: ramfs.c ramfs.h ramdisk.h vfs.h | $(OUT)
	$(CC) $(CFLAGS) -c -o $@ $<

$(OUT)/fscan.o: fscan.c fscan.h vfs.h | $(OUT)
	$(CC) $(CFLAGS) -c -o $@ $<

$(OUT)/rtl8139.o: rtl8139.c rtl8139.h | $(OUT)
	$(CC) $(CFLAGS) -c -o $@ $<

$(OUT)/fnet.o: fnet.c fnet.h http.h rtl8139.h | $(OUT)
	$(CC) $(CFLAGS) -Os -c -o $@ $<

$(OUT)/gitpack.o: gitpack.c gitpack.h | $(OUT)
	$(CC) $(CFLAGS) -c -o $@ $<

$(OUT)/http.o: http.c http.h | $(OUT)
	$(CC) $(CFLAGS) -Os -c -o $@ $<

$(OUT)/auth.o: auth.c auth.h gitpack.h | $(OUT)
	$(CC) $(CFLAGS) -c -o $@ $<

$(OUT)/fsh.o: fsh.c fsh_probe_abi.h | $(OUT)
	$(CC) $(CFLAGS) -c -o $@ $<

$(OUT)/fsh_probe.o: fsh_probe.S fsh_probe_abi.h | $(OUT)
	$(CC) $(CFLAGS) -c -o $@ $<

$(OUT)/fsh.elf: $(OUT)/fsh.o $(OUT)/fsh_probe.o fsh.ld
	$(LD) -m elf_i386 -T fsh.ld -nostdlib -o $@ $(OUT)/fsh.o $(OUT)/fsh_probe.o

$(OUT)/fsh.bin: $(OUT)/fsh.elf
	$(OBJCOPY) -O binary $< $@

$(OUT)/fsh_blob.o: $(OUT)/fsh.bin
	$(OBJCOPY) -I binary -O elf32-i386 -B i386 $< $@
	$(OBJCOPY) --add-section .note.GNU-stack=/dev/null \
		--set-section-flags .note.GNU-stack=readonly,contents $@

$(OUT)/interrupts.o: interrupts.S kernel.c | $(OUT)
	$(AS) --32 -o $@ $<

$(OUT)/kernel.elf: $(OUT)/kernel.o $(OUT)/fat12.o $(OUT)/ata.o $(OUT)/ramdisk.o $(OUT)/ramfs.o $(OUT)/fscan.o $(OUT)/rtl8139.o $(OUT)/fnet.o $(OUT)/gitpack.o $(OUT)/http.o $(OUT)/auth.o $(OUT)/slab.o $(OUT)/vfs.o $(OUT)/fadalpkg.o $(OUT)/fcap.o $(OUT)/fsh_blob.o $(OUT)/interrupts.o linker.ld
	$(LD) $(LDFLAGS) -o $@ $(OUT)/kernel.o $(OUT)/fat12.o $(OUT)/ata.o $(OUT)/ramdisk.o $(OUT)/ramfs.o $(OUT)/fscan.o $(OUT)/rtl8139.o $(OUT)/fnet.o $(OUT)/gitpack.o $(OUT)/http.o $(OUT)/auth.o $(OUT)/slab.o $(OUT)/vfs.o $(OUT)/fadalpkg.o $(OUT)/fcap.o $(OUT)/fsh_blob.o $(OUT)/interrupts.o

phase1b-objects: $(OUT)/blockdev.o $(OUT)/fadalfs.o
	@echo "FadalFS Phase 1B objects compiled: $^"

$(OUT)/kernel.bin: $(OUT)/kernel.elf
	$(OBJCOPY) -O binary $< $@
	../scripts/check-bios-kernel-size.sh $@ $(KERNEL_MAX_BYTES)

$(OUT)/boot.bin: $(OUT)/boot.o
	$(OBJCOPY) -O binary --only-section=.text $< $@
	@test "$$(stat -c%s $@)" -eq 512 || \
		(echo "boot sector must be exactly 512 bytes" >&2; exit 1)

$(OUT)/fadal-kernel.img: $(OUT)/boot.bin $(OUT)/kernel.bin
	dd if=/dev/zero of=$@ bs=512 count=$$((1 + $(KERNEL_MAX_SECTORS) + $(FAT12_SECTORS))) status=none
	dd if=$(OUT)/boot.bin of=$@ conv=notrunc status=none
	dd if=$(OUT)/kernel.bin of=$@ bs=512 seek=1 conv=notrunc status=none

independence: $(OUT)/kernel.elf
	@test -z "$$(nm -u $(OUT)/kernel.elf)" || \
		(echo "kernel has unresolved host/runtime symbols" >&2; nm -u $(OUT)/kernel.elf; exit 1)
	@! rg -n '#include[[:space:]]*<' . --glob '*.c' --glob '*.h' --glob '!out/**' --glob '!uefi/**'
	@echo "Fadal independence guard passed: freestanding, no host headers, no unresolved symbols"

check: clean independence $(OUT)/fadal-kernel.img
	@command -v $(QEMU) >/dev/null || \
		(echo "$(QEMU) is required for the boot smoke test" >&2; exit 1)
		@timeout 5s $(QEMU) -accel tcg -boot c -drive format=raw,file=$(OUT)/fadal-kernel.img \
			-netdev user,id=fadalnet -device rtl8139,netdev=fadalnet \
		-serial file:$(OUT)/smoke.log -display none -no-reboot -no-shutdown >/dev/null 2>&1 || \
		test $$? -eq 124
		@grep -q "FADAL KERNEL ONLINE" $(OUT)/smoke.log
		@grep -q "capabilities: bounded registry self-test passed" $(OUT)/smoke.log
	@grep -q "memory: BIOS E820 map accepted" $(OUT)/smoke.log
		@grep -q "disk: ATA primary-master IDENTIFY passed" $(OUT)/smoke.log
		@grep -q "network: RTL8139 PCI NIC detected; RX/TX DMA online" $(OUT)/smoke.log
		@grep -q "network: Ethernet II + ARP + IPv4 checksum foundation passed" $(OUT)/smoke.log
		@grep -q "network: TCP buffered stream, HTTP adapter, and Git pkt-line self-test passed" $(OUT)/smoke.log
		@grep -q "network: bounded HTTP/1 response parser self-test passed" $(OUT)/smoke.log
		@grep -q "memory: 16 MiB identity paging online" $(OUT)/smoke.log
		@grep -q "memory: slab caches online (process, fat12_dirent)" $(OUT)/smoke.log
		@grep -q "memory: slab allocation/reuse self-test passed" $(OUT)/smoke.log
		@grep -q "memory: process slab exhausted cleanly at 8 objects" $(OUT)/smoke.log
		@grep -q "memory: heap stress passed (30 blocks; allocator limit verified)" $(OUT)/smoke.log
		@grep -Eq "filesystem: FAT12 formatted; KERNEL.TXT written|vfs: FAT12 backend mounted; root directory recognized" $(OUT)/smoke.log
				@grep -Eq "vfs: FAT12 backend mounted; root directory recognized \([236] entries\)" $(OUT)/smoke.log
				@grep -q "filesystem: path-aware root read and native directory lookup passed" $(OUT)/smoke.log
				@grep -q "filesystem: nested native write/read/list passed" $(OUT)/smoke.log
						@grep -Eq "filesystem: allocated clusters (3; free clusters 56|4; free clusters 55|5; free clusters 54|8; free clusters 51|9; free clusters 50|10; free clusters 49)|filesystem: mounted KERNEL.TXT verified" $(OUT)/smoke.log
	@grep -Eq "disk: ATA LBA28 persisted FAT12 volume|disk: FAT12 remount read-only verification passed" $(OUT)/smoke.log
	@grep -Eq "disk: ATA sector cache served read-back|disk: ATA primary-master IDENTIFY passed" $(OUT)/smoke.log
		@grep -Eq "filesystem: ATA read-back verified KERNEL.TXT|filesystem: mounted KERNEL.TXT verified" $(OUT)/smoke.log
	@grep -q "memory: dynamic heap self-test passed (2 pages)" $(OUT)/smoke.log
	@grep -q "memory: page allocation self-test passed" $(OUT)/smoke.log
	@grep -q "timer: PIT IRQ0 online at 100 Hz" $(OUT)/smoke.log
	@grep -q "syscalls: int 0x80 ABI gate online" $(OUT)/smoke.log
				@grep -q "process: dynamic PID allocator online; 2 processes ready" $(OUT)/smoke.log
						@grep -q "memory: per-process address-space isolation verified" $(OUT)/smoke.log
						@grep -q "scheduler: round-robin ready selection passed" $(OUT)/smoke.log
						@grep -q "scheduler: initial ring-3 contexts validated" $(OUT)/smoke.log
						@grep -q "memory: private user-page map and release passed" $(OUT)/smoke.log
						@grep -q "process: address-space cleanup and PID-slot reuse passed" $(OUT)/smoke.log
						@grep -q "process: parent-child wait status and reaping passed" $(OUT)/smoke.log
						@grep -q "keyboard: PS/2 IRQ1 interactive shell online" $(OUT)/smoke.log
				@grep -q "userspace: FSH.BIN loaded from FAT12; ring-3 entry ready" $(OUT)/smoke.log
				@grep -q "memory: kernel/user page flags verified" $(OUT)/smoke.log
				@grep -q "shell: FSH disk executable selected" $(OUT)/smoke.log
				@grep -q "Fadal TTY ready; FSH.BIN owns user shell" $(OUT)/smoke.log
				@grep -q "fsh: disk executable online" $(OUT)/smoke.log
					@grep -q "commands: help login passwd whoami mount ls cat stat fscan fnet-scan github fadal KERNEL.TXT exit" $(OUT)/smoke.log
					@grep -q "syscall: stat dispatch; metadata copyout validated" $(OUT)/smoke.log
					@grep -q "syscall: seek dispatch; file offset validated" $(OUT)/smoke.log
							@grep -q "syscall: wait dispatch; child status validated" $(OUT)/smoke.log
							@grep -q "syscall: listdir dispatch; VFS root enumerated" $(OUT)/smoke.log
						@grep -q "scheduler: timer context switch and CR3 reload passed" $(OUT)/smoke.log
	@grep -q "syscall: ring-3 entry" $(OUT)/smoke.log
	@grep -q "syscall: get_ticks dispatch" $(OUT)/smoke.log
	@grep -q "syscall: getppid dispatch; parent PID returned" $(OUT)/smoke.log
	@grep -q "syscall: sleep dispatch; timer wake scheduled" $(OUT)/smoke.log
	@grep -q "syscall: mmap dispatch; user page mapped" $(OUT)/smoke.log
	@grep -q "syscall: getring dispatch; ring-3 confirmed" $(OUT)/smoke.log
			@grep -q "syscall: getdevice dispatch; keyboard and TTY status returned" $(OUT)/smoke.log
		@grep -q "keyboard: Shift, Caps Lock, and US punctuation map passed" $(OUT)/smoke.log
		@grep -q "syscall: setpriority dispatch; scheduler priority updated" $(OUT)/smoke.log
	@grep -q "syscall: netloop dispatch; loopback packet delivered" $(OUT)/smoke.log
	@grep -q "smp: CPUID topology detected" $(OUT)/smoke.log
	@grep -q "syscall: getcpus dispatch; SMP topology reported" $(OUT)/smoke.log
	@grep -q "smp: AP startup guarded; single-BSP IPI path armed" $(OUT)/smoke.log
	@grep -q "syscall: getipi dispatch; AP startup/IPI state reported" $(OUT)/smoke.log
	@grep -q "sync: spinlock and mutex self-test passed" $(OUT)/smoke.log
		@grep -q "syscall: getsync dispatch; spinlock and mutex status returned" $(OUT)/smoke.log
		@grep -q "syscall: getfs dispatch; generic VFS lookup returned" $(OUT)/smoke.log
			@grep -q "vfs: RAMFS driver mounted at /ram; read/write self-test passed" $(OUT)/smoke.log
			@grep -q "packages: canonical manifest verifier self-test passed" $(OUT)/smoke.log
			@grep -q "security: FScan audit passed; loopback-only boundary verified" $(OUT)/smoke.log
		@grep -q "\[KLOG 1 #1\] structured logging online" $(OUT)/smoke.log
	@grep -q "syscall: getlog dispatch; structured log state returned" $(OUT)/smoke.log
	@grep -q "storage: RAM-disk sector read/write and checksum passed" $(OUT)/smoke.log
		@grep -q "syscall: getramdisk dispatch; RAM-disk integrity returned" $(OUT)/smoke.log
		@grep -q "syscall: getsecurity dispatch; FScan audit returned" $(OUT)/smoke.log
		@grep -q "syscall: getuid dispatch; FSH identity returned" $(OUT)/smoke.log
		@grep -q "syscall: getgid dispatch; FSH group returned" $(OUT)/smoke.log
		@grep -q "syscall: getcaps dispatch; capability set returned" $(OUT)/smoke.log
		@grep -q "syscall: get_pid dispatch" $(OUT)/smoke.log
			@grep -q "syscall: read dispatch; nonblocking TTY queue read" $(OUT)/smoke.log
			@grep -q "syscall: yield dispatch; cooperative scheduler point" $(OUT)/smoke.log
		@grep -q "syscall: write dispatch; user buffer validated" $(OUT)/smoke.log
					@grep -q "syscall: open dispatch; descriptor allocated" $(OUT)/smoke.log
					@grep -q "syscall: close dispatch; descriptor released" $(OUT)/smoke.log
					@grep -q "filesystem: descriptor-backed KERNEL.TXT read verified" $(OUT)/smoke.log
		@grep -q "syscall: exec dispatch; process created" $(OUT)/smoke.log
	@dd if=$(OUT)/fadal-kernel.img bs=512 skip=$(FAT12_DATA_LBA) count=1 status=none | grep -a -q "FADAL FAT12 write"
	@echo "Fadal Kernel boot smoke test passed"
	@$(MAKE) --no-print-directory test-kernel-size
	@$(MAKE) --no-print-directory test-loader-limit QEMU="$(QEMU)"
	@$(MAKE) --no-print-directory test-memory-window QEMU="$(QEMU)"
	@$(MAKE) --no-print-directory test-write-protection

test-kernel-size:
	@set -eu; tmp=$$(mktemp -d); trap 'rm -rf "$$tmp"' EXIT; \
		truncate -s $(KERNEL_MAX_BYTES) "$$tmp/at-limit.bin"; \
		../scripts/check-bios-kernel-size.sh "$$tmp/at-limit.bin" $(KERNEL_MAX_BYTES); \
		truncate -s $$(( $(KERNEL_MAX_BYTES) + 1 )) "$$tmp/over-limit.bin"; \
		if ../scripts/check-bios-kernel-size.sh "$$tmp/over-limit.bin" $(KERNEL_MAX_BYTES) >"$$tmp/reject.log" 2>&1; then \
			echo "over-limit kernel image unexpectedly passed the size guard" >&2; exit 1; \
		fi; \
		grep -q "maximum is $(KERNEL_MAX_BYTES) bytes" "$$tmp/reject.log"; \
		echo "PASS: BIOS kernel size guard accepts the exact ceiling and rejects one byte over."

test-loader-limit: $(OUT)/fadal-kernel.img $(OUT)/boot.o
	@../scripts/test-bios-loader-limit.sh $(OUT)/fadal-kernel.img $(OUT)/boot.o $(KERNEL_MAX_SECTORS) "$(QEMU)"

test-write-protection:
	@grep -q "memory: CR0.WP blocked supervisor write to kernel read-only page" $(OUT)/smoke.log
	@grep -q "memory: ring-3 fault match gate rejects near-matches" $(OUT)/smoke.log
	@grep -q "memory: ring-3 write to read-only FSH code blocked; byte unchanged" $(OUT)/smoke.log
	@grep -q "fsh: disk executable online" $(OUT)/smoke.log
	@grep -q "memory: read-only kernel mappings preserved in process spaces" $(OUT)/smoke.log
	@echo "PASS: BIOS supervisor/user write protection and fail-closed fault checks passed."

test-memory-window: $(OUT)/fadal-kernel.img
	@command -v $(QEMU) >/dev/null || \
		(echo "$(QEMU) is required for the memory-window test" >&2; exit 1)
	@set -e; for memory in 16M 32M 64M; do \
		log="$(OUT)/memory-window-$$memory.log"; \
		rm -f "$$log"; \
		set +e; timeout 5s $(QEMU) -accel tcg -m "$$memory" -boot c \
			-drive format=raw,file=$(OUT)/fadal-kernel.img \
			-netdev user,id=fadalnet -device rtl8139,netdev=fadalnet \
			-serial file:"$$log" -display none -no-reboot -no-shutdown \
			>/dev/null 2>&1; status=$$?; set -e; \
		if [ "$$status" -ne 124 ]; then \
			echo "QEMU memory-window boot at $$memory exited with status $$status" >&2; exit 1; \
		fi; \
		grep -q "memory: 64 MiB identity map cap online" "$$log"; \
		grep -q "memory: BIOS E820 map accepted" "$$log"; \
		if [ "$$memory" = "16M" ]; then \
			grep -q "memory: high-page window unavailable; allocator stayed E820-bounded" "$$log"; \
			if grep -q "memory: high-page allocation, touch, free, and reuse passed" "$$log"; then \
				echo "unexpected high-page allocation at $$memory" >&2; exit 1; \
			fi; \
		else \
			grep -q "memory: high-page allocation, touch, free, and reuse passed" "$$log"; \
			grep -q "memory: E820, reserved-low, and out-of-window bounds passed" "$$log"; \
		fi; \
		echo "Fadal 64 MiB memory-window QEMU test passed at $$memory"; \
	done

install: check
	mkdir -p "$(INSTALL_DIR)"
	install -m 0644 $(OUT)/fadal-kernel.img "$(INSTALL_DIR)/fadal-kernel.img"
	@echo "Fadal BIOS install image: $(INSTALL_DIR)/fadal-kernel.img"

run: $(OUT)/fadal-kernel.img
		$(QEMU) -accel tcg -boot c -drive format=raw,file=$(OUT)/fadal-kernel.img \
			-netdev user,id=fadalnet -device rtl8139,netdev=fadalnet \
			-serial stdio -display none -no-reboot -no-shutdown

run-vga: $(OUT)/fadal-kernel.img
		$(QEMU) -accel tcg -boot c -drive format=raw,file=$(OUT)/fadal-kernel.img \
			-netdev user,id=fadalnet -device rtl8139,netdev=fadalnet \
			-serial stdio -no-reboot -no-shutdown

uefi-image:
	UEFI_IMAGE="$(UEFI_IMAGE)" \
	UEFI_BOOTLOADER="$(UEFI_BOOTLOADER)" \
	UEFI_KERNEL="$(UEFI_KERNEL)" \
		$(UEFI_IMAGE_TOOL)

clean:
	rm -rf $(OUT)
