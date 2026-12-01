# FadalOS Phase 2.23 — Universal package/runtime architecture

FadalOS will support a broad package ecosystem through a Fadal-native package protocol, not by blindly importing Ubuntu or Linux packages. “All Internet libraries” is treated as a compatibility goal with explicit runtime and hardware boundaries; it is not a claim that every package is immediately installable.

## Package classes

The package manager is designed around four package classes:

1. **Native** — freestanding FadalOS executables and extensions, such as `fnet-utils`. These use the Fadal syscall ABI and the guest filesystem contract.
2. **Source** — portable source packages that are compiled by a FadalOS toolchain. A source package must declare its compiler, target ABI, dependencies, and resource limits.
3. **Bytecode/runtime** — packages for a FadalOS-provided interpreter or VM. Python modules require a FadalOS Python runtime; Java libraries require a FadalOS JVM/class-library port; neither can use a host Ubuntu interpreter.
4. **Web** — HTML, CSS, JavaScript and web libraries used by the native Fadal64 browser. Browser APIs and network capabilities remain bounded by the native browser/runtime contract.

Every package must have a signed `fadal-native-v1` manifest, content hashes, dependency declarations, target/runtime constraints, license metadata, bounded unpack rules, and an install/rollback record. Untrusted install scripts are not part of the package format.

## Runtime tracks

- **Native Fadal ABI:** available foundation; `fnet-utils` is the first package.
- **HTML/CSS text browser:** available in bounded form; full DOM, JavaScript and modern web compatibility are not yet claimed.
- **Python:** requires a freestanding Python interpreter port, standard-library subset, allocator/resource limits, filesystem policy, and native extension policy before Python packages can run.
- **Java:** requires a FadalOS JVM or compatible bytecode VM, class-library port, JAR verifier, memory/thread limits, and a defined JNI/native-bridge boundary.
- **C/C++/Rust and other source ecosystems:** require FadalOS-targeting compilers/linkers and reproducible build profiles; host-produced ELF binaries are not accepted.

## Security boundary

Downloads will use the native FNet/HTTP/Git boundary. The package manager must verify repository trust, manifest signatures, package hashes, dependency graph limits, archive path traversal, executable type, disk quotas, and rollback state before activating a package. A package cannot obtain host shell access, Linux syscalls, or arbitrary network privileges merely because it was downloaded.

## User-facing direction

The intended interface is:

```text
fadal repo
fadal search <name>
fadal install <name>
fadal remove <name>
fadal list
fadal runtime list
```

The current implementation only activates the built-in native `fnet-utils` extension for the current shell session. Python, Java and general HTML/JavaScript library installation are not yet claimed until their guest runtimes and package verification paths exist.

## Delivery order

The next implementation stages are: persistent package database and signed manifest verifier; native repository download and bounded extraction; package removal/rollback; a minimal FadalOS scripting runtime; then Python and Java runtime ports. Web package support will expand separately with a native DOM/JavaScript boundary. Each stage must preserve BIOS/UEFI separation and pass freestanding, filesystem, memory, security, and UTM regression checks.
