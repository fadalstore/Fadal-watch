# FadalOS P2.27 — Persistent Native Directory Records

P2.27 wuxuu ka gudbayaa shell-only namespace-ka P2.26 wuxuuna ku darayaa directory records dhab ah oo ku jira BIOS FAT12 volume-ka FadalOS.

FAT12 hadda wuxuu leeyahay `fat12_make_directory()` iyo `fat12_is_directory()`. Directory kasta wuxuu helayaa root directory entry, directory attribute, cluster u gaar ah, iyo `.`/`..` records. FAT copies-ka waa la cusboonaysiiyaa si records-ku u noqdaan persistent marka volume-ka ATA dib loo qoro.

VFS wuxuu helay `vfs_make_directory(path)`. Path-ku wuxuu hadda ka abuuri karaa hal child directory oo mount-ka hoostiisa ah; backend-ka FAT12 ayaa fulinaya, halka RAMFS uusan weli sheegan directory support. Kernel startup-ka cusub wuxuu abuuraa ama xaqiijiyaa `/home`, `/download`, iyo `/system`, kadibna wuxuu volume-ka ku persistence-gareeyaa ATA.

Tallaabadani ma sheeganayso nested file read/write ama full path-aware `ls/open/stat`. Faylasha ku jira directory clusters, parent/child traversal, directory listing-ka path-specific, iyo `cd` oo si toos ah ugu xirnaada VFS cwd ayaa ah P2.28. BIOS iyo UEFI implementations weli waa kala madax-bannaan.

Verification-ka P2.27 wuxuu dhaafay `make -C kernel check`, `make -C kernel/uefi check`, iyo `git diff --check`. Smoke log-ku wuxuu xaqiijiyey `filesystem: FadalOS native directories persisted (home, download, system)`. UTM ZIP cusub lama samayn.
