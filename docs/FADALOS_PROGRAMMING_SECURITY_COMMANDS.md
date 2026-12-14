# FadalOS Programming iyo Security Commands

FadalOS waa freestanding x86_64 operating system; commands-kan ma furayaan Linux/Ubuntu shell, mana keenayaan Python, GCC ama package manager gudaha guest-ka ilaa si gaar ah native ahaan loo hirgeliyo.

## Terminal commands-ka hadda shaqeeya

```text
help
fadal help
version
modules
pwd
ls
ls /home/root
cd /home/root
cd ..
home
cat FILE
write FILE TEXT
mkdir DIRECTORY
rm FILE
whoami
id
uname -a
history
clear
net summary
net help
drivers
user
fscan
open terminal
open files
open system
open browser
open modules
open settings
close
restore
reboot
shutdown
exit
```

Somali aliases:

```text
caawi       # help
nadiifi     # clear
xogta       # version
furan       # open/start menu
furan files
xir          # close
dibubilow    # reboot
shaqo        # modules
isku-xir     # net summary
```

## Qaybta qoraalka iyo programming-ka

`write` waa command-ka hadda jira ee file lagu qoro. Tusaale:

```text
mkdir /home/root/src
write /home/root/src/hello.c #include <stdint.h>\nint main(void) { return 0; }
cat /home/root/src/hello.c
```

Xaddidaad muhiim ah: `write` wuxuu kaydiyaa qoraal, laakiin FadalOS weli ma laha native C compiler, assembler, linker, editor buuxa ama process loader gudaha guest-ka. Sidaas darteed `hello.c` waa source file la kaydiyey oo keliya; lama sheeganayo inuu guest-ka ku compile-gareyn karo.

Qorshaha programming workspace-ka ee native-ka ah waa:

```text
/home/root/src       # source files
/home/root/bin       # native FadalOS programs marka loader-ku diyaar noqdo
/home/root/include   # headers
/home/root/build     # build artifacts
/home/root/downloads # files laga soo dejiyey
```

## Security iyo cracking: xadka saxda ah

FadalOS waxaa lagu dari karaa security-audit tools loogu talagalay nidaamka aad leedahay ama aad fasax u haysato, sida inventory, checksum, certificate inspection, packet counters iyo bounded port/service checks. Lama darinayo password cracking, credential theft, exploit automation, Wi-Fi key cracking, malware ama gelitaan aan la oggolayn.

Commands-ka ammaan ah ee qorshaysan:

```text
fscan                     # audit summary-ka hadda jira
fscan help                # sharaxaad audit modules ah marka la daro
fscan files PATH          # file inventory iyo metadata, read-only
fscan sha256 FILE         # checksum file-ka
fscan cert FILE           # X.509 outer shape/signature-algorithm inspection
fscan net                 # interfaces, DHCP, routes iyo HTTP counters
fscan ports HOST          # bounded, authorized TCP probe oo xadidan
```

Kuwani ma aha cracking commands. `fscan ports` waa in lagu xaddidaa loopback ama host si cad loo oggolaaday, rate limit iyo timeout leh. Passwords ama private keys lama akhriyo, lama kaydiyo, lamana isku dayo.

## Certificate verification status

P2.47 wuxuu leeyahay bounded ASN.1 DER/X.509 outer-shape validation. P2.48 commit-ka `aa8a35c` wuxuu leeyahay RSA-2048 PKCS#1 v1.5/SHA-256 public-key verification oo leh OpenSSL test vector iyo UEFI freestanding build.

Weli lama sheeganayo:

```text
HTTPS/TLS handshake buuxa
certificate-chain validation buuxa
hostname/SAN validation
expiry/EKU/revocation checks
ECDSA P-256 verification production-ready
```

ECDSA P-256 waa in lagu daro oo keliya marka host vectors, malformed-key tests, range checks, on-curve checks iyo freestanding payload build dhammaantood gudbaan.

## Build commands-ka developer-ka

```bash
cd /home/ubuntu/Fadal-watch-repo-git
make -C kernel/uefi test-rsa2048
make -C kernel/uefi test-tls-foundation
make -C kernel/uefi test-x509-der
make -C kernel/uefi check payload EFI_ROOT="$PWD/.toolchains/gnu-efi-amd64"
git diff --check
```

Build-kan wuxuu dhisayaa FadalOS UEFI/x86_64 payload, ma aha Linux guest ama Ubuntu runtime.

## QEMU launcher: NAT internet configuration

Host-ka Linux x86_64 waxaad FadalOS ku kicin kartaa launcher-kan:

```bash
cd /home/ubuntu/Fadal-watch-repo-git
chmod +x scripts/run-fadalos-qemu.sh
scripts/run-fadalos-qemu.sh
```

Launcher-ku wuxuu isticmaalaa:

```text
UEFI/OVMF
2 GB RAM
2 virtual CPUs
e1000 network adapter
QEMU user-mode NAT
restrict=off
DNS proxy 10.0.2.3
```

Waxaad beddeli kartaa image-ka ama RAM-ka:

```bash
FADAL_IMAGE=/path/to/fadal-laptop.img FADAL_MEMORY=4096 \
  scripts/run-fadalos-qemu.sh
```

Gudaha FadalOS tijaabi:

```text
net summary
download http://10.0.2.100/fixture.txt test.txt
cat /home/root/test.txt
```

QEMU NAT iyo DHCP waa la dejiyey, laakiin launcher-ku kaligiis ma hirgelinayo DNS/TLS gudaha FadalOS. Numeric-IP HTTP ayaa ah transport-ka hadda la xaqiijiyey; hostname DNS iyo HTTPS/TLS wali waxay u baahan yihiin native implementation iyo tests gaar ah.
