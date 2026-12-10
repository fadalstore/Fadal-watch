# Horumarka FadalOS P2.43: amarada Soomaaliga

P2.43 wuxuu ku daray amarada Af-Soomaaliga ee terminal-ka UEFI, iyada oo aan wax laga beddelin renderer-ka desktop-ka FadalOS.

## Waxyaabaha lagu daray

- `caawi` wuxuu soo bandhigaa liiska amarada Soomaaliga.
- `nadiifi` wuxuu nadiifiyaa terminal-ka, `xogta` wuxuu muujiyaa nooca FadalOS, `shaqo` wuxuu taxaa qaybaha nidaamka, `isku-xir`na wuxuu soo bandhigaa warbixinta xaaladda shabakadda.
- `furan [app]` wuxuu furaa Start menu-ga ama app la magacaabay. Apps-ka la aqbalo waa `terminal`, `files`, `system`, `browser`, `modules`, iyo `settings`.
- `xir` wuxuu xidhaa daaqadda firfircoon. `dibubilow` wuxuu dib u bilaabaa guest-ka UEFI.
- Amarrada `fadal version`, `modules`, `net`, `home`, `focus`, `close`, `restore`, iyo `reboot` iyo soo-gaabiyeyaashooda ayaa lagu daray ama la xaqiijiyey.

## Tijaabooyinka la sameeyey

`scripts/validate-repo.sh --uefi` ayaa la socodsiiyey GNU-EFI toolchain-ka deegaanka, wuxuuna dhisay BIOS/UEFI-ga, socodsiiyey suite-ka repository-ga iyo EFI page-protection check-ga, kana gudbay.

`make -C kernel/uefi test-keyboard-focus` wuxuu QEMU/OVMF ku xaqiijiyey in `Tab` si sax ah u kala beddelo focus-ka desktop-ka iyo terminal-ka. `make -C kernel/uefi test-somali-commands` wuxuu boot-gareeyey UEFI image-ka, tijaabiyey amarada Soomaaliga iyo aliases-ka, furitaanka menu/apps-ka, xidhitaanka terminal-ka, iyo reboot-ka `frb`, `fadal reboot`, iyo `dibubilow`. Labada target waxay ku shaqeeyeen QEMU/OVMF.

Framebuffer-ka laga eegay QEMU waa `kernel/uefi/out/somali-commands.ppm`. Qaabka desktop-ka ee FadalOS lama beddelin; source diff-ku kuma jiro koodhka sawiridda desktop-ka.

## Xadka shabakadda

`isku-xir` wuxuu soo bandhigaa capabilities iyo counters ay UEFI firmware-ku bixiso. Ma sameeyo codsi shabakad oo cusub. Tijaabo hore oo P2.42 ah waxay xaqiijisay DHCP iyo laba HTTP GET oo plaintext ah oo ku wajahan local fixture numeric-IP ah. Tijaabadaasi ma xaqiijinayso DNS/hostname ama Internet guud. HTTPS/TLS lama hirgelin mana tijaabna.

## Xirmada

Xirmada cusub waa `FadalOS-Phase2.43-UTM-iOS.zip`; P2.42 iyo archives-kii ka horreeyey lama dul qorin. README-ga xirmada waa `docs/PHASE2.43_UTM_PACKAGE_README.md`.
