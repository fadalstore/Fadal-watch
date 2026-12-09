# Horumar P2.41: Modules iyo Settings oo la soo bandhigay

## Waxa la helay

Kormeerka UEFI desktop-ka wuxuu muujiyey in BIOS FSH modules-kii native-ka ahaa aysan tirtirmin. `fnet-scan`, `fnet-utils`, network status, drivers, package installation, Files, System iyo Browser waxay weli ku jireen code-ka ama terminal-ka. Waxa maqnaa wuxuu ahaa soo-bandhigidda qaar ka mid ah awoodahaas ee UEFI Start menu-ga.

## Isbeddellada maanta

UEFI desktop-ka waxaa lagu daray `MODULES` iyo `SETTINGS` oo ah laba daaqadood oo kala duwan. Labaduba waxay isticmaalaan window controls-kii hore, taskbar focus-ka iyo ESC/TAB behavior-ka jira.

`MODULES` wuxuu soo bandhigayaa GOP desktop, UEFI HTTP/downloads, FNet foundation, RTL8139 driver foundation, `fnet-utils`, `fnet-scan` iyo amarada UEFI terminal-ka. Qaybaha BIOS iyo UEFI waxaa loo calaamadeeyey si aysan u noqon sheegasho khaldan oo ah in driver BIOS-ku si toos ah UEFI uga shaqaynayo.

`SETTINGS` wuxuu soo bandhigayaa dejimaha hadda la taageero: UEFI GOP desktop, PS/2 keyboard iyo mouse, Fadal64 UEFI payload, UEFI HTTP/SNP network status, persistent home marka uu firmware-ku bixiyo, iyo kala-soocidda BIOS/UEFI runtimes. Daaqaddu ma sheeganayso options aan native support lahayn.

Start menu-ga waxaa lagu daray labada entry ee cusub. Desktop workspace-gana waxaa lagu daray launcher cards. Afartii app ee hore—Terminal, Files, System iyo Browser—lama beddelin.

## Tijaabooyin

UEFI payload-ka waxaa lagu compile-gareeyey cross-toolchain-ka x86_64, waxaana la xaqiijiyey FDL64 v3 header patch iyo cabbirka payload-ka. BIOS `make -C kernel clean check` wuxuu gudbay, oo ay ku jiraan independence guard, kernel-size guard, boot smoke test, memory-window test iyo protection checks.

Regression script-ka `test-uefi-keyboard-focus.py` waxaa lagu daray checks gaar ah oo loogu talagalay Start > Modules, Start > Settings iyo labada launcher card. Python syntax check iyo `git diff --check` way gudbeen.

Full UEFI/QEMU regression-ka lama ordi karin deegaanka build-ka maanta, sababtoo ah GNU-EFI `crt0-efi-x86_64.o` iyo `elf_x86_64_efi.lds` kuma jiraan sandbox-ka. OVMF iyo QEMU way jiraan. Lama sheegin in test-ka QEMU uu gudbay ilaa artifacts-ka GNU-EFI la helo.

## Xuduudaha la ilaaliyey

Isbeddelladani ma beddelin BIOS/UEFI separation, ma keenin Linux userspace, mana sheegan Python, Firefox, HTTPS/TLS buuxa, JavaScript buuxa ama drivers aan la hirgelin. P2.40 archive lama taaban.
