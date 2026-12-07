# Horumar P2.39 — Windows graphical FadalOS package

P2.39 wuxuu beddelay Windows launcher-ka default-ka ah si uu u bilaabo FadalOS x86-64 UEFI graphical desktop, halkii uu si toos ah uga bilaabi lahaa BIOS console image. Double-click-ka `FadalWatch.exe` wuxuu hadda isticmaalaa `qemu-system-x86_64.exe`, q35 machine, 128 MiB RAM, `fadal-uefi.img`, `OVMF_CODE.fd`, RTL8139 virtual NIC iyo QEMU user networking.

Muuqaalka guest-ku wuxuu sii wadaa FadalOS-native Dragon splash, top bar, taskbar/Start launcher, Files, System, Browser iyo Terminal windows. `FadalWatch.exe --bios` iyo `FadalWatch-console.cmd` waxay ilaalinayaan BIOS fallback-ka, sidaas darteed BIOS iyo UEFI paths weli waa kala madax-bannaan.

Full package-ka P2.39 wuxuu wataa `FadalWatch.exe`, labada raw disk image, `OVMF_CODE.fd`, QEMU Windows x64 installer-ka rasmiga ah, setup helper, README iyo `SHA256SUMS`. Package extraction iyo internal hashes dhammaantood way gudbeen. Launcher-ku wuxuu ku build-gareeyey PE32+ x86-64, waxaana binary-ga laga helay markers-ka UEFI image, OVMF firmware, x86-64 QEMU iyo `--bios` fallback.

Archive-ka cusub waa:

`FadalOS-Phase2.39-Windows-x64-Full.zip`

SHA-256:

`ef969e4a1ec158fc16ba954f04d22bf7db530db54adc91e657b118d133eaa775`

QEMU iyo OVMF waa build/test infrastructure ama firmware distribution oo Windows host-ka ku jira; guest runtime-ka FadalOS weli ma isticmaalo Linux, Ubuntu ama Debian.
