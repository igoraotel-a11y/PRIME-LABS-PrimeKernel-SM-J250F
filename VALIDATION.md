# Validation

## Build and source

The pinned source and published patch series were reconstructed from the Samsung base. The comparison found no unexpected source differences. The unused generated ARM64 preinit header, proprietary or unverified-rights files, precompiled tools, documentation binaries and an upstream backup were excluded as documented in [SOURCE_PROVENANCE.md](SOURCE_PROVENANCE.md).

The ARMv7 zImage, modules and DTBs were built using the pinned LineageOS ARM GCC 4.9 toolchain and the included configuration. The release string was 3.18.120-PrimeKernel and CONFIG_HZ remained 500. The complete configuration matched the archived configuration.

## Offline comparisons

- Raw Image SHA-256: 89801c02dbd814dba0d4829afadc42c9f918880f08b2adf29a21f0f7945cee50
- The rebuilt raw Image exactly matched the kernel extracted from the archived Fuel-gauge boot image.
- All 8,972 exported symbol CRCs matched the archived build.
- The 20 archived modules passed the symbol-version and vermagic-suffix checks across 531 CRC entries.
- All 15 device-tree entries in the archived boot image matched rebuilt DTBs.
- The archived boot image SHA-256 was 32a413bc74973b0109149239015392ad481b6854c2f0dd82b464ca9abacf4f5b. Its ramdisk, command line and boot DT data were retained from the working reference during the original packaging.

The reference image and vendor modules are not included. The user reported that the Fuel-gauge candidate booted. The installed boot partition was not independently hashed, and no new on-device test was performed during this source release.

## Reproduction limits

Legacy Kbuild embeds absolute paths. The verified build used a private mount namespace with the source at /root/prime-nova-independent-20261219/integration and output at /root/prime-nova-stability-20261219/out. The toolchain was at /root/prime-nova-independent-20261219/toolchain. Use a disposable Linux environment if reproducing those paths. Other paths or compiler versions can change the raw hash.

Run `python3 prime/verify-build.py /path/to/build-output` after building to compare the recorded configuration, kernel after build-ID normalization, symbol versions and DTBs. Device testing remains necessary for boot, root, security enforcement, charging, sleep and hardware compatibility.
