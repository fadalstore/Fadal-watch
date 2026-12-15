# fadal-watch source tree

This is the Linux-style navigation tree for FadalOS/Fadal-watch. It is a
freestanding x86 operating system project; it is not a Linux userspace guest.

The folders give each subsystem a stable place to discover the code:

- `arch/x86_64/uefi` — Fadal64 UEFI desktop, Files, Terminal and network path.
- `arch/i386/bios` — BIOS freestanding kernel and legacy hardware path.
- `block`, `fs`, `drivers`, `mm`, `ipc`, `init` — kernel subsystem entry points.
- `crypto` — SHA-256/HMAC/HKDF, TLS 1.2 PRF, RSA and bounded X.509 code.
- `certs` — CA bundle and certificate artifacts.
- `net` — UEFI and native networking entry points.
- `scripts`, `documentation`, `utm` — build, tests, docs and UTM profiles.

The implementation stays in the existing repository paths and this tree uses
relative links, so current Makefiles and release tooling remain compatible.
Run `make -C ..` from this folder, or use the root build instructions.
