# FadalOS Windows x64 graphical package

`FadalWatch.exe` waa launcher Win32 ah oo si gaar ah loogu sameeyey FadalOS. Double-click ku samee `FadalWatch.exe`; default ahaan wuxuu furayaa FadalOS x86-64 UEFI graphical desktop gudaha QEMU, isagoo adeegsanaya window muuqata oo leh Dragon splash, top bar, taskbar, Files, System, Browser iyo Terminal windows. Ujeeddadu waa in FadalOS Windows-ka uga furmo sida laptop/desktop OS la isticmaali karo, ee uusan u ekaan terminal QEMU oo keliya.

Windows-ku waa host-ka haya launcher-ka iyo QEMU oo keliya. Guest runtime-ka FadalOS wuxuu ku shaqeeyaa FadalOS-native UEFI payload; Linux, Ubuntu ama Debian guest runtime ahaan looma isticmaalo.

## Default graphical boot

Launcher-ku wuxuu raadiyaa `qemu-system-x86_64.exe`, wuxuu isticmaalaa `fadal-uefi.img`, wuxuuna ku daraa `OVMF_CODE.fd` si UEFI desktop-ku si toos ah u kaco. QEMU waxaa lagu bilaabaa q35 machine, 128 MiB RAM, RTL8139 virtual NIC, QEMU user networking iyo graphical display.

Haddii user-ku u baahdo BIOS kernel-ka, waxaa la isticmaali karaa:

```text
FadalWatch.exe --bios
```

`--bios` wuxuu bilaabaa `qemu-system-i386.exe` iyo `fadal-kernel.img`. `FadalWatch-console.cmd` waa fallback-ka BIOS command-line launcher-ka.

## Hal mar diyaarinta Windows

Haddii QEMU uusan laptop-ka ku jirin, launcher-ku wuxuu furaa `FadalWatch-Install-QEMU.cmd`. Helper-ku wuxuu soo dejistaa QEMU Windows x64 installer-ka rasmiga ah, wuxuu muujiyaa progress iyo retries, wuxuu xaqiijiyaa SHA-512, kadibna wuxuu bilaabaa installer-ka. Full ZIP-ga P2.39 wuxuu sidoo kale wataa installer-ka QEMU Windows x64 si setup-ku u shaqeeyo iyadoo download kale aan loo baahnayn.

QEMU waa third-party software, waxaana loo baahan yahay installation buuxa. Haddii Windows soo bandhigo `libcrypto-3-x64.dll` ama `libssl-3-x64.dll` missing, ha koobiyeeyn executable-ka oo keliya; ku rakib QEMU installer-ka oo dhammaystiran.

## Faylasha package-ka

- `FadalWatch.exe` — default graphical UEFI launcher.
- `fadal-uefi.img` — FadalOS UEFI desktop image.
- `OVMF_CODE.fd` — UEFI firmware code image.
- `fadal-kernel.img` — BIOS fallback image.
- `FadalWatch-console.cmd` — BIOS console fallback.
- `FadalWatch-Install-QEMU.cmd` — verified QEMU setup helper.
- `qemu-w64-setup-20261201.exe` — official QEMU Windows x64 installer.
- `SHA256SUMS` — checksums-ka files-ka muhiimka ah.

## Waxa muuqaal ahaan laga filan karo

UEFI desktop-ku wuxuu leeyahay Dragon startup splash, blue workspace, top bar, taskbar/Start launcher iyo floating windows. Files wuxuu maamulaa persistent `/home/root` tree; System wuxuu soo bandhigaa UEFI/GOP iyo capabilities; Browser-ku waa bounded native HTTP text browser; Terminal-ku wuxuu leeyahay command editor, history, selection, mouse input iyo window controls.

Muuqaalka waa FadalOS-native oo si gaar ah loo dhisay, laakiin weli waa emulator package ku shaqeeya QEMU. Sidaa darteed ma aha Windows kernel driver ama native bare-metal Windows executable. FadalOS guest runtime-ku se ma isticmaalo Linux/Ubuntu/Debian.

## Network iyo xuduudaha capability-ga

UEFI path-ku wuxuu isticmaalaa firmware-backed SNP/HTTP capabilities. BIOS fallback-ku wuxuu isticmaalaa native RTL8139 path. QEMU user networking waa NAT packet transport, ma aha host L2 bridge. Network, radio, telephone, tower ama satellite capabilities lama sheeganayo ilaa driver, protocol, permissions iyo hardware evidence dhab ah la helo.
