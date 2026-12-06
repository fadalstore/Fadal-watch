# FadalOS Build Guide

This guide defines the supported build paths. Run commands from the repository root unless a command changes directory explicitly.

## Fast path

On a prepared Linux or Termux environment:

```sh
scripts/bootstrap-fadalwatch.sh
```

The script builds the BIOS image, runs the canonical smoke test, copies the result to `artifacts/fadal-kernel.img`, and writes `artifacts/SHA256SUMS`.

To build without starting QEMU:

```sh
scripts/bootstrap-fadalwatch.sh --no-check
```

To run the complete repository validator:

```sh
scripts/validate-repo.sh
```

## BIOS kernel

The BIOS path is the primary reproducible build.

```sh
make -C kernel clean all
make -C kernel check
make -C kernel run
make -C kernel run-vga
```

The image is written to `kernel/out/fadal-kernel.img`. The BIOS loader reserves at most 120 kernel sectors (61,440 bytes) and embeds the actual rounded-up sector count in the boot sector; it halts before disk I/O if that byte is zero or exceeds 120. The kernel binary is checked against the same byte ceiling before packaging. The raw-disk layout keeps the boot sector at LBA 0, reserves LBAs 1–120 for the kernel, and places the FAT12 volume at LBA 121 (data begins at LBA 125). `check` must remain the required pre-push test because it verifies the serial boot trace, FAT12 persistence, VFS, scheduler, syscalls, network path, and independence guard. It also tests the exact byte ceiling and one-byte-over rejection, boots QEMU at the maximum 120-sector load count over the reserved kernel window, verifies a 121-sector count is rejected before kernel entry, and runs the 16/32/64 MiB memory-window matrix. The 16 MiB boot is a negative control, while the larger boots verify an eligible page above 16 MiB can be allocated, touched, freed, and reused. The networking self-test validates SYN/SYN-ACK sequence numbers and repeat-SYN behavior, rejects a truncated IP/TCP frame, then injects even- and odd-sized synthetic TCP segments across multiple reads to verify checksum handling, duplicate/out-of-order rejection, receive-window backpressure, and ring-buffer wrap. It also streams a fragmented synthetic HTTP response through the TCP receive ring and parser adapter, checking the decoded body; the Makefile asserts the combined serial pass line.

The BIOS boot trace also includes a keyboard translation self-test for
independent Shift/Caps Lock behavior and representative US shifted punctuation.

`scripts/package-utm.sh` is the legacy Phase 1 packager: it updates the Phase 1 BIOS profile, both Phase 1 ZIP aliases, the installer hashes, and `artifacts/SHA256SUMS`. Do not use it when the Phase 1 release is frozen. For the separate Phase 2 package, build and test both images, then run:

```sh
make -C kernel/uefi clean check payload
UEFI_KERNEL="$PWD/kernel/uefi/out/fadal-uefi.krn" make -C kernel/uefi image
scripts/package-phase2-utm.sh
sha256sum -c FadalOS-Phase2.6-UTM-iOS.zip.sha256
```

The Phase 2.6 packager stages fresh profile copies, keeps the BIOS SeaBIOS/`pc` image separate from the UEFI ESP image, writes per-image and archive checksums, and outputs the separately versioned `FadalOS-Phase2.6-UTM-iOS.zip`. It does not overwrite the P2.5 ZIP or alter either Phase 1 archive, installer hash, or manifest. Its default BIOS profile has 128 MiB guest RAM; the BIOS allocator maps at most 64 MiB and remains capped at 16 MiB if E820 is unavailable. The current BIOS image reserves up to 120 kernel sectors and moves its FAT12 volume to LBA 121. Do not overwrite `Data/fadal-uefi.img` with the BIOS disk.

To build the separately versioned P2.8 package without replacing the P2.6 archive, build both images and pass an explicit output ZIP plus the matching versioned README:

```sh
make -C kernel check
make -C kernel/uefi clean check payload
make -C kernel uefi-image \
  UEFI_BOOTLOADER="$PWD/kernel/uefi/out/BOOTX64.EFI" \
  UEFI_KERNEL="$PWD/kernel/uefi/out/fadal-uefi.krn"
PACKAGE_README="$PWD/docs/PHASE2.8_PACKAGE_README.md" \
  scripts/package-phase2-utm.sh \
  "$PWD/kernel/out/fadal-kernel.img" \
  "$PWD/kernel/out/fadal-uefi.img" \
  "$PWD/FadalOS-Phase2.8-UTM-iOS.zip"
sha256sum -c FadalOS-Phase2.8-UTM-iOS.zip.sha256
```

