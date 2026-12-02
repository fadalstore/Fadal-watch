# FadalOS P2.26 — BIOS Shell Namespace Foundation

## Ujeeddo

P2.26 wuxuu ku darayaa aasaaska navigation-ka namespace-ka FadalOS ee BIOS FSH shell-ka. Tani waa stateful shell navigation foundation; ma aha weli hierarchical FAT12 directory persistence.

## Waxa la hirgeliyey

- `pwd` wuxuu soo bandhigayaa cwd-ga shell-ka.
- `cd /`, `cd root`, `cd ..`, `cd home`, `cd download`, iyo `cd system` waxay beddelaan cwd state-ka FSH.
- Shell-ku wuxuu ka bilaabmaa `/home`.
- `ls` wuxuu weli isticmaalaa VFS root enumeration-ka hadda jira, si FAT12/VFS behavior-kii hore loo ilaaliyo.
- BIOS iyo UEFI paths weli waa implementations kala madax-bannaan.
- FSH probe slot-ka lama dhaqaajin: `.fsh_probe` wuxuu weli ku yaal `0x00200f00`, waxaana la ilaaliyey one-page user-code mapping boundary.
- Startup syscall probes-ka `stat` iyo `seek` waxaa loo hayey qaab kooban si BIOS regression contract-ku u sii shaqeeyo.

Si fixed slot-ka loo ilaaliyo, stat/seek startup probes-ka waxaa loo yareeyey dispatch probes; `stat KERNEL.TXT` shell helper-kii hore wuxuu dib ugu soo laaban doonaa marka path-aware filesystem phase-ku yimaado. Kernel-level stat iyo seek syscalls weli way jiraan, smoke checks-kuna way xaqiijiyeen dispatch-kooda.

## Xaddidaad cad

P2.26 ma sheeganayo in BIOS FAT12 uu hadda leeyahay persistent directories buuxa. Cwd-gu waa shell state oo ku kooban namespace labels-ka kore; path lookup-ka FAT12 weli wuxuu ku tiirsan yahay flat/root-oriented backend-ka jira. Hirgelinta xigta waxay noqon doontaa directory records, parent/child lookup, persistent mounts, iyo path-aware `ls/open/stat`.

## Verification

- `make -C kernel check` — passed.
- `make -C kernel/uefi check` — passed.
- `git diff --check` — passed.
- BIOS image size: `53049/61440` bytes.
- Fixed FSH probe-slot assertion — passed without moving or relaxing the slot.

P2.26 ma abuuro UTM ZIP cusub. UTM archives-kii hore waa la ilaaliyey.
