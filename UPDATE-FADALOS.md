# FadalOS update

FadalOS waa freestanding OS; packages-ka iyo dependency refresh-ku waxay ku shaqeeyaan host-ka, ma aha guest Linux userspace.

1. Extract the UTM archive and keep the source checkout on the host.
2. Verify the archive first:

```sh
sha256sum -c SHA256SUMS
```

3. Check available source/dependency updates without changing files:

```sh
./scripts-update-fadalwatch.sh --check
```

4. Apply only a fast-forward update and rebuild verified BIOS/UEFI images:

```sh
./scripts-update-fadalwatch.sh --apply
```

The updater refuses a dirty checkout, uses the lockfile when installing host dependencies, and fails if the rebuild does not produce both freestanding images. It does not silently replace a running guest kernel or download unverified guest libraries. Review the rebuild output and run the QEMU/UTM tests before distributing a new image.
