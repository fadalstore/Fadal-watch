# Xirmada UTM ee FadalOS Phase 2.46

P2.46 waa release-ka TLS foundation-ka FadalOS. Waxay leedahay labada profile ee hore: `FadalWatch-UEFI.utm` oo leh Fadal64 desktop, iyo `FadalWatch-BIOS.utm` oo leh BIOS freestanding kernel. Labada profile weli waa independent oo kuma tiirsana Linux/Ubuntu guest runtime.

## TLS foundation

UEFI Fadal64 payload-ka hadda wuxuu wataa freestanding SHA-256, HMAC-SHA256 iyo HKDF-SHA256 module, waxaana lagu tijaabiyey SHA-256 `abc` iyo RFC 5869 HKDF-SHA256 vector. Module-ku waa aasaaska mustaqbalka TLS 1.3 key schedule; weli ma sameeyo TLS handshake, socket encryption ama HTTPS request.

CA trust store-ka Mozilla wuxuu ku jiraa ESP-ga sida `EFI/FADAL/CACERT.PEM`. SHA-256-ga source bundle-ka waa:

```text
e356a5219f234da64b8589947e3a6f1ed9fc0906358c8d354d804bf3c0ff2f12
```

P2.46 si cad uma sheeganayo HTTPS, certificate-chain validation, hostname/SAN validation, JavaScript, CSS, sawirro ama Internet guud. Browser-ku weli waa bounded plaintext HTTP text viewer. TLS waxaa la hawlgelin doonaa oo keliya marka entropy ammaan ah, X.509 parser/validator, TLS state machine iyo positive/negative QEMU fixtures ay gudbaan.

## Networking iyo profiles

UEFI network audit-ku wuxuu xaqiijiyey SNP interfaces, DHCP IPv4, DNS4 service binding/protocol instance iyo laba sequential numeric-IP plaintext HTTP GET oo local fixture ah. Hostname/DNS guud, Internet guud iyo HTTPS/TLS lama xaqiijin. BIOS-ku wuxuu sii hayaa RTL8139/FNet path-kiisa, TCP buffered stream, DHCP foundation, ARP/IPv4 iyo bounded HTTP parser.

## Hubinta xirmada

Ka dib marka ZIP-ga la soo saaro, gudaha ku orod:

```sh
sha256sum -c SHA256SUMS
```

Faylka `FadalOS-Phase2.46-UTM-iOS.zip.sha256` wuxuu hubiyaa archive-ka oo dhan. P2.40, P2.42, P2.43, P2.44 iyo P2.45 waa archives versioned ah oo gooni ah, mana beddelmaan.
