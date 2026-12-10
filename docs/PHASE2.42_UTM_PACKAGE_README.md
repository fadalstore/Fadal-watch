# Xirmada UTM ee FadalOS Phase 2.42

Tani waa xirmada nooc gaar ah leh ee **FadalOS-Phase2.42-UTM-iOS.zip**. Waxay leedahay laba profile oo UTM ah:

- `FadalWatch-UEFI.utm` — desktop-ka garaafka leh Terminal, Files, System, Browser, Modules iyo Settings.
- `FadalWatch-BIOS.utm` — kernel-ka BIOS ee 32-bit freestanding ah iyo shell-kiisa.

IPhone, iPad ama Mac Apple Silicon ah, profile-ka ku soo geli UTM oo dooro **Emulate**, hana dooran **Virtualize**. Raw image kasta ku xir profile-kiisa. Ha isku beddelin BIOS iyo UEFI image-yada.

## Profile-ka garaafka ee UEFI

UEFI-gu wuxuu isticmaalaa Fadal64 x86-64 payload, GOP framebuffer, gelinta keyboard/mouse PS/2 iyo geedka `/home/root` ee persistent-ka ah oo ESP-ga ku kaydsan. `Ctrl+Space` wuxuu buuxiyaa amar built-in ah marka prefix-ku hal amar oo keliya la jaanqaado, cursor-kuna joogo dhammaadka magaca amarka. `Tab` weli wuxuu kala beddelaa focus-ka desktop-ka iyo terminal-ka. Payload-ku wuxuu adeegsadaa FDL64 v3 iyo segment manifest-ka `FPM1`. UEFI-gu kuma xirmo RTL8139 driver-ka BIOS.

## Profile-ka BIOS

BIOS-ku waa runtime 32-bit freestanding ah oo gaar u ah. Wuxuu adeegsadaa boot sector, VFS, FSH shell iyo network path u gaar ah. BIOS iyo UEFI waa laba profile oo kala duwan, mid walbana image-kiisa ku xiran.

## Xadka awoodaha network-ka

UEFI HTTP path-ku wuxuu tijaabo ku gudbay DHCP iyo laba HTTP GET oo is xiga, kuna wajahan numeric IP ku jira local fixture xaddidan. DNS/hostname lama tijaabin, tijaabada fixture-kuna ma xaqiijinayso Internet guud. Browser-ku waa HTTP text viewer. HTTPS/TLS, JavaScript, CSS, sawirro ama browsing aan xad lahayn lama sheeganayo. BIOS networking-ku wuxuu adeegsadaa RTL8139-giisa iyo QEMU user networking ee tijaabooyin xaddidan. Labada profile midkoodna ma sheeganayo radio, telefoon, tower ama satellite connectivity iyada oo aan la hayn driver, protocol, oggolaansho iyo qalab si gaar ah loo xaqiijiyey.

## Hubinta xirmada

`SHA256SUMS` wuxuu xambaarsan yahay hashes-ka labada raw disk image. Ka dib markaad soo saarto ZIP-ga, ku hubi:

```sh
sha256sum -c SHA256SUMS
```

Faylka dhinaca yaal ee `FadalOS-Phase2.42-UTM-iOS.zip.sha256` wuxuu hubiyaa ZIP-ga laftiisa. Dhismaha BIOS iyo QEMU regression suite-ku waxay gudbeen `scripts/validate-repo.sh --uefi`. UEFI command-completion test-ku wuxuu image-ka ku boot-gareeyey QEMU/OVMF. Wuxuu xaqiijiyey `who` → `whoami`, in prefix-ka mugdiga ah ee `p` aanu is beddelin, iyo in Tab focus-kiisii sidii hore u shaqeeyo. Packager-ku wuxuu hubiyaa ZIP integrity, gudaha checksums-ka iyo in images-ka la xirmay ay byte-byte ula mid yihiin kuwii la dhisay.
