# FadalOS Phase 2.21 progress

Phase 2.21 adds the first user-facing package-manager command foundation to the freestanding BIOS shell.

## Command interface

The shell now exposes a FadalOS-specific command namespace:

```text
fadal help
fadal repo
fadal list
fadal search nmap
fadal install nmap
```

The command is deliberately not named `apt`. FadalOS packages must be native package manifests and native executables; Linux `.deb` packages, host shell commands, and Linux ELF binaries are not accepted by the runtime contract.

## Current behavior

`fadal repo` reports the Fadal-watch repository and the native FNet HTTP/Git transport boundary. `fadal list` reports the built-in core, FSH, and FNet diagnostics capabilities. `fadal search` provides the catalog query response boundary. `fadal install` validates that a package name is present and reports a signed native-catalog requirement.

`fadal install nmap` is intentionally explicit: a native FadalOS port of nmap has not been delivered yet, so the command refuses Linux nmap binaries and deb packages instead of pretending that an Ubuntu package was installed. A future package release must provide a FadalOS-native manifest, verified payload, dependency metadata, and an install target in the guest filesystem.

## Safety and architecture

The new command is a shell/UI foundation only. It does not execute host tools, invoke Linux/Ubuntu APIs, or download arbitrary files. Package installation remains disabled until native manifest verification, checksum/signature validation, bounded extraction, dependency handling, rollback, and persistent filesystem tests are implemented.

The BIOS and UEFI boot paths remain independent. This milestone changes only the BIOS FSH command surface and its compiled shell image.

## Verification

The existing BIOS check remains the required gate. It must continue to pass freestanding compilation, the independence guard, boot smoke tests, loader/image-size limits, memory-window tests, and write-protection tests. The boot log command-list assertion now includes `fadal`.
