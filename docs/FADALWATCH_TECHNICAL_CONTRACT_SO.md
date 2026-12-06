# Fadal-watch Technical Contract — xeerka dhismaha

## Ujeeddo

Fadal-watch waxaa loo dhisayaa operating system freestanding ah oo leh kernel, drivers, protocol stacks, storage, applications iyo desktop u gaar ah. Linux, Ubuntu iyo Debian waxay noqon karaan oo keliya qalab host ah oo lagu compile-gareeyo ama lagu tijaabiyo; ma noqonayaan guest kernel, guest runtime ama dependency ay FadalOS ku boot-garayso.

Himilada fog waa in FadalOS uu si nidaamsan u taageero computers, network cards, radios, telephone/modem hardware, simulation cards, tower equipment iyo satellite modems marka hardware-ka iyo protocol-ka loo hayo. “La taageeray” waxaa la oran karaa oo keliya marka driver, protocol implementation, permission boundary iyo hardware/QEMU evidence la hayo.

## Xeerarka aan la jebin karin

1. **BIOS iyo UEFI waa laba runtime.** BIOS waa 32-bit freestanding path; UEFI waa x86-64 firmware-native path. Lama wadaago C globals, syscall implementation ama host fallback. Isbeddel ku dhaca midkood waa inuu leeyahay build iyo boot test u gaar ah.
2. **Kernel-ku waa freestanding.** Kernel source-ku ma isticmaalo libc, Linux headers, Ubuntu APIs, host sockets ama host process. `make -C kernel independence` iyo validator-ku waa contract.
3. **Capability ayaa ka horreysa sheegashada.** Qalab kasta wuxuu leeyahay descriptor muujinaya bus, vendor/device identity, driver state, protocol state iyo xuduudaha awoodda. Device aan la helin wuxuu noqdaa `absent` ama `unsupported`; lama sheegan karo inuu shaqaynayo.
4. **Driver-ku ma aha application.** Driver-ku wuxuu maamulaa hardware registers, DMA, interrupts iyo bounded buffers. Protocol stack-ku wuxuu ka sarreeyaa driver-ka. Application-ku wuxuu adeegsadaa capability API, mana taabto registers-ka si toos ah.
5. **Fail closed.** Buffer kasta, parser kasta, syscall kasta iyo device command kasta wuxuu leeyahay length limit, timeout ama bounded poll. Khaladku waa inuu soo celiyaa status la fahmi karo, ee uusan isku dayin inuu qiyaaso guul.
6. **Runtime integrity.** System code-ka release-ka ah waa read-only marka protection-ku shaqaynayo. Package manifest-ku wuxuu leeyahay canonical form, hash, version, entry iyo policy. Release artifacts waxay leeyihiin checksum iyo signed provenance; verifier-ka hadda jira waa bootstrap trust envelope, mana aha in loogu yeero public-key cryptography ilaa key algorithm dhab ah la hirgeliyo.
7. **Wax ka beddelid la’aan waxaa loola jeedaa policy la xaqiijin karo.** Lama ballanqaadi karo in qof awood u leh hardware-ka ama GitHub uusan waligiis wax ka beddeli karin source. Waxa la hirgelin karaa waa protected branch, reviewed commits, signed release manifests, reproducible builds, read-only system mappings, package allow-list iyo audit log.
8. **Hardware evidence waa qayb ka mid ah feature-ka.** Feature-ku wuxuu dhammaadaa marka uu leeyahay self-test, QEMU/UTM test ama hardware lab result, serial/framebuffer trace iyo documented limitation.

## Capability model-ka la dhisayo

Capability descriptor-ku wuxuu yeelan doonaa qaab bounded ah oo u eg:

```text
capability_id
class          = cpu | storage | net | radio | phone | tower | satellite | display | sim
bus            = pci | mmio | ioport | firmware | virtual
vendor/device
state          = absent | detected | initialized | degraded | ready
permissions    = read | write | configure | transmit | receive | admin
protocols      = ethernet | arp | ipv4 | tcp | http | at | ppp | sip | satcom ...
evidence_id
```

Registry-gu wuxuu kala saarayaa:

