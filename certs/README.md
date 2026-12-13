# FadalOS CA trust-store

`mozilla-cacert-2026-12-03.pem` waa Mozilla public CA root bundle oo la soo geliyey FadalOS si uu u noqdo trust-store artifact loogu talagalay native TLS certificate validation mustaqbalka.

- Source metadata: Mozilla CA bundle, 3 December 2026
- PEM certificate blocks: 113
- SHA-256: `e356a5219f234da64b8589947e3a6f1ed9fc0906358c8d354d804bf3c0ff2f12`
- License notice: Mozilla Public License 2.0, sida ku jirta bundle-ka

Build-ka UEFI wuxuu bundle-kan ku daraa ESP-ga sida `EFI/FADAL/CACERT.PEM`. FadalOS weli ma laha native TLS handshake ama certificate-validation implementation; sidaas darteed ku darista trust store-ku kaligeed ma dhaqaajiso HTTPS/TLS.
