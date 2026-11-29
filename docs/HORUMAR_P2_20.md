# FadalOS Phase 2.20 progress

Phase 2.20 extends the native BIOS FNet firewall boundary with a bounded rule representation and packet-context matching while keeping the firewall in audit-only mode.

## Bounded rule representation

FNet now exposes a fixed-size rule inventory with a maximum of four rules. Each rule contains:

- ingress or egress direction, with a wildcard direction for the default rule;
- IPv4 protocol, with protocol `0` as wildcard;
- local and remote IPv4 address plus masks;
- local and remote port selectors, with port `0` as wildcard;
- an allow or deny action marker.

The default rule is one wildcard allow rule. The rule inventory is read-only through `fnet_firewall_get_rule()` in this phase; management/configuration APIs are intentionally not exposed yet.

## Audit matcher

IPv4 ingress, ARP egress, UDP egress, TCP egress, and DHCP egress now pass their direction, protocol, address, and port context through the bounded matcher. The native status snapshot reports both the rule count and matched-rule count in addition to audit and denied counters.

A deny action, if introduced by a later policy-management phase, is counted as a denied decision but is not enforced by Phase 2.20. The matcher always returns allow because `FNET_FIREWALL_AUDIT_ONLY` remains the active mode. No packet is dropped by this policy layer.

## Independence and boot paths

The BIOS path remains freestanding and uses the native RTL8139/FNet implementation. The UEFI path remains separate and unchanged: it uses firmware-backed SNP/HTTP/DNS4 discovery and does not link the BIOS driver or rule evaluator.

## Verification

The BIOS full check passed:

- freestanding independence guard;
- BIOS image-size ceiling;
- QEMU boot smoke test;
- maximum loader-window test;
- 16/32/64 MiB memory-window tests;
- supervisor/user write-protection tests.

The kernel image was accepted at `53049/61440` bytes after the rule matcher was added. UEFI regression checks remain required before the next release archive.

## Explicit limitation

This is a policy foundation, not a production firewall. It has no runtime rule management, persistent policy store, default-deny mode, loopback/management exceptions, or enforcement proof. Those must be implemented and tested separately before changing the active mode from audit-only.
