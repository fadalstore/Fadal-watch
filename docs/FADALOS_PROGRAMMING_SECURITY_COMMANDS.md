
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
