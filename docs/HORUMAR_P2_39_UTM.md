# Horumar P2.39 — UTM graphical desktop package

UTM P2.39 wuxuu wataa laba profile oo kala madax-bannaan. `FadalWatch-UEFI.utm` waa graphical FadalOS desktop-ka leh Dragon splash, top bar, taskbar, Files, System, Browser iyo Terminal windows. `FadalWatch-BIOS.utm` waa 32-bit freestanding BIOS kernel-ka iyo native shell-kiisa.

UEFI profile-ku wuxuu isticmaalaa FDL64 v3 payload, GOP framebuffer, PS/2 input, persistent ESP-backed home tree iyo firmware-backed capability services. BIOS profile-ku wuxuu isticmaalaa capability registry-ga cusub iyo native RTL8139/ATA/VFS path-kiisa. Labada guest runtime midna kuma tiirsana Linux, Ubuntu ama Debian.

Tijaabooyinka P2.39 waxaa ka mid ah `make -C kernel check`, BIOS loader/memory/write-protection regression matrix, `make -C kernel/uefi clean check payload`, UEFI image creation, internal ZIP extraction, raw-image SHA256 verification iyo staged profile integrity verification.

Archive-ka cusub waa `FadalOS-Phase2.39-UTM-iOS.zip`.

SHA-256:

`0686af7560eeef0c6795c1e4d3a28d246c09dcf4177be4a2219dd8a58a6a4b80`

Archives-kii UTM ee hore lama overwrite-gareyn.
