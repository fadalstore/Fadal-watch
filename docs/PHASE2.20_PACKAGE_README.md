# FadalOS Phase 2.20 UTM package

This is a separately versioned P2.20 emulator package. It carries the independent BIOS and UEFI FadalOS boot paths and adds the bounded native firewall-policy foundation to the BIOS RTL8139/FNet path.

The archive contains two independent UTM/QEMU profiles:

- `FadalWatch-BIOS.utm` boots the freestanding 32-bit BIOS kernel with the native RTL8139/FNet stack, Ethernet/ARP/IPv4/UDP/TCP foundations, DHCP path, native status snapshot, and bounded audit-only firewall rule matcher.
- `FadalWatch-UEFI.utm` boots the independent x86-64 Fadal64 graphical environment with GOP, FDL64 v3 W^X permissions, persistent home, dragon startup splash, floating Files/System/Browser/Terminal windows, network dashboard, and `net`/`net summary` diagnostics.

## BIOS policy foundation

The BIOS FNet layer carries a fixed-size rule inventory with a maximum of four rules. Rules describe direction, IPv4 protocol, local/remote IPv4 address masks, local/remote ports, and an allow/deny action marker. The default rule is a wildcard allow rule. IPv4 ingress plus ARP, UDP, TCP, and DHCP egress pass packet context through the matcher.

Phase 2.20 remains explicitly `FNET_FIREWALL_AUDIT_ONLY`. Packets are not blocked. The BIOS status snapshot reports firewall audit count, denied-decision count, rule count, and matched-rule count. Runtime rule management, persistent policy storage, default-deny behavior, loopback/management exceptions, and enforcement are not claimed in this release.

## UEFI path and capabilities

The UEFI path remains separate from the BIOS driver and rule evaluator. It uses firmware-backed SNP, HTTP, DNS4, and IPv4 services. The dashboard reports SNP interface count, DHCP address and subnet mask, route count, HTTP request/success counters, and firmware capability flags. UEFI HTTP remains bounded plaintext transport in this release; hostname DNS, general Internet access, and HTTPS/TLS are not claimed.

## Importing in UTM

On iOS or Apple Silicon, choose **Emulate**, not **Virtualize**. Import the desired `.utm` profile in UTM. The BIOS and UEFI profiles use separate raw disk images; do not attach the BIOS image as the UEFI ESP or overwrite one image with the other.

`SHA256SUMS` contains checksums of the two raw disk images inside the profiles. From the extracted directory, verify them with `sha256sum -c SHA256SUMS`. The adjacent `FadalOS-Phase2.20-UTM-iOS.zip.sha256` file verifies the archive itself.

The guest runtime remains freestanding and does not depend on Linux or Ubuntu APIs, libc, host shell behavior, or host networking at runtime. Host tools are used only to build, package and test the emulator images.