- **detected:** PCI/firmware/device identity waa la helay.
- **initialized:** registers, DMA, IRQ iyo reset path waa la xaqiijiyey.
- **ready:** protocol self-test iyo bounded I/O ayaa gudbay.
- **degraded/unsupported:** hardware ama protocol qayb ka mid ah ayaa maqan.

Marka hore registry-ga waxaa lagu dabaqayaa RTL8139, ATA, GOP, PS/2, CPUID/SMP iyo EFI HTTP capability-yada jira. Kadib waxaa lagu dari karaa PCI generic enumeration, serial/USB boundary iyo radio/telephone class descriptors.

## Hardware iyo protocol roadmap

### A. Kernel foundation

- Ilaali BIOS syscall numbers iyo FDL64 header contracts.
- Dhis common status/error vocabulary oo BIOS iyo UEFI mid walba si gaar ah u hirgeliyo.
- Adkee memory ownership, DMA buffer alignment, timeout iyo interrupt lifecycle.
- Ku dar trace record leh `capability_id`, operation, result, bytes iyo evidence tag.

### B. Computer iyo storage

- PCI enumeration oo read-only ah.
- Device registry iyo driver binding table.
- ATA/FAT/VFS ka sii qaad persistent storage, kadib block-device abstraction.
- U samee applications sandboxed file capabilities: `home`, `download`, `system`, `root` iyo device nodes oo policy leh.

### C. Network iyo Internet

- RTL8139 foundation-ka jira sii kala saar Ethernet, ARP, IPv4, UDP/TCP.
- Dhis DNS bounded client, kadib TLS/certificate verification oo keliya marka entropy, clock policy, root store iyo rejection tests diyaar yihiin.
- Browser-ku wuxuu muujinayaa capability status; HTTP fixture success looma baddalo “Internet buuxa”.

### D. Simulation cards iyo tool APIs

- Samee `sim-card` class oo leh virtual device identity, deterministic clock, input/output ring iyo replay log.
- Simulation-ku wuxuu geli karaa QEMU test environment ama native FadalOS app sandbox; ma beddelayo hardware evidence.
- Tool kasta wuxuu lahaanayaa package manifest, version, required capabilities, resource limits iyo audit events.

### E. Telephone iyo radio

- Telephone/modem: marka hore serial transport iyo AT command parser bounded ah; kadib PPP/voice signaling iyadoo hardware iyo legal/regulatory constraints la caddeeyo.
- Radio: device class, frequency/configuration permission, receive-only default iyo explicit transmit authorization. Software-ku ma dhaafi karo xuduudaha hardware iyo sharciga.
- Tower equipment: management protocols, telemetry, alarms iyo configuration read/write capabilities waa in la kala saaraa; default-ku waa read-only monitoring.

### F. Satellite

- Satellite support wuxuu ka bilaabmaa modem/terminal capability, link status, framing iyo telemetry; lama sheeganayo “satellite access” modem/radio iyo protocol evidence la’aan.
- Ku dar timeouts, frame validation, replay protection, key storage boundary iyo transmit authorization.

## Protection iyo release policy

- Source changes: reviewed commit, contract checks, BIOS/UEFI build checks iyo no-overwrite versioned artifacts.
- Package changes: canonical manifest, hash, signer identity, version, dependency list iyo rollback rule.
- Release changes: new filename iyo sidecar checksum; P2.24, P2.30, P2.32 iyo archives kale oo frozen ah lama taaban.
- Runtime changes: read-only mappings, CR0.WP/NX policy halka path-ku taageero, fail-closed fault recovery iyo explicit capability permissions.
- Evidence: command, image hash, serial/framebuffer output, packet capture haddii network feature yahay.

## Milestone-ka xiga

**P2.38 Capability Registry foundation** ayaa ah tallaabada xigta ee code-ka: descriptor-ka bounded, state transitions `detected → initialized → ready`, read-only enumeration API, self-test records iyo BIOS/UEFI documentation kala gaar ah. Lama bilaabayo satellite/tower transmit code ilaa registry, permissions, audit trace iyo simulator boundary ay shaqeeyaan.

Tani waxay Fadal-watch siinaysaa saldhig ay mustaqbalka ugu kordhin karto computers, cards, radios, telephone, towers iyo satellite protocols si la cabbiri karo, iyadoo aan Linux/Ubuntu/Debian lagu dhex darin guest-ka ama aan la samayn claims aan evidence lahayn.
