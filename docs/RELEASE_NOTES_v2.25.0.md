# FadalOS Phase 2.25

## Canonical Package Manifest Verification Foundation

FadalOS Phase 2.25 wuxuu xoojinayaa trust boundary-ga package manager-ka native ah. Manifest-yada package-ka hadda waxaa lagu hubiyaa syntax canonical ah oo bounded ah ka hor inta aan hash iyo trust tag la xaqiijin. Isbeddelladani waxay ku dhex jiraan FadalOS kernel/runtime-ka freestanding ah, mana isticmaalaan Linux, Ubuntu, `apt`, libc ama host package tools.

## Waxyaabaha cusub

- Waxaa lagu daray canonical manifest parser gudaha `kernel/fadalpkg.c`.
- Manifest fields-ka waxaa loo dejiyey order go'an:

  ```text
  name
  version
  format
  entry
  requires
  payload
  policy
  ```

- `name`, `version` iyo `format` waa fields khasab ah.
- `entry`, `requires`, `payload` iyo `policy` waa optional, laakiin haddii la isticmaalo waa inay raacaan order-ka canonical-ka.
- Manifest lines-ku waa inay noqdaan qaabka `key=value\n`.
- Parser-ku wuxuu diidayaa:
  - unknown fields;
  - duplicate fields;
  - fields order-koodu khaldan yahay;
  - empty values;
  - whitespace aan canonical ahayn;
  - CRLF iyo control bytes;
  - values ka baxsan bounded length-ka.
- Waxaa lagu daray deterministic boot self-test oo tijaabiya valid manifest, unknown key, tampered tag, unknown field, duplicate field, reordered field iyo whitespace-bearing field.
- Package verifier-ku wuxuu sii wadaa pinned key-ID check-ka `fadal-root-1` iyo native manifest hash/trust-tag validation.
- BIOS iyo UEFI architecture separation-kii hore waa la ilaaliyey.

## Package command compatibility

P2.25 wuxuu sii wadaa package APIs iyo commands-kii P2.24:

```text
fadal install fnet-utils
fadal list
fnet-utils status
```

Persistent package database-ka `FADALPKG.DB` iyo reboot-persistent installation records lama beddelin.

## Verification

P2.25 waxaa lagu hubiyey:

- `make -C kernel check`;
- freestanding independence guard;
- unresolved host/runtime symbol check;
- BIOS QEMU boot smoke test;
- BIOS 120-sector loader ceiling tests;
- 16 MiB, 32 MiB iyo 64 MiB memory-window tests;
- supervisor/user write-protection tests;
- canonical manifest boot self-test;
- `make -C kernel/uefi check`;
- `git diff --check`.

BIOS kernel image-ku wuxuu ku dhammaaday `53049/61440` bytes, sidaas darteed kernel size ceiling-ka lama jabin.

## Security scope iyo limitation

P2.25 wuxuu xaqiijiyaa canonical syntax iyo authenticated-integrity boundary, laakiin verifier-ku weli ma aha Ed25519 ama RSA public-key digital signature implementation buuxa. Hash-ku waa native FNV-1a digest, halka signature tag-gu yahay bootstrap trust-envelope mechanism oo kernel trust anchor ah.

Sidaa darteed P2.25 looma sheeganayo inuu yahay production-grade remote package signing system. Native public-key verifier, key rotation, key revocation iyo remote repository trust policy waxay u baahan yihiin milestone gaar ah ka hor inta aan packages fog lagu aaminin signed production releases.

## Release information

- Suggested tag: `v2.25.0`
- Implementation commit: `21a72b2`
- Previous stable UTM release: `v2.24.0`
- P2.24 UTM archive lama beddelin.

## Files

- `kernel/fadalpkg.c`
- `kernel/fadalpkg.h`
- `kernel/kernel.c`
- `kernel/Makefile`
- `docs/HORUMAR_P2_25.md`
