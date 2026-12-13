# Xirmada UTM ee FadalOS Phase 2.47

P2.47 wuxuu dhisaa lakabka bounded ASN.1 DER/X.509 ee FadalOS, isagoo ilaalinaya labada profile ee independent-ka ah: UEFI Fadal64 desktop iyo BIOS freestanding kernel. Linux/Ubuntu userspace guest lama isticmaalin.

## X.509/DER foundation

UEFI payload-ku hadda wuxuu leeyahay DER reader xaddidan oo diida indefinite lengths, non-minimal long lengths, high-tag forms, truncated values iyo out-of-bounds lengths. Waxaa kale oo jira Certificate outer-shape validator oo hubiya in certificate-ku yahay SEQUENCE leh TBS, signature algorithm iyo BIT STRING signature value. Valid minimal shape iyo malformed/truncated vectors way gudbeen.

Lakabkani weli ma sameeyo public-key signature verification, certificate-chain building, Basic Constraints, EKU/serverAuth, expiry, SAN/hostname validation ama revocation. HTTPS/TLS handshake wali lama hawlgelin. SHA-256/HMAC/HKDF foundation-ka P2.46 iyo Mozilla CA bundle-ka `EFI/FADAL/CACERT.PEM` way sii jiraan.

## Networking limits

UEFI network audit-ku wuxuu sii xaqiijinayaa DHCP IPv4, DNS4 service binding/protocol instance iyo laba sequential numeric-IP plaintext HTTP GET oo local fixture ah. DNS guud, Internet guud, HTTPS/TLS iyo certificate validation lama sheeganayo. Browser-ku waa bounded plaintext HTTP text viewer.

## Package verification

```sh
sha256sum -c SHA256SUMS
```

`FadalOS-Phase2.47-UTM-iOS.zip.sha256` wuxuu hubiyaa archive-ka oo dhan. P2.40, P2.42, P2.43, P2.44, P2.45 iyo P2.46 waa releases versioned oo gooni ah.
