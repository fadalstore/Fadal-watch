# Horumar P2.38 — Capability Registry iyo UTM release

P2.38 wuxuu ku daray Capability Registry Foundation ee BIOS path-ka FadalOS. Registry-gu waa bounded oo freestanding ah; Linux, Ubuntu iyo Debian guest runtime ahaan kuma tiirsana.

## Capability-yada la diiwaangeliyey

Registry-ga hadda wuxuu aqoonsadaa oo keliya hardware probes dhab ah:

- CPU/SMP
- Memory/RAM
- ATA storage
- RTL8139 network
- VGA display
- PS/2 input

Descriptor kasta wuxuu leeyahay class, bus, permissions, evidence ID iyo state. State transitions khaldan waa la diidayaa, self-test-kuna wuxuu hubiyaa capacity-ga fixed-ka ah iyo invalid-transition rejection. Radio, telephone, tower, satellite modem ama hardware kale looma sheeganayo inuu shaqaynayo ilaa driver, protocol, permissions iyo hardware evidence la helo.

## Verification

Tijaabooyinka la gudbiyey:

- `make -C kernel check`
- `scripts/validate-repo.sh --uefi`
- BIOS freestanding independence guard
- 120-sector loader ceiling iyo rejection test
- QEMU BIOS boot smoke
- 16/32/64 MiB memory-window matrix
- supervisor/user write-protection tests
- UEFI PE32+ loader, FDL64 v3 payload iyo page-protection EFI build
- UTM archive extraction, internal `SHA256SUMS`, iyo packaged BIOS boot marker
- `git diff --check`

BIOS image-ku wuxuu noqday `58,315 / 61,440` bytes, wuxuuna adeegsadaa 114 sectors; 120-sector ceiling-ku wuu ilaalan yahay.

## Artifact

Archive-ka cusub waa:

`FadalOS-Phase2.38-UTM-iOS.zip`

SHA-256:

`1f7db8d603f692f2a648d948cd3466a07baa94e6061260dfe077eb495ece4ac0`

ZIP-ku wuxuu wataa labada profile ee kala madax-bannaan:

- `FadalWatch-BIOS.utm`
- `FadalWatch-UEFI.utm`

Archive-yadii hore lama beddelin ama lama overwrite-gareyn.
