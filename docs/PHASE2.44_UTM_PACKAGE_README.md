# Xirmada UTM ee FadalOS Phase 2.44

Tani waa xirmada nooc gaar ah leh ee **FadalOS-Phase2.44-UTM-iOS.zip**. Waxay leedahay laba profile oo UTM ah:

- `FadalWatch-UEFI.utm` — desktop-ka garaafka leh Terminal, Files, System, Browser, Modules iyo Settings.
- `FadalWatch-BIOS.utm` — kernel-ka BIOS ee 32-bit freestanding ah iyo shell-kiisa.

IPhone, iPad ama Mac Apple Silicon ah, profile-ka ku soo geli UTM oo dooro **Emulate**, hana dooran **Virtualize**. Raw image kasta ku xir profile-kiisa. Ha isku beddelin BIOS iyo UEFI image-yada.

## Profile-ka garaafka ee UEFI

UEFI-gu wuxuu isticmaalaa Fadal64 x86-64 payload, GOP framebuffer, keyboard/mouse PS/2 iyo geedka `/home/root` ee persistent-ka ah oo ESP-ga ku kaydsan. `Ctrl+Space` wuxuu buuxiyaa amar built-in ah marka prefix-ku hal amar oo keliya la jaanqaado. `Tab` wuxuu kala beddelaa focus-ka desktop-ka iyo terminal-ka. Payload-ku wuxuu adeegsadaa FDL64 v3 iyo segment manifest-ka `FPM1`. UEFI-gu kuma xirmo RTL8139 driver-ka BIOS.

## Profile-ka BIOS

BIOS-ku waa runtime 32-bit freestanding ah oo gaar u ah. Wuxuu adeegsadaa boot sector, VFS, FSH shell iyo RTL8139/FNet network path u gaar ah. BIOS iyo UEFI waa laba profile oo kala duwan, mid walbana image-kiisa ku xiran.

## Xadka awoodaha network-ka

UEFI-ga wuxuu xaqiijiyey SNP interfaces, DHCP IPv4, DNS4 service binding iyo protocol instance. HTTP plaintext GET oo numeric IPv4 ah ayaa laba jeer si isdaba joog ah ugu gudbay local fixture waxaana marker-kii lagu akhriyey guest-ka. UEFI-ga waxaa lagu daray bounded DNS4 `HostNameToIp` resolver oo timeout leh, kaas oo hostname URL u roga IPv4 ka hor HTTP request-ka.

Hostname probe-ka `10.0.2.100.nip.io` wali local fixture-ka ma gaarin, sidaas darteed DNS guud iyo Internet guud lama xaqiijin. `--allow-internet` waa diagnostic option oo ku jira QEMU audit script-ka; default-ka tijaabada package-ku waa network xaddidan. Browser-ku waa HTTP text viewer. HTTPS/TLS, certificate validation, JavaScript, CSS, sawirro, redirects iyo browsing aan xad lahayn lama sheeganayo.

BIOS networking-ku wuxuu adeegsadaa RTL8139 iyo FNet. TCP buffered stream, HTTP adapter, DHCP foundation, ARP/IPv4 iyo HTTP parser self-tests ayaa ku jira BIOS checks. Firewall-ka BIOS weli waa audit-only.

## Hubinta xirmada

`SHA256SUMS` wuxuu xambaarsan yahay hashes-ka labada raw disk image. Ka dib markaad soo saarto ZIP-ga, ku hubi:

```sh
sha256sum -c SHA256SUMS
```

Faylka dhinaca yaal ee `FadalOS-Phase2.44-UTM-iOS.zip.sha256` wuxuu hubiyaa ZIP-ga laftiisa. Packager-ku wuxuu hubiyaa ZIP integrity, gudaha checksums-ka iyo in images-ka la xirmay ay byte-byte ula mid yihiin kuwii la dhisay.

P2.40, P2.42 iyo P2.43 archives waa releases gooni ah, mana beddelmaan marka P2.44 la sameeyo.
