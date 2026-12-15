# Xirmada UTM ee FadalOS Phase 2.49

P2.49 waa release versioned oo cusub oo ka kooban FadalOS UEFI x86_64 iyo BIOS freestanding profiles. Release-kan wuxuu ku darayaa TLS 1.2 SHA-256 PRF foundation iyo tijaabooyinkiisa; HTTPS handshake buuxa wali lama sheeganayo.

## Waxa ku jira

- `FadalWatch-UEFI.utm`: desktop-ka Fadal64, Terminal, Files, System, Browser iyo UEFI networking.
- `FadalWatch-BIOS.utm`: BIOS freestanding profile-ka.
- `UPDATE-FADALOS.md`: tilmaamaha update-ka host-ka.
- `scripts/update-fadalwatch.sh`: updater fail-closed ah oo ku jira source tree-ga package-ka.
- `SHA256SUMS`: checksums-ka labada disk image.

## Updater-ka iyo dependencies

Updater-ku wuxuu ku shaqeeyaa host-ka, ma aha Linux/Ubuntu userspace guest gudaha FadalOS. `--check` wuxuu hubiyaa source branch-ka iyo lockfile-ka dependencies. `--apply` wuxuu u baahan yahay working tree nadiif ah, wuxuu sameeyaa fast-forward keliya, wuxuu adeegsadaa `pnpm install --frozen-lockfile` haddii lockfile jiro, kadibna dib ayuu u dhisaa BIOS iyo UEFI images.

Updater-ku ma fuliyo binary aan la hubin, mana beddelo guest libraries si qarsoodi ah. FadalOS wali waa operating system freestanding ah oo madax-bannaan.

```sh
sha256sum -c SHA256SUMS
./scripts/update-fadalwatch.sh --check
# Marka aad rabto update muuqda oo la xaqiijin karo:
./scripts/update-fadalwatch.sh --apply
```

## Xadka networking-ka

DHCP IPv4, UEFI SNP/HTTP capability iyo numeric-IP plaintext HTTP fixture ayaa la sii hayaa. TLS 1.2 PRF foundation waa la tijaabiyey, laakiin AES-GCM record layer, ECDHE handshake, certificate-chain validation, SAN/hostname validation iyo HTTPS GET wali lama xaqiijin release-kan. Sidaas darteed Internet buuxa lama sheeganayo.

`FadalOS-Phase2.49-UTM-iOS.zip.sha256` wuxuu hubiyaa archive-ka oo dhan. Releases-kii hore lama overwrite-gareyn.
