# Xirmada UTM ee FadalOS Phase 2.50

P2.50 waa UTM update buuxa oo ka yimid build-ka ugu dambeeya ee FadalOS/Fadal-watch. Waxay ilaalinaysaa nidaamka madax-bannaan ee freestanding x86: ma aha Linux kernel, ma aha Ubuntu/Debian guest, mana siddo Linux userspace/root filesystem.

## Profiles

- `FadalWatch-UEFI.utm` — Fadal64 x86_64 UEFI desktop, Terminal, Files/File Manager, System, Browser, persistent home iyo UEFI network path.
- `FadalWatch-BIOS.utm` — freestanding 32-bit BIOS kernel, filesystem, scheduler, shell iyo native network foundations.

Labada image waxaa si toos ah looga soo saaray `kernel/out/` build outputs-ka waxaana byte-for-byte lagu xaqiijiyey ka hor packaging. UTM/UTM SE iOS wuxuu u baahan yahay **Emulate**, ma aha Virtualize.

## Project layout update

Source tree-ga Linux-style navigation-ka wuxuu ku jiraa `fadal-watch/` gudaha repository-ga. Magacyada `arch`, `block`, `certs`, `crypto`, `drivers`, `fs`, `include`, `init`, `ipc`, `mm`, `net`, `security`, `scripts`, `docs` iyo `utm` waa navigation/subsystem map; implementation-ku wuxuu weli yahay FadalOS freestanding code-ka repository-ga.

```sh
cd fadal-watch
make test
make bios
make uefi
```

## Xaqiijinta

```sh
sha256sum -c SHA256SUMS
```

P2.50 waxaa lagu xaqiijiyey x86_64 UEFI build, BIOS build, crypto regression tests iyo QEMU/OVMF network audit. Audit-ku wuxuu xaqiijiyey DHCP IPv4 iyo laba numeric-IP plaintext HTTP GET oo local fixture ah. DNS hostname, Internet guud iyo HTTPS/TLS handshake buuxa wali lama sheeganayo.

Releases-kii hore, oo ay ku jiraan P2.47 iyo P2.49, lama overwrite-gareyn. Archive-kan wuxuu leeyahay checksum u gaar ah: `FadalOS-Phase2.50-UTM-iOS.zip.sha256`.