The packager accepts `PACKAGE_README` as an optional environment override; its default README and output remain the historical P2.6 values. Keep Phase 1, P2.5, P2.6, and P2.8 archives frozen.

To create the separate P2.10 UTM candidate, use its versioned README and a new
explicit output filename. The existence guard prevents accidental replacement:

```sh
test ! -e FadalOS-Phase2.10-UTM-iOS.zip
test ! -e FadalOS-Phase2.10-UTM-iOS.zip.sha256
make -C kernel check
make -C kernel/uefi clean check payload
make -C kernel uefi-image \
  UEFI_IMAGE="$PWD/kernel/out/fadal-uefi.img" \
  UEFI_BOOTLOADER="$PWD/kernel/uefi/out/BOOTX64.EFI" \
  UEFI_KERNEL="$PWD/kernel/uefi/out/fadal-uefi.krn"
PACKAGE_README="$PWD/docs/PHASE2.10_PACKAGE_README.md" \
  scripts/package-phase2-utm.sh \
  "$PWD/kernel/out/fadal-kernel.img" \
  "$PWD/kernel/out/fadal-uefi.img" \
  "$PWD/FadalOS-Phase2.10-UTM-iOS.zip"
sha256sum -c FadalOS-Phase2.10-UTM-iOS.zip.sha256
```

The packager checks ZIP integrity, internal image hashes, and byte equality with
the built images. P2.10's QEMU/OVMF evidence is limited to DHCP and a plaintext
GET to its bounded local fixture; DNS/hostname, Internet, and HTTPS remain
unverified. Do not replace any earlier versioned archive.

The same boot check runs the independent HTTP/1 response parser tests even if no
NIC is available. They cover fixed-length and close-delimited bodies, chunked
transfer with trailers, a `100 Continue` interim response, split input, framing
ambiguity and duplicate-header rejection, malformed status codes, and
incomplete-body EOF rejection. This is parser-only
coverage; it does not validate TLS or HTTPS transport.

The default compiler variables can be overridden when a toolchain uses different names:

```sh
make -C kernel CC=clang AS=as LD=ld OBJCOPY=objcopy
```

## UEFI payload

The UEFI path requires GNU-EFI development files and an x86_64 linker environment.

```sh
make -C kernel/uefi clean check
make -C kernel/uefi payload
rm -f kernel/out/fadal-uefi.img
make -C kernel/uefi image \
  UEFI_KERNEL="$PWD/kernel/uefi/out/fadal-uefi.krn"
make -C kernel/uefi test-window-controls
```

The resulting image is `kernel/out/fadal-uefi.img`. The QEMU/OVMF window-controls
test boots the desktop and exercises mouse controls, Files keyboard navigation
with a 20-entry fixture (including scrolling beyond the first 15 rows), and the
browser controls. Test fixtures are injected into a temporary copy of the image.
The payload ELF now has
separate page-aligned `R`, `R-X`, `R`, and `RW` load segments for metadata,
text, rodata, and data/BSS; the previous RWX linker warning is gone. At runtime,
the EFI loader allocates page-aligned memory and installs `R/NX`, `RX`, `R/NX`,
and `RW/NX` PTE permissions respectively. It enables `EFER.NXE` and `CR0.WP`,
splitting firmware 1 GiB/2 MiB mappings into 4 KiB leaves when necessary. It
preflights the complete payload mapping before changing permissions and refuses
to enter a v3 payload if NX or the required page-table layout is unavailable.

FDL64 v3 preserves the fixed 32-byte base header and its existing fields. A
40-byte `FPM1` segment-layout descriptor follows that header and gives the
page-aligned text, rodata, data, and BSS boundaries; `memory_size` records the
complete runtime extent while the EFI file size records bytes on disk. The
loader reads the file into the full page-aligned allocation, zeroes the rest of
the runtime pages (including BSS), validates the descriptor, and only then
applies permissions and transfers control. The walker preserves inherited
parent permissions and changes only the target 4 KiB leaf, so neighboring
firmware mappings are not made more permissive. Legacy v2 images remain loadable
for compatibility, but are explicitly warned and do not receive W^X protection.
The UEFI desktop terminal keeps a fixed 64-line by 160-character scrollback and
draws console output and keyboard echo into the GOP framebuffer. Keyboard focus
is explicit: `Tab` toggles terminal/desktop focus, and input is suppressed while
the desktop or Start menu owns focus. Mouse AUX bytes are routed separately from
PS/2 keyboard bytes.

### Isolated page-protection test

