# FadalOS P2.31 — Native ARP reply status

P2.31 wuxuu xoojinayaa `fnet-scan arp A.B.C.D` ee BIOS FSH. Syscall 39 hadda ma soo celiyo `0xffffffff` marka network-ku diyaar ahayn, sababtoo ah taas waxay u ekaan kari lahayd success dhinaca shell-ka. Contract-ka cusub waa:

- `0`: native network unavailable, package missing, ama transmit failure.
- `1`: ARP request-ka native RTL8139 transmit path ayaa gudbay, laakiin bounded receive drain-ku reply ma arkin.
- `2`: valid ARP reply ayaa la helay, waxaana sender IP-ga lagu geliyey native ARP cache.

`fnet_arp_probe_wait()` wuxuu diraa request-ka, kadibna wuxuu sameeyaa ugu badnaan 32 receive polls; ma aha loop aan xad lahayn, mana xannibo boot-ka. FSH wuxuu soo bandhigaa `native network unavailable`, `ARP request transmitted`, ama `ARP reply received` iyadoo ku xiran status-ka dhabta ah.

Tani ma sheeganayso Internet guud, DNS, ama ARP reply aan QEMU/hardware lagu xaqiijin. BIOS iyo UEFI paths waa kala madax-bannaan, Linux/Ubuntu-na guest runtime ahaan lama isticmaalo.

Verification: `make -C kernel check`, `make -C kernel/uefi check`, iyo `git diff --check` waa in ay gudbaan ka hor release packaging. P2.31 source checkpoint-kan UTM ZIP cusub looma samayn; P2.30 archive-kii hore waa frozen oo lama dul-qorayo.
