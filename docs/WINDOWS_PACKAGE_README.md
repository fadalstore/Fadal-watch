# FadalOS Windows x64 package

`FadalWatch.exe` waa launcher Win32 ah oo si gaar ah loogu sameeyey FadalOS. Double-click ku samee `FadalWatch.exe`; wuxuu ka raadinayaa `qemu-system-i386.exe` marka hore isla folder-ka ZIP-ga, kadibna PATH-ka Windows iyo meelaha caadiga ah ee QEMU lagu rakibo. Wuxuu bilaabayaa `fadal-kernel.img` isagoo adeegsanaya FadalOS BIOS kernel, 64 MiB RAM, RTL8139 NIC, iyo QEMU user networking.

Haddii QEMU uusan laptop-ka ku jirin, launcher-ku wuxuu si toos ah u furaa `FadalWatch-Install-QEMU.cmd`. Helper-ku wuxuu soo dejistaa QEMU Windows x64 installer-ka rasmiga ah, wuxuu muujiyaa download progress iyo retries, wuxuu hubiyaa SHA-512 checksum-ka, kadibna wuxuu bilaabaa installer-ka. Haddii installer hore loo soo dejiyey, wuxuu marka hore hubiyaa cache-ga si uusan mar kale u soo dejin. Marka rakibiddu dhammaato, fur `FadalWatch.exe` mar kale.

QEMU waa inuu noqdaa installation buuxa. Haddii Windows soo bandhigo `libcrypto-3-x64.dll` ama `libssl-3-x64.dll` missing, ha koobiyeeyn `qemu-system-i386.exe` oo keliya; ka saar QEMU-ga aan dhamaystirnayn oo ku rakib installer-ka buuxa. Launcher-ku hadda wuxuu hubiyaa DLL-yadan oo ma dooranayo QEMU executable aan dhammaystirnayn.

## Hal mar diyaarinta Windows

ZIP-kan wuxuu wataa launcher-ka FadalOS iyo disk image-ka FadalOS. Full ZIP-ga `FadalOS-Phase2.37-Windows-x64-Full.zip` wuxuu sidoo kale wataa installer-ka QEMU Windows x64 ee rasmiga ah, si setup-ku u shaqeeyo xitaa iyadoo aan download kale la samayn. QEMU waa mashruuc third-party ah. Haddii aad isticmaalayso ZIP yar oo aan installer-ka wadan, helper-ku wuxuu ka soo dejisanayaa QEMU Windows x64 ilaha rasmiga ah ee QEMU download page-ka:

<https://www.qemu.org/download/>

Bogga rasmiga ahi wuxuu Windows users u tilmaamaa Stefan Weil's 64-bit installers. Ku rakib QEMU, kadibna fur `FadalWatch.exe` mar kasta oo aad rabto FadalOS. Haddii aad haysato portable QEMU, ku rid `qemu-system-i386.exe` isla folder-ka `FadalWatch.exe`.

## Waxa uu yahay iyo waxa uusan ahayn

FadalOS gudaha QEMU wuxuu boot-gareeyaa kernel freestanding ah oo aan Linux ama Ubuntu guest runtime ahaan u adeegsan. Windows-ku wuxuu halkan yahay host-ka keliya ee haya QEMU iyo launcher-ka. BIOS iyo UEFI paths-ka FadalOS waxay sii ahaanayaan kuwo kala madax-bannaan; package-kan Windows wuxuu hadda bilaabaa BIOS path-ka la tijaabiyey.

QEMU `user` networking waa NAT packet transport, ma aha host L2 bridge. Waxay u saamaxaysaa RTL8139-ga FadalOS inuu helo virtual network iyo gateway caadi ahaan `10.0.2.2`; ma caddaynayso in FadalOS uu leeyahay DNS, HTTPS/TLS, ama browser Internet oo dhammaystiran. Gudaha FadalOS waxaad ku tijaabin kartaa:

```text
fadal install fnet-utils
fadal install fnet-scan
fnet-scan arp 10.0.2.2
```

## Faylasha

- `FadalWatch.exe` — launcher-ka Windows x64.
- `FadalWatch-Install-QEMU.cmd` — verified QEMU setup helper haddii QEMU maqan yahay.
- `fadal-kernel.img` — disk image-ka BIOS FadalOS.
- `FadalWatch-console.cmd` — fallback command-line launcher.
- `SHA256SUMS` — hashes-ka launcher-ka iyo image-ka.

Qalabka source-ka ah iyo habka dib loogu dhiso ZIP-kan waxay ku jiraan repository-ga Fadal-watch. QEMU laftiisa wuxuu leeyahay ruqsad iyo distribution terms u gaar ah; eeg QEMU project documentation haddii aad dib u qaybiso binary-gaas.
