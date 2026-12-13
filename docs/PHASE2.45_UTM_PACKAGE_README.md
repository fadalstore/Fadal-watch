# Xirmada UTM ee FadalOS Phase 2.45

Tani waa xirmada nooc gaar ah leh ee **FadalOS-Phase2.45-UTM-iOS.zip**. Waxay leedahay laba profile oo UTM ah:

- `FadalWatch-UEFI.utm` — desktop-ka garaafka leh Terminal, Files, System, Browser, Modules iyo Settings.
- `FadalWatch-BIOS.utm` — kernel-ka BIOS ee 32-bit freestanding ah iyo shell-kiisa.

IPhone, iPad ama Mac Apple Silicon ah, profile-ka ku soo geli UTM oo dooro **Emulate**, hana dooran **Virtualize**. Raw image kasta ku xir profile-kiisa.

## CA trust store

UEFI ESP-ga waxaa lagu daray `EFI/FADAL/CACERT.PEM`, oo ah Mozilla public CA bundle-ka la soo geliyey repository-ga sida `certs/mozilla-cacert-2026-12-03.pem`. Bundle-ku wuxuu leeyahay 113 certificate blocks, SHA-256-giisuna waa:

```text
e356a5219f234da64b8589947e3a6f1ed9fc0906358c8d354d804bf3c0ff2f12
```

Tani waa trust-store artifact loogu talagalay native TLS milestone dambe. FadalOS weli ma hirgelin TLS handshake, certificate validation ama HTTPS; ku darista CA bundle-ku ma caddaynayso HTTPS ama Internet guud.

## Profile-ka garaafka ee UEFI

UEFI-gu wuxuu isticmaalaa Fadal64 x86-64 payload, GOP framebuffer, keyboard/mouse PS/2 iyo geedka `/home/root` ee persistent-ka ah oo ESP-ga ku kaydsan. `Ctrl+Space` wuxuu buuxiyaa amar built-in ah marka prefix-ku hal amar oo keliya la jaanqaado. `Tab` wuxuu kala beddelaa focus-ka desktop-ka iyo terminal-ka. Payload-ku wuxuu adeegsadaa FDL64 v3 iyo segment manifest-ka `FPM1`. UEFI-gu kuma xirmo RTL8139 driver-ka BIOS.

## Profile-ka BIOS

BIOS-ku waa runtime 32-bit freestanding ah oo gaar u ah. Wuxuu adeegsadaa boot sector, VFS, FSH shell iyo RTL8139/FNet network path u gaar ah. BIOS iyo UEFI waa laba profile oo kala duwan, mid walbana image-kiisa ku xiran.

## Xadka awoodaha network-ka

UEFI-ga wuxuu xaqiijiyey SNP interfaces, DHCP IPv4, DNS4 service binding iyo protocol instance. HTTP plaintext GET oo numeric IPv4 ah ayaa laba jeer si isdaba joog ah ugu gudbay local fixture waxaana marker-kii lagu akhriyey guest-ka. Hostname probe-ka `10.0.2.100.nip.io` wali local fixture-ka ma gaarin, sidaas darteed DNS guud iyo Internet guud lama xaqiijin. Browser-ku waa HTTP text viewer. HTTPS/TLS, certificate validation, JavaScript, CSS, sawirro, redirects iyo browsing aan xad lahayn lama sheeganayo.

BIOS networking-ku wuxuu adeegsadaa RTL8139 iyo FNet. TCP buffered stream, HTTP adapter, DHCP foundation, ARP/IPv4 iyo HTTP parser self-tests ayaa ku jira BIOS checks. Firewall-ka BIOS weli waa audit-only.

## Hubinta xirmada

`SHA256SUMS` wuxuu xambaarsan yahay hashes-ka labada raw disk image. Ka dib markaad soo saarto ZIP-ga, ku hubi:

```sh
sha256sum -c SHA256SUMS
```

Faylka dhinaca yaal ee `FadalOS-Phase2.45-UTM-iOS.zip.sha256` wuxuu hubiyaa ZIP-ga laftiisa. Packager-ku wuxuu hubiyaa ZIP integrity, gudaha checksums-ka iyo in images-ka la xirmay ay byte-byte ula mid yihiin kuwii la dhisay.

P2.40, P2.42, P2.43 iyo P2.44 archives waa releases gooni ah, mana beddelmaan marka P2.45 la sameeyo.
