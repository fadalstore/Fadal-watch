# FadalOS Phase 2.40 UTM package

This is the separately versioned **FadalOS-Phase2.40-UTM-iOS.zip** package. It does not replace or overwrite earlier UTM archives.

The archive contains two independent UTM profiles:

- `FadalWatch-UEFI.utm` — the graphical FadalOS desktop with Dragon splash, top bar, taskbar, shortcut-style Terminal, Files, System and Browser launchers, plus floating application windows.
- `FadalWatch-BIOS.utm` — the independent 32-bit freestanding BIOS kernel and native shell.

On iPhone, iPad or Apple Silicon Mac, import the profile into UTM and choose **Emulate**, not **Virtualize**. Keep each raw image attached to its matching profile. Do not attach the BIOS image as the UEFI ESP or interchange the two images.

## UEFI graphical profile

The UEFI profile uses the x86-64 Fadal64 payload, GOP framebuffer, PS/2 keyboard/mouse input and the persistent ESP-backed `/home/root` tree. The desktop launcher tiles use FadalOS-native app labels, accent colors and active states. The payload is FDL64 v3 with an `FPM1` segment manifest and enforced `RX`, `R/NX` and `RW/NX` page permissions. The UEFI path uses firmware-backed services and does not link the BIOS RTL8139 driver.

## BIOS profile

The BIOS profile remains a separate 32-bit freestanding runtime. Its bounded capability registry reports only hardware probes with evidence: CPU/SMP, memory, ATA, RTL8139, VGA and PS/2. The BIOS kernel remains independent from Linux, Ubuntu and Debian at guest runtime and continues to use its own boot sector, VFS, FSH shell and native network path.

## Network and capability limits

The UEFI profile reports firmware capabilities such as GOP, SNP and HTTP when the UTM/QEMU firmware exposes them. The BIOS profile uses the native RTL8139 path and QEMU user networking for bounded tests. These profiles do not claim general radio, telephone, tower or satellite support without real drivers, protocols, permissions and hardware evidence. HTTPS/TLS and unrestricted Internet browsing are not implied by a firmware HTTP capability.

## Verification

The package includes `SHA256SUMS` for both raw disk images. After extraction, verify them with:

```sh
sha256sum -c SHA256SUMS
```

The adjacent `FadalOS-Phase2.40-UTM-iOS.zip.sha256` file verifies the archive itself. Before packaging, the BIOS image passed its build and QEMU checks, the UEFI loader and FDL64 v3 payload passed their build checks, the launcher-card and window-control tests passed, and the staged ZIP was extraction- and checksum-verified.
