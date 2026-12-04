# FadalOS Phase 2.30 UTM package

This is the separately versioned **FadalOS-Phase2.30-UTM-iOS.zip** package. It does not replace or overwrite earlier archives, including `FadalOS-Phase2.29-UTM-iOS.zip`.

The archive contains two independent UTM profiles:

- `FadalWatch-BIOS.utm` boots the freestanding 32-bit BIOS kernel. The BIOS path remains independent of Linux and Ubuntu at guest runtime.
- `FadalWatch-UEFI.utm` boots the separately built x86-64 UEFI graphical environment. The UEFI path remains separate from the BIOS implementation.

On iOS or Apple Silicon, choose **Emulate**, not **Virtualize**, when importing the profiles into UTM. Keep the BIOS and UEFI raw disk images attached to their matching profiles; do not interchange or overwrite them.

## P2.30 native networking milestone

The BIOS FSH shell now exposes the first native network-tool command extension:

```text
fadal install fnet-scan
fnet-scan arp A.B.C.D
```

`fnet-scan` is a FadalOS-native package backed by the persistent native package database. The command validates the IPv4 address and reaches the native syscall boundary for an Ethernet ARP request through the RTL8139 path. It does not invoke Linux, Ubuntu, `nmap`, or a host process. The shell reports transmission or native-network-unavailable status honestly; an ARP reply is not claimed without hardware/network evidence.

The fixed FSH ring-3 write-protection probe remains at physical virtual address `0x00200f00`. The new bounded extension is loaded from the second read-only user-code page beginning at `0x00201000`; the probe slot was not moved or relaxed.

`SHA256SUMS` contains checksums for both raw disk images inside the profiles. After extraction, verify them with:

```sh
sha256sum -c SHA256SUMS
```

The adjacent `FadalOS-Phase2.30-UTM-iOS.zip.sha256` file verifies the archive itself. The BIOS image passed the repository's freestanding build, QEMU smoke, loader-window, memory-window, and write-protection checks. The UEFI loader and image were built and checked independently.
