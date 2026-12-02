# Horumar P2.25 — Canonical Manifest Verification Foundation

P2.25 wuxuu xoojiyey package manifest boundary-ga FadalOS iyadoo aan la jebin BIOS/UEFI separation-ka ama persistent database-ka P2.24.

## Canonical parser

`kernel/fadalpkg.c` hadda wuxuu leeyahay bounded canonical parser. Manifest-ku waa inuu ka koobnaadaa lines `key=value\n`, values aan madhnayn oo ASCII printable ah, kuna jira field order go'an:

```text
name=...
version=...
format=...
entry=...
requires=...
payload=...
policy=...
```

`entry`, `requires`, `payload` iyo `policy` waa optional extensions, laakiin haddii la isticmaalo waa inay raacaan order-kan. `name`, `version` iyo `format` waa required. Parser-ku wuxuu diidayaa unknown fields, duplicate fields, fields reordered ah, whitespace aan canonical ahayn, empty values, CRLF/control bytes iyo values ka dheer xadka bounded-ka.

## Verification behavior

`fadalpkg_verify_manifest` hadda wuxuu sameeyaa canonical syntax validation ka hor hash/tag comparison. Wuxuu sidoo kale sii wadaa pinned key-ID check (`fadal-root-1`) iyo trust-tag check. Boot self-test-ku wuxuu si deterministic ah u xaqiijiyaa:

- valid canonical manifest acceptance;
- unknown key rejection;
- tampered signature-tag rejection;
- unknown field rejection;
- duplicate field rejection;
- reordered field rejection;
- whitespace-containing value rejection.

## Security boundary

P2.25 weli ma sheeganayo Ed25519 ama RSA public-key cryptography. Hash-ku waa native FNV-1a integrity digest, signature tag-guna waa bootstrap trust-envelope mechanism oo kernel trust anchor ah. Sidaas darteed remote package signing production-grade ah weli wuxuu u baahan yahay native public-key verifier iyo key-rotation/revocation policy. Waxa P2.25 xaqiijiyey waa in malformed ama si fudud loo tampered-gareeyey manifest aan la gelin trust boundary-ga package manager-ka.

## Regression status

- BIOS freestanding independence guard: passed.
- BIOS kernel image: `53049/61440` bytes.
- BIOS QEMU smoke test iyo loader/memory/write-protection matrix: passed.
- UEFI build/check: waa in la gudbaa ka hor commit.
- P2.24 UTM release `v2.24.0` iyo archive-keeda lama beddelin.
