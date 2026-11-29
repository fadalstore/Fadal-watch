# FadalOS Phase 2.19 progress

Phase 2.19 starts the native BIOS network policy layer in audit-only mode. It does not enable packet blocking yet; instead, it places a policy decision boundary at the native FNet packet paths and records what would be evaluated.

## Policy boundary

The FNet path now defines ingress and egress directions and runs an audit evaluator for IPv4 ingress plus ARP, UDP, TCP, and DHCP egress packets. The evaluator currently allows every decision and increments an audit counter. The denied counter remains zero because native enforcement is not enabled.

The `fnet_network_status` snapshot now includes `firewall_audit_count` and `firewall_denied_count`, in addition to the existing readiness, DHCP, IPv4, route, DNS, and RX/drop fields. BIOS startup diagnostics report both counter pairs and explicitly print `firewall=audit-only`.

This boundary is intentionally conservative. It does not claim default-deny behavior, packet filtering, firewall rules, or security enforcement. Those require a policy representation, rule matching, management/loopback exceptions, safe failure behavior, and dedicated regression fixtures.

## Boot-path separation

The 32-bit BIOS path uses the native RTL8139/FNet policy boundary. The x86-64 UEFI path remains independent and continues to use its firmware-backed SNP/HTTP/DNS4 service contract and desktop diagnostics. No BIOS network driver is linked into the UEFI payload.

## Verification

The following checks passed after the P2.19 changes:

- `make -C kernel check`
- `make -C kernel/uefi check`
- `make -C kernel/uefi test-network-audit`
- `make -C kernel/uefi test-window-controls`
- `git diff --check`

The BIOS check passed the freestanding independence guard, image-size guard, QEMU boot smoke test, maximum loader-window test, 64 MiB memory-window tests, and supervisor/user protection checks. UEFI continued to report three SNP interfaces, DHCP station `10.0.2.15` with mask `255.255.255.0`, HTTP availability, DNS4 binding/protocol availability, and successful bounded numeric-IP HTTP fixture requests.

## Next step

The next native network milestone should add a bounded rule representation and an audit report that can classify protocol, direction, local/remote address, and port before any enforcement mode is considered. The default behavior must remain allow-and-audit until rule matching and fail-closed tests are complete.
