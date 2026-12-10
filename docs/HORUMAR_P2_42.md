# Horumar P2.42: Buuxinta amar gaar ah ee UEFI terminal

## Waxa la beddelay

UEFI desktop terminal-ku wuxuu hadda ku buuxin karaa amar built-in ah oo prefix-kiisu hal amar oo keliya la jaanqaado. `Ctrl+Space` ayaa kiciya buuxinta. Tusaale ahaan, `who` wuxuu noqdaa `whoami`; prefix mugdi ah sida `p` sidiisii ayuu ahaanayaa. `Tab` weli wuxuu beddelaa focus-ka desktop-ka iyo terminal-ka.

Buuxintu waxay shaqaysaa marka cursor-ku joogo dhammaadka khadka oo aan dood amar lagu darin. Haddii prefix-ku aanu lahayn hal match, khadku isma beddelo.

## Faahfaahinta farsamo

Payload-ka FDL64 waxaa loo raro meel xusuus ah oo firmware-ku doorto, mana hirgeliyo dib-u-hagaajinta tilmaameyaasha ELF. Sidaas darteed, jadwalka amaradu wuxuu u adeegsadaa xarfo fixed-width ah oo ku dhex jira payload-ka, halkii uu ka ahaan lahaa array tilmaameyaal absolut ah. Tani waxay ka dhigaysaa raadinta prefix-ka mid aan ku tiirsanayn relocations.

Waxaa lagu daray `make -C kernel/uefi test-terminal-completion`. Tijaabadu waxay ka boot-gareysaa UEFI image-ka QEMU/OVMF, waxay dirtaa furayaasha keyboard-ka, waxayna xaqiijisaa natiijada serial-ka.

## Tijaabooyinka

- `test-terminal-completion` wuxuu gudbay: Tab wuxuu ilaaliyey kala beddelka focus-ka; `who` wuxuu ku dhammaaday `whoami` oo `root` ayuu soo saaray; `p` isma beddelin, waxaana la diiday sida amar aan jirin.
- Framebuffer-ka QEMU/OVMF waxaa la qabtay oo muuqaal ahaan loo eegay ka dib tijaabada.
- `scripts/validate-repo.sh --uefi` wuxuu gudbay. Waxaa ku jiray BIOS independence/size checks iyo QEMU boot, memory-window iyo protection tests, iyo UEFI loader/payload/page-protection builds.
- `python3 -m py_compile scripts/test-uefi-keyboard-focus.py` iyo `git diff --check` way gudbeen.

## Xadka isbeddelka

Sifadu waxay khusaysaa UEFI desktop terminal-ka oo keliya. Ma beddelayso keyboard routing-ka BIOS-ka ama gelinta terminal-ka marka UEFI desktop mode-ku aanu shaqayn. Ma sheeganayso isku-xir internet, DNS ama HTTPS/TLS cusub.
