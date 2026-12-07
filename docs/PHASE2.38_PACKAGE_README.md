# FadalOS Phase 2.38 UTM package

This is the separately versioned **FadalOS-Phase2.38-UTM-iOS.zip** package. It does not replace or overwrite any earlier FadalOS UTM archive.

The archive contains two independent UTM profiles:

- `FadalWatch-BIOS.utm` boots the freestanding 32-bit BIOS kernel. The BIOS path remains independent of Linux, Ubuntu and Debian at guest runtime.
- `FadalWatch-UEFI.utm` boots the separately built x86-64 UEFI graphical environment. The UEFI path remains separate from the BIOS implementation.

On iOS or Apple Silicon, choose **Emulate**, not **Virtualize**, when importing the profiles into UTM. Keep each raw disk image attached to its matching profile; do not interchange or overwrite the BIOS and UEFI images.

## P2.38 capability registry foundation

The BIOS kernel now contains a bounded, freestanding capability registry. It records only capabilities backed by the current hardware probes: CPU/SMP, memory, ATA, RTL8139, VGA and PS/2. Each descriptor has a class, bus, permissions, evidence identifier and an explicit state (`detected`, `initialized`, `ready` or `degraded`). Invalid state jumps are rejected by the registry self-test.

The registry does not claim support for radios, telephones, towers, satellite modems or other future hardware without a real driver, protocol implementation, permission boundary and hardware evidence. BIOS and UEFI capabilities remain separate until an explicit architecture decision unifies them.

The BIOS boot trace includes:

```text
capabilities: bounded registry self-test passed
```

## Network status

The existing native FNet and RTL8139 path remains available when UTM/QEMU exposes the virtual NIC. Its verified ARP test is:

```text
fadal install fnet-utils
fadal install fnet-scan
fnet-scan arp 10.0.2.2
```

QEMU user networking is NAT packet transport, not host L2 bridging. A successful ARP result does not claim general DNS, HTTPS/TLS, radio or satellite access.

## Verification

`SHA256SUMS` contains checksums for both raw disk images inside the profiles. After extraction, verify them with:

```sh
sha256sum -c SHA256SUMS
```

The adjacent `FadalOS-Phase2.38-UTM-iOS.zip.sha256` file verifies the archive itself. The BIOS image passed the freestanding build, independence guard, BIOS boot smoke, loader-window, memory-window and write-protection checks. The UEFI loader and FDL64 payload were built and checked independently before packaging.
