# Horumar P2.41: Modules iyo Settings oo la soo bandhigay

## Waxa la helay

Kormeerka UEFI desktop-ka wuxuu muujiyey in BIOS FSH modules-kii native-ka ahaa aysan tirtirmin. `fnet-scan`, `fnet-utils`, network status, drivers, package installation, Files, System iyo Browser waxay weli ku jireen code-ka ama terminal-ka. Waxa maqnaa wuxuu ahaa soo-bandhigidda qaar ka mid ah awoodahaas ee UEFI Start menu-ga.

## Isbeddellada maanta

UEFI desktop-ka waxaa lagu daray `MODULES` iyo `SETTINGS` oo ah laba daaqadood oo kala duwan. Labaduba waxay isticmaalaan window controls-kii hore, taskbar focus-ka iyo ESC/TAB behavior-ka jira.

`MODULES` wuxuu soo bandhigayaa GOP desktop, UEFI HTTP/downloads, FNet foundation, RTL8139 driver foundation, `fnet-utils`, `fnet-scan` iyo amarada UEFI terminal-ka. Qaybaha BIOS iyo UEFI waxaa loo calaamadeeyey si aysan u noqon sheegasho khaldan oo ah in driver BIOS-ku si toos ah UEFI uga shaqaynayo.

`SETTINGS` wuxuu soo bandhigayaa dejimaha hadda la taageero: UEFI GOP desktop, PS/2 keyboard iyo mouse, Fadal64 UEFI payload, UEFI HTTP/SNP network status, persistent home marka uu firmware-ku bixiyo, iyo kala-soocidda BIOS/UEFI runtimes. Daaqaddu ma sheeganayso options aan native support lahayn.

Start menu-ga waxaa lagu daray labada entry ee cusub. Desktop workspace-gana waxaa lagu daray launcher cards. Afartii app ee hore—Terminal, Files, System iyo Browser—lama beddelin.

## Tijaabooyin

UEFI loader-ka iyo payload-ka waxaa lagu dhisay cross-toolchain-ka x86_64. GNU-EFI amd64 waxaa si local ah looga soo saaray Ubuntu archive, sababtoo ah ports source-ka ARM64 ma bixin amd64 package indexes. Waxaa la xaqiijiyey FDL64 v3 header patch, cabbirka payload-ka iyo PE32+ x86-64 UEFI output-ka.

Full UEFI/QEMU build iyo validation way gudbeen. Makefile-ka hadda wuxuu si toos ah u doortaa x86_64 cross-tools marka ay jiraan, wuxuuna aqbalaa `EFI_ROOT` si staged GNU-EFI tree loogu isticmaalo hal variable.

BIOS `make -C kernel clean check` wuxuu gudbay, oo ay ku jiraan independence guard, kernel-size guard, boot smoke test, memory-window test iyo protection checks.

Regression script-ka `test-uefi-keyboard-focus.py` waxaa lagu daray checks gaar ah oo loogu talagalay Start > Modules, Start > Settings iyo labada launcher card. `test-launcher-cards` wuxuu gudbay dhammaan lixda app: Terminal, Files, System, Browser, Modules iyo Settings.

`test-window-controls` wuxuu gudbay. Tijaabadu waxay xaqiijisay Start > Files, Start > System, Start > Browser, Start > Modules iyo Start > Settings, iyo sidoo kale window controls, keyboard focus, downloads, scrolling iyo persistent-home navigation. Intii tijaabada lagu jiray waxaa la saxay routing-ka si Start menu-gu uusan terminal body-gu u qaban clicks-ka menu-ga.

UEFI DNS4 bounded resolver ayaa lagu daray. Hostname URL-ku wuxuu marka hore maraa EFI_DNS4 `HostNameToIp`, kadibna HTTP request-ku wuxuu isticmaalaa IPv4-ga la helay isagoo ilaalinaya `Host` header-ka. Resolver-ku wuxuu leeyahay timeout xadidan, wuxuuna dib u configure-gareeyaa DNS4 kadib DHCP lease.

`test-network-audit` wuxuu mar kale gudbay, waxaana xaqiijiyey saddex SNP interfaces, DHCP `10.0.2.15/24`, DNS4 service binding iyo protocol instance, iyo laba HTTP GET oo numeric-IP ah. Hostname probe-ga `10.0.2.100.nip.io` wali fixture-ka ma gaarin, xitaa markii QEMU internet mode loo oggolaaday. Sidaas darteed DNS guud iyo Internet guud weli lama xaqiijin.

QEMU audit script-ka waxaa lagu daray `--allow-internet` diagnostic option. Default-ku weli waa `restrict=on`, si fixture tests-ku u ahaadaan kuwo xaddidan. Python syntax check iyo `git diff --check` way gudbeen.

## Xuduudaha la ilaaliyey

Isbeddelladani ma beddelin BIOS/UEFI separation, ma keenin Linux userspace, mana sheegan Python, Firefox, HTTPS/TLS buuxa, JavaScript buuxa ama drivers aan la hirgelin. P2.40 archive lama taaban.
