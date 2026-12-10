# Xirmada UTM ee FadalOS Phase 2.43

Xirmada `FadalOS-Phase2.43-UTM-iOS.zip` waxay wadataa laba profile oo UTM ah iyo disk-yadooda kala duwan:

- `FadalWatch-UEFI.utm` — Fadal64 x86-64, desktop-ka GOP, iyo terminal-ka amarrada.
- `FadalWatch-BIOS.utm` — kernel-ka BIOS ee 32-bit freestanding ah.

UTM gudaheeda dooro **Emulate**, hana dooran **Virtualize**. Profile kasta ku xidh disk-giisa. Ha isku beddelin BIOS iyo UEFI disk-yada.

## Amarrada P2.43

`caawi` wuxuu soo bandhigaa caawinta Af-Soomaaliga. Amarrada Soomaaliga ah waa `nadiifi`, `xogta`, `furan [app]`, `xir`, `dibubilow`, `shaqo`, iyo `isku-xir`. `furan` oo aan app lahayn wuxuu furaa Start menu-ga. `furan modules` wuxuu furaa Modules; apps-ka la aqbalo waxaa ka mid ah `terminal`, `files`, `system`, `browser`, `modules`, iyo `settings`.

Qaabka guud ee FadalOS waa `fadal version`, `fadal modules`, `fadal net`, `fadal home`, `fadal focus`, `fadal close`, `fadal restore`, iyo `fadal reboot`. Soo-gaabiyeyaashu waa `fv`, `fm`, `fn`, `fh`, `ff`, `fc`, `fr`, iyo `frb`. `xir` ama `fadal close` waxay xidhi karaan terminal-ka firfircoon; `Tab` ayaa dib u soo celiya focus-ka terminal-ka.

Desktop-ka FadalOS lama beddelin. Isbeddelka P2.43 wuxuu ku kooban yahay amarada terminal-ka, jawaabahooda, iyo tijaabooyinkooda.

## Xadka awoodaha shabakadda

`isku-xir` wuxuu soo bandhigaa xaaladda SNP/UEFI, DHCP/IPv4, routes, HTTP iyo DNS4 ee firmware-ku bixiyo. Waa warbixin xaaladeed; amar-kani kaligiis HTTP ma diro mana xaqiijiyo Internet.

Tijaabadii UEFI ee P2.42 waxay xaqiijisay DHCP iyo laba HTTP GET oo is xiga oo loo diray numeric IP ku jira local fixture xaddidan. Tani waxay xaqiijinaysaa jidka fixture-kaas oo keliya. DNS/hostname resolution iyo Internet guud lama xaqiijin. HTTPS/TLS iyo xaqiijinta shahaadooyinka lama hirgelin mana tijaabna.

## Hubinta iyo furista xirmada

Faylka dhinaca yaal ee `FadalOS-Phase2.43-UTM-iOS.zip.sha256` wuxuu xaqiijiyaa ZIP-ga. Gudaha ZIP-ga, `SHA256SUMS` wuxuu xaqiijiyaa labada raw disk image.

```sh
sha256sum -c FadalOS-Phase2.43-UTM-iOS.zip.sha256
mkdir -p FadalOS-Phase2.43-UTM-iOS
unzip -q FadalOS-Phase2.43-UTM-iOS.zip -d FadalOS-Phase2.43-UTM-iOS
cd FadalOS-Phase2.43-UTM-iOS
sha256sum -c SHA256SUMS
```

Dhismihii BIOS/UEFI wuxuu maray `scripts/validate-repo.sh --uefi`. UEFI-ga waxaa lagu boot-gareeyey QEMU/OVMF; tijaabada `make -C kernel/uefi test-somali-commands` waxay xaqiijisay amarada Soomaaliga, aliases-ka, menu-ga/apps-ka, iyo saddexda dariiqo reboot. Sawirka QEMU ee la eegay waa `kernel/uefi/out/somali-commands.ppm`. Tijaabadani ma aha boot ku dhex dhacay app-ka UTM.
