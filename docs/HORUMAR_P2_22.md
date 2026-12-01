# FadalOS Phase 2.22 progress

Phase 2.22 delivers the first FadalOS-native package: `fnet-utils`.

## Native package

`packages/fnet-utils/manifest.fadal` defines the `fadal-native-v1` package manifest, version `0.1.0`, the `fnet-utils status` entry point, the kernel network-status requirement, and a native-only built-in FSH extension payload.

The package is implemented as native freestanding FSH code, not as a Linux ELF or Debian package. Its status command calls the new syscall 35, which validates a user writable buffer and copies the native `fnet_network_status` snapshot from the BIOS kernel. The output reports readiness, DHCP state, IPv4 RX/drop counters, firewall audit/denied counters, rule/match counts, and firewall mode.

## Commands

```text
fadal list
fadal install fnet-utils
fnet-utils status
```

Before installation, `fnet-utils status` reports that the package is not installed. `fadal install fnet-utils` activates the native FSH extension for the current shell session and reports the installed native entry point. This first package is a built-in native payload, so the install state is currently volatile for the boot session; persistent package records, signed remote manifests, extraction, dependencies, and rollback remain future package-manager work.

`fadal install nmap` remains rejected because no FadalOS-native nmap port exists and Linux binaries are not accepted.

## ABI and separation

Syscall 35 is appended after the existing syscall 1–34 ABI and does not renumber older calls. The BIOS package uses the BIOS RTL8139/FNet status API. The UEFI path remains independent and is not linked to the BIOS package extension.

## Verification

The BIOS full check must continue to pass freestanding compilation, the independence guard, QEMU boot smoke tests, loader/image-size limits, memory-window tests, and write-protection checks. The package manifest is source metadata only; runtime package installation does not invoke host tools or Linux APIs.