The test application is a separate EFI image and uses the same
`page_tables.c` walker as the production loader; it does not call Linux/Ubuntu
kernel APIs. Under a private #PF IDT it first sets NX and verifies an
instruction-fetch fault (`CR2` points at the test page; error bits `P=1,
W=0, U=0, I/D=1`), then clears NX and confirms execution works. It next makes
the code page read-only, enables `CR0.WP`, attempts a supervisor write, and
verifies the expected present/write fault (`P=1, W=1, U=0`), unchanged byte,
and continued execution. Fixed assembly recovery entries resume after each
expected fault. The test restores the original PTE path, any split mappings,
`CR0`, and IDT, then frees its test page. The shared helper clears `CR0.WP`
only briefly while editing page tables and restores it afterward. The test also
asserts that changing the leaf never alters inherited parent RW/NX permissions.

With GNU-EFI, QEMU, OVMF, `sfdisk`, `mkfs.fat`, `mcopy`, and `timeout` installed,
run:

```sh
make -C kernel/uefi test-page-protection
```

The host-side runner copies the OVMF variable store into a temporary file and
maps QEMU exit status 33 to PASS (`0x10` written by the guest), 35 to FAIL
(`0x11`), and 37 to SKIP (`0x12`). SKIP means CPU NX, the firmware IDT, or the
four-level identity-mapped page-table layout is unsupported; it is not a
successful protection test. Other statuses and timeouts are harness errors.
Override `QEMU`, `OVMF_CODE`, or `OVMF_VARS` when the tools or firmware images
are installed elsewhere. A separate production image boot should also be
checked after loader or page-table changes; compilation and the isolated test
alone do not prove that the desktop survives the production handoff.

Run the production keyboard-focus regression under QEMU/OVMF with:

```sh
make -C kernel/uefi test-keyboard-focus
```

The test types while desktop focus is active and verifies that those characters
do not reach the shell, then returns focus to the terminal and executes `help`.
It saves a framebuffer capture at `kernel/uefi/out/keyboard-focus.ppm` for visual
inspection. QEMU and OVMF paths can be overridden with `QEMU`, `OVMF_CODE`, and
`OVMF_VARS` make variables.

Run the expanded terminal interaction regression with:

```sh
make -C kernel/uefi test-terminal-input
```

It additionally reconstructs commands using cursor movement, insertion,
Home/End/Right, Delete, and mid-line Backspace, then fills the bounded scrollback
and verifies that `PageUp`/`PageDown` change and restore the framebuffer view.
The captures are `kernel/uefi/out/terminal-scrollback.ppm` and
`kernel/uefi/out/terminal-tail.ppm`. The editor keeps input on the current
visible prompt row; the terminal follows new output by default, and the paging
keys move through the retained 64-line history.

Run the terminal-selection and guest clipboard regression with:

```sh
make -C kernel/uefi test-terminal-selection
```

It drags across the visible `help` output, verifies the selection highlight in a
framebuffer pixel, copies with `Ctrl+C`, and pastes/executes the copied command
with `Ctrl+V`. It also checks that focus loss and resize remove the visible
selection while leaving the bounded guest clipboard usable. Selection covers
visible terminal cells only; the fixed 4 KiB copy buffer is separate from the
host clipboard, and pasted line breaks become spaces. The capture is
`kernel/uefi/out/terminal-selection.ppm`. The broader `test-terminal-input`
regression remains focused on cursor editing and scrollback; run the dedicated
selection target separately for this coverage.

Run the terminal command-history regression with:

```sh
make -C kernel/uefi test-terminal-history
```

The QEMU/OVMF test verifies that empty submissions are not saved, Up recalls the
last non-empty command, Down restores an unsent draft, and recalled commands can
be edited before execution. It submits nine distinct commands and confirms the
fixed eight-entry history wraps and clamps at the oldest retained command. It
then runs the `history` built-in and compares the exact eight listed commands in
oldest-to-newest order, including the submitted `history` command. The history
is bounded guest memory and is not persistent across reboot. The final
framebuffer is saved to `kernel/uefi/out/terminal-history.ppm`.

Run the terminal window-controls regression with:

```sh
make -C kernel/uefi test-window-controls
```

