# FadalOS P2.29 — Native Nested File Write iyo Path-Aware Syscalls

P2.29 wuxuu dhammaystirayaa tallaabada xigta ee filesystem/navigation native-ka FadalOS. FAT12 backend-ku hadda wuxuu abuuri karaa ama beddeli karaa file ku jira hal heer oo native directory ah, tusaale ahaan `/home/README.TXT` ama `/download/FILE.TXT`. Writer-ku wuxuu doortaa free directory slot, wuxuu sameeyaa FAT12 cluster chain, wuxuu cusboonaysiiyaa labada FAT mirror, wuxuuna diidaa in directory lagu dul-qoro file ahaan. Root file writes-kii hore way sii shaqaynayaan.

VFS `vfs_write_path()` hadda wuxuu si toos ah ugu gudbaa FAT12 path-aware writer-ka. Kernel startup self-test-ku wuxuu abuuraa `/home/README.TXT`, wuxuu dib uga akhriyaa VFS path API, wuxuu xaqiijiyaa size iyo bytes, wuxuu sameeyaa directory listing, kadibna wuxuu ku persist-gareeyaa ATA. Log-ga xaqiijinta waa `filesystem: nested native write/read/list passed`.

BIOS syscall layer-ku hadda wuxuu leeyahay bounded user-path copy helper oo fail-closed ah. `open` wuxuu aqbalaa root names iyo hal-level paths; file descriptor kasta wuxuu hayaa read buffer u gaar ah. `stat` wuxuu isticmaalaa path-ka la codsaday iyo `vfs_read_path()`. `listdir` wuxuu ilaaliyaa legacy root ABI-ga marka path pointer-ku yahay eber, wuxuuna taageeraa path pointer iyo length marka la bixiyo. User pointers iyo lengths waxaa la hubiyaa ka hor dereference ama copyout.

Scope-ka P2.29 weli waa hal-level traversal; multi-level paths sida `/home/docs/file` iyo directory rename/remove, rollback dhammaystiran oo allocation failure ah, iyo UEFI filesystem parity weli waa shaqooyinka xiga. BIOS iyo UEFI implementations waxay sii ahaanayaan kala madax-bannaan.

Verification: `make -C kernel check`, `make -C kernel/uefi check`, iyo `git diff --check` dhammaantood way gudbeen. BIOS image-ku wuxuu ahaa `57145/61440` bytes. UTM ZIP cusub lama samayn.

## P2.30 — Direct desktop launcher cards

P2.30 wuxuu desktop-ka ka dhigayaa mid si toos ah loo isticmaali karo: launcher cards-ka muuqda ee Terminal, Files, System iyo Browser hadda waa la gujin karaa. Card kasta wuxuu furaa ama soo celiyaa daaqaddiisa, wuxuu xirayaa Start menu haddii uu furnaa, wuxuuna siinayaa app-ka focus-ka saxda ah. Browser-ku wuxuu dib u bilaabaa URL-kiisa bilowga ah, halka Files uu ku laabto `/home/root`.

Waxaa lagu daray QEMU/OVMF regression target-ka `make -C kernel/uefi test-launcher-cards`, kaas oo gujiya afarta card oo xaqiijiya titlebar-ka iyo window body-ga. Resize regression-kii hore waxaa loo hayaa tijaabo gooni ah; build/test commands-ka UEFI waa in lagu sii mariyaa GNU-EFI amd64 overrides-ka documented-ka ah.
