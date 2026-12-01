# Horumar P2.24 — Persistent Package Database iyo Manifest Trust Boundary

P2.24 wuxuu bilaabay package infrastructure-ka gudaha FadalOS BIOS path, isagoo aan adeegsan Linux, Ubuntu, libc ama host package tools.

## Waxa la hirgeliyey

- `kernel/fadalpkg.c` iyo `kernel/fadalpkg.h`:
  - `FADALPKG.DB` oo FAT12/VFS lagu kaydiyo.
  - Fixed-size header iyo siddeed package records.
  - Record-ku wuxuu hayaa magaca, version-ka, package kind, state, manifest hash iyo signature tag.
  - Magic, version, generation iyo FNV-1a checksum ayaa lagu hubiyaa load-ka.
  - Database khaldan ama cabbirkiisu qaldan yahay waa la diidaa, waxaana lagu bilaabaa empty database fail-closed ah.
  - Duplicate packages iyo capacity ka buuxda waa la diidayaa.
- FAT12 `write_file` hadda wuxuu overwrite-gareyn karaa file magaciisu hore u jiray, isagoo sii daynaya cluster chain-kii hore. Tani waxay u oggolaanaysaa DB updates in ay ku dhacaan isla file-ka, halkii root directory entries cusub la abuuri lahaa.
- `fadal install fnet-utils` wuxuu hadda maraa kernel package syscall, wuxuuna ku qoraa record persistent ah. Kernel-ku wuxuu flush-gareeyaa FAT12 volume-ka ATA kadib install.
- FSH marka uu bilaabmo wuxuu ka akhriyaa package state-ka persistent DB; sidaas darteed `fnet-utils status` ma luminayo install state reboot kadib.
- Boot log-ku wuxuu xaqiijiyaa `persistent database online; manifest trust envelope ready` marka DB la load/create-gareeyo.

## Manifest verifier-ka hadda jira

P2.24 wuxuu keenay **bounded manifest trust-envelope verifier**. Wuxuu hubiyaa:

1. Manifest-ku inuu leeyahay xad dherer ah oo go'an.
2. Key ID pinned ah (`fadal-root-1`).
3. Hash-ka manifest-ka iyo signature tag inuu is waafaqo trust anchor-ka kernel-ka.

Tani weli **ma aha public-key digital signature** sida Ed25519 ama RSA. Tag-gu waa bootstrap authenticated-integrity mechanism oo gudaha kernel-ka lagu xaqiijiyo; looma sheeganayo inuu yahay cryptographic package-signing system oo production-ready ah. Milestone-ka xiga waa canonical parser adag iyo public-key verifier native ah, ka hor inta aan remote repository packages loo aaminin sida signed releases.

## Hubin iyo invariants

- BIOS kernel-ku weli waa freestanding, no host headers, no unresolved runtime symbols.
- FSH fixed probe slot-ka waa la ilaaliyey; strings-ka ayaa compact laga dhigay.
- BIOS/UEFI package paths lama isku darin; P2.24 wuxuu kaliya ku daray BIOS persistent storage path.
- `make -C kernel check` wuxuu ku guulaystay build, independence guard, QEMU boot smoke, BIOS loader ceiling, memory-window tests iyo write-protection tests.
- UTM release cusub lama samayn, maadaama milestone-kan uu yahay implementation checkpoint oo user-ku uusan dalban release archive cusub.