The test drives the emulated PS/2 mouse under QEMU/OVMF and checks minimize,
maximize, restore, taskbar restore, close, and reopening the same terminal
session from Start > Terminal. The titlebar buttons are ordered minimize,
maximize/restore, and close from left to right. Close hides the terminal surface
without terminating the freestanding shell loop; the taskbar button or Start
menu can restore that in-memory session. The PS/2 setup now waits for device
ACK/RESEND responses so command replies cannot desynchronize subsequent mouse
packets. The final framebuffer is saved to
`kernel/uefi/out/window-controls.ppm`.
The same regression holds the pointer down while moving across Start and checks
that the menu does not toggle repeatedly. Click actions run only on a press edge;
unchanged mouse packets are ignored, and normal pointer movement uses a small
saved-under cursor update rather than repainting the full desktop.
It also launches **Start > Files** and verifies that ESP-backed home entries and
a selected-file preview render, then launches **Start > System** and checks that
the capability panel is visible. Finally it launches **Start > Browser**, tests
URL keyboard editing and Enter handling, and follows the Downloads shortcut back
to the persistent folder in Files. The payload boot trace includes an HTML-to-text
self-test covering basic entities, line breaks, and removal of script/style text.
Files previews remain read-only. Apps close with Escape or their titlebar close
button. The default QEMU/OVMF firmware has no UEFI HTTP service, so this regression
checks the browser's explicit unavailable/status UI, not a live network fetch.

Run the terminal window-resize regression with:

```sh
make -C kernel/uefi test-window-resize
```

The QEMU/OVMF test checks repeated narrow/wide cycles with long output, confirms
that the active command editor survives those cycles, and checks that a PageUp
scrollback anchor remains stable and PageDown returns to live output. It also
types a 45-character command, shrinks the terminal to its minimum width, restores
the original width, and compares the terminal framebuffer region before submitting
the command. The editor keeps its full 95-character bound and horizontally
scrolls the visible prompt slice around the cursor instead of truncating input.
The test also checks inward/outward drags on all four edges, a bottom-right corner
resize, minimum window dimensions, and restoration of the original bounds.
Single-edge resizing keeps the opposite edge anchored; resizing is clamped to the
framebuffer work area. Text reflows between soft wraps while preserving explicit
newlines. The final geometry capture is
`kernel/uefi/out/window-resize.ppm`.

Run the persistent-home regression with:

```sh
make -C kernel/uefi test-persistent-home
```

The test boots a fresh ESP under QEMU/OVMF, checks the seeded `/home/root`
files, changes to `/etc`, verifies `pwd`, reads `motd` relative to `/etc`,
resolves a relative `cd` back to `/home/root`, and reads the seeded README. It
creates and overwrites `persist`, deletes `scratch`, creates `guarddir`, then
writes, lists, reads, and deletes a nested file there. After reboot, it verifies
the directory and nested file survived, removes the nested file, and confirms
out-of-home and directory operations are refused. `mcopy` checks the raw FAT32
contents: both deleted files are absent and `guarddir` remains present.
The UEFI loader backs `/home/root` with `FADALHOME` at the ESP root. The prompt
reflects the current directory; `cd`, `ls`, `cat`, `write`, `mkdir`, and `rm`
accept normalized absolute or relative paths with `.` and `..`. `mkdir` creates
one directory at a time and requires its parent to exist. `/etc` files are
read-only, writes/deletes stay within `/home/root`, directory removal/replacement
is refused, and each stored file is capped at 4096 bytes. This is persistent
storage, not yet a general VFS: multi-user permissions/isolation and power-loss
journaling are not implemented.

The UEFI desktop keeps Boot Services active so it can discover the EFI HTTP
protocol or its HTTP Service Binding protocol. When firmware provides it, the
terminal accepts:

```text
download http://host/path FILE
```

The response is bounded to 64 KiB and is written to the ESP. Firmware without
an HTTP driver is detected at boot and the command reports that the service is
unavailable. An EFI_HTTP service may also be created through HTTP Service
Binding when direct `LocateProtocol(EFI_HTTP)` finds no existing instance; this
is still firmware-provided HTTP, not a host-side download fallback.

To audit the network protocols actually exposed by the firmware, run:

```sh
make -C kernel/uefi test-network-audit
```

The regression compares SNP, HTTP Service Binding, and EFI_HTTP diagnostics with
the `net` command, then tests a bounded HTTP GET to the local fixture with QEMU
`e1000` and `restrict=on`. On the tested QEMU 8.2.2 / OVMF 2024.02-2ubuntu0.10
setup, three SNP handles were present. `LocateProtocol(EFI_HTTP)` returned
`Not Found`, while HTTP Service Binding was available and `CreateChild` and
`OpenProtocol` both succeeded. DHCP through EFI_IP4_CONFIG2 acquired the guest
station `10.0.2.15/24`. A numeric-IP GET to `10.0.2.100/fixture.txt` returned and saved
`FADAL_UEFI_HTTP_FIXTURE_OK`; this proves only the isolated local fixture path.
The 1280×800 System panel capture is
`kernel/uefi/out/network-audit-system.ppm` and was visually inspected.

