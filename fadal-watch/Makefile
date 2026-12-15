ROOT := ..

.PHONY: help bios uefi test package
help:
	@echo "fadal-watch Linux-style source tree"
	@echo "make bios    - build the freestanding BIOS image"
	@echo "make uefi    - build the UEFI payload (toolchain required)"
	@echo "make test    - run crypto regression tests"
	@echo "make package - show the versioned UTM package command"

bios:
	$(MAKE) -C $(ROOT)/kernel all CC=$${FADAL_CC:-x86_64-linux-gnu-gcc} AS=$${FADAL_AS:-x86_64-linux-gnu-as} LD=$${FADAL_LD:-x86_64-linux-gnu-ld} OBJCOPY=$${FADAL_OBJCOPY:-x86_64-linux-gnu-objcopy}

uefi:
	$(MAKE) -C $(ROOT)/kernel/uefi EFI_ROOT=$${EFI_ROOT:-$(ROOT)/.toolchains/gnu-efi-amd64} payload

test:
	$(MAKE) -C $(ROOT)/kernel/uefi test-tls-foundation test-tls12 test-x509-der test-rsa2048

package:
	@echo "Use ../scripts/package-phase2.49-utm.sh after both images pass tests."
