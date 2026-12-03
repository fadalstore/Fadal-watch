# FadalOS P2.28 — Path-Aware Directory Lookup Foundation

P2.28 wuxuu VFS iyo BIOS FAT12 backend-ka ku darayaa path-aware lookup oo ka shaqeeya root-ka iyo hal heer oo native directory ah. Path-yada sida `/KERNEL.TXT` iyo `/home/FILE.TXT` hadda waxay leeyihiin resolver iyo read path u gaar ah; directory listing path-specific ahna wuxuu taageeraa `/`, `/home`, `/download`, iyo `/system`.

FAT12 wuxuu hadda kala saaraa root directory entries iyo entries ku jira directory cluster. Resolver-ku wuxuu hubiyaa directory attribute-ka, wuxuu raadiyaa child entry-ga, wuxuuna raacaa FAT cluster chain-ka marka file la akhrinayo. `.` iyo `..` records-kii P2.27 waxaa lagu sii hayaa directory semantics sax ah. VFS mount operations waxay isticmaalaan path-aware FAT12 reader/list adapter-ka, halka RAMFS uusan weli sheegan directory listing support.

Kernel startup self-test-ku wuxuu xaqiijiyaa in `/home`, `/download`, iyo `/system` ay yihiin directories dhab ah, in `/home` la list-gareyn karo, iyo in `/KERNEL.TXT` lagu akhriyi karo VFS path API. BIOS iyo UEFI implementations weli waa kala madax-bannaan.

P2.28 weli ma ballanqaadayo nested write/create, full multi-level traversal, ama shell `open/stat/listdir` syscall path arguments. Tallaabada xigta waa in la sameeyo nested file write iyo FD metadata path support, kadibna syscall ABI-ga lagu xiro path-aware `open`, `stat`, iyo `listdir` iyadoo user-buffer validation la ilaalinayo.

Verification: `make -C kernel check`, `make -C kernel/uefi check`, iyo `git diff --check` dhammaantood way gudbeen. BIOS image-ku wuxuu ahaa `57145/61440` bytes. UTM ZIP cusub lama samayn.