To make a separate hostname-based attempt against the same fixture after the
audit image has been built, run:

```sh
python3 scripts/test-uefi-network-audit.py \
  --image kernel/uefi/out/network-audit.img \
  --hostname-url http://10.0.2.100.nip.io/fixture.txt \
  --screenshot kernel/uefi/out/network-audit-dns-probe.ppm
```

In the recorded attempt, the download failed and the fixture saw no request.
That does not distinguish a DNS problem from a connection problem, so DNS and
hostname resolution remain unverified. The Fadal64 payload has no native DNS
client or fallback. Protocol presence, a DHCP address, and the local HTTP GET
do not prove general Internet access. HTTPS/TLS and certificate validation are
not implemented or tested. The test uses `e1000`; `virtio-net-pci` is not part
of this verified result. See [the P2.10 progress note](HORUMAR_P2_10.md).

## Termux

The supported Android workflow installs the verified BIOS artifact and a launcher:

```sh
pkg update
pkg install curl coreutils
curl -fsSL https://raw.githubusercontent.com/fadalstore/Fadal-watch/main/scripts/install-fadalwatch-termux.sh | bash
fadalwatch tools
fadalwatch build check
fadalwatch run
```

`fadalwatch build` operates on `$FADALWATCH_SOURCE` when set, or `$HOME/Fadal-watch` by default. The guest remains an x86 BIOS image and is emulated by QEMU on Android.

## Network and RTL8139 testing

`fadalwatch run` attaches the same virtual network used by the kernel smoke test:

```sh
-netdev user,id=fadalnet -device rtl8139,netdev=fadalnet
```

The QEMU user network performs NAT on behalf of the guest. It does not bridge
the Android Wi-Fi adapter into FadalOS. The kernel should still detect the
RTL8139 through PCI, initialize RX/TX DMA, and report the Ethernet-II, ARP, and
IPv4 foundation checks. The current guest does not yet provide a complete DHCP,
DNS, TLS, or Git smart-HTTP client, so this is a driver and protocol test rather
than a promise of general Internet access.

To disable the emulated NIC for a comparison boot:

```sh
FADALWATCH_NETWORK=0 fadalwatch run
```

For a source-tree smoke test, use the equivalent canonical command:

```sh
make -C kernel QEMU=qemu-system-i386 check
```

For only the network path, use the Termux launcher diagnostic:

```sh
fadalwatch netcheck
```

It boots the verified image with an RTL8139 device, records the serial output
for eight seconds, and checks these three milestones: PCI/DMA initialization,
the ARP parser/cache self-test, and IPv4 receive/next-hop routing. The command
does not prove that the guest can browse the Internet; it verifies the native
driver and protocol foundation currently implemented by FadalOS.

## Windows x64 launcher package

The Windows package builds a real Win32 launcher and bundles the verified BIOS
disk image without changing the freestanding guest runtime:

```sh
scripts/package-windows.sh
sha256sum -c FadalOS-Phase2.35-Windows-x64.zip.sha256
```

The launcher starts QEMU with the same RTL8139 and QEMU user-networking path as
the BIOS test. QEMU's Windows installer is intentionally not vendored into the
FadalOS ZIP; install the official Windows x64 QEMU package once, or place a
portable `qemu-system-i386.exe` next to `FadalWatch.exe`. See
`docs/WINDOWS_PACKAGE_README.md` for the exact runtime behavior and limits. If
QEMU is absent on Windows, the package's `FadalWatch-Install-QEMU.cmd` helper
downloads the official installer and verifies its SHA-512 before launching it.

## Artifacts

Build output belongs in `kernel/out` and `kernel/uefi/out`. Release-like copies belong in `artifacts`. Generated output should not be hand-edited or committed unless it is an explicitly versioned distribution artifact. Use the repository scripts to regenerate images.

## Failure diagnosis

If `make -C kernel check` fails, inspect `kernel/out/smoke.log` first. If the boot banner is absent, inspect the compiler, linker, boot sector size, and QEMU command. If only an individual trace is absent, locate the corresponding self-test in `kernel/kernel.c` and compare its ABI or initialization assumptions. For UEFI faults, first verify the payload header, loader allocation, GOP descriptor, and entry offset before changing renderer code.

## References

[1]: https://github.com/fadalstore/Fadal-watch "FadalWatch source repository"
[2]: https://www.qemu.org/docs/master/ "QEMU documentation"
