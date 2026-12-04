# FadalOS P2.30 — Native Network Tool Package Foundation

P2.30 wuxuu diyaariyey native package foundation-ka `fnet-scan`. Package-ku wuxuu leeyahay manifest `fadal-native-v1`, version `0.1.0`, native kind, dependency `fnet-utils`, persistent package-database record, iyo install syscall gaar ah. Kernel syscall 39 wuxuu diyaariyey native ARP probe boundary oo ku xiran FNet/RTL8139 readiness iyo `fnet_arp_probe()`.

ARP probe-ku wuxuu si dhab ah u dhisaa una diraa Ethernet ARP request isagoo maraya native RTL8139 transmit path; ma aha host `nmap`, Linux process, ama magaca tool oo keliya. ABI-gu wuxuu diidayaa probe haddii `fnet-scan` aan la rakibin ama native network path uusan diyaar ahayn.

FSH user command-ka `fnet-scan arp A.B.C.D` waxaa lagu daray second-page extension mechanism. `.fsh_probe` wuxuu weli ku yaal `0x00200f00` oo aan la dhaqaajin; `.fsh_ext` wuxuu ka bilaabmaa `0x00201000`, waxaana user address-space-ku u map-gareeyaa laba bog oo read-only ah. `fadal install fnet-scan` wuxuu isticmaalaa syscall 40, halka command-ku uu hubiyo package state, validate-gareeyo IPv4-ga, kadibna u yeero syscall 39. ABI-ga syscall 39 hadda waa `0=unavailable`, `1=ARP request transmitted/no reply observed`, `2=valid ARP reply received`; reply lama sheeganayo ilaa receive/cache path-ku xaqiijiyo.

BIOS iyo UEFI paths waa kala madax-bannaan. Linux/Ubuntu lama isticmaalo guest runtime ahaan. `make -C kernel check`, `make -C kernel/uefi check`, iyo `git diff --check` way gudbeen. UTM release archive-ka `FadalOS-Phase2.30-UTM-iOS.zip` iyo checksum-kiisa waa la sameeyey iyadoo archive-yadii hore la ilaalinayo.
