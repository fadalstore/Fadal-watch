# FadalOS Phase 2.32 UTM package

This is the separately versioned **FadalOS-Phase2.32-UTM-iOS.zip** package. It does not replace or overwrite earlier archives, including P2.24 and P2.30.

The archive contains two independent UTM profiles:

- `FadalWatch-BIOS.utm` boots the freestanding 32-bit BIOS kernel. The BIOS path remains independent of Linux and Ubuntu at guest runtime.
- `FadalWatch-UEFI.utm` boots the separately built x86-64 UEFI graphical environment. The UEFI path remains separate from the BIOS implementation.

On iOS or Apple Silicon, choose **Emulate**, not **Virtualize**, when importing the profiles into UTM. Keep the BIOS and UEFI raw disk images attached to their matching profiles; do not interchange or overwrite them.

## P2.31/P2.32 verified progress

The BIOS shell now has line-aware TTY reads, so commands injected through QEMU monitor input are collected until Enter instead of being executed one character at a time. This preserves the nonblocking syscall contract while making the interactive shell usable in automated QEMU tests.

The native FNet path reports bounded ARP status honestly:

```text
fadal install fnet-utils
fadal install fnet-scan
fnet-scan arp 10.0.2.2
```

In the verified QEMU user-networking test, FadalOS detected the RTL8139, acquired DHCP, transmitted the ARP request, received a valid ARP reply from the QEMU gateway, and printed `fnet-scan: ARP reply received`. The packet capture contained Ethernet ARP frames. QEMU user networking is NAT packet transport, not host L2 bridging; this result does not claim general DNS, HTTPS/TLS, or browser Internet support.

The Windows x64 launcher is distributed separately as `FadalOS-Phase2.32-Windows-x64.zip`. It starts the same verified BIOS image through QEMU on a Windows laptop. The UTM package remains the native import path for UTM on iOS/macOS.

`SHA256SUMS` contains checksums for both raw disk images inside the profiles. After extraction, verify them with:

```sh
sha256sum -c SHA256SUMS
```

The adjacent `FadalOS-Phase2.32-UTM-iOS.zip.sha256` file verifies the archive itself. Both images were built from the current source and passed their applicable build checks before packaging.
