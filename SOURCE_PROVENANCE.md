# Source provenance

## Pinned upstreams

| Component | Repository | Revision |
| --- | --- | --- |
| Samsung kernel base | https://github.com/msm8917-dev/android_kernel_samsung_msm8917 | `0d3437ccd9e8e5125756d16f0bb23f0535b27815` |
| SukiSU Nova kernel framework | https://github.com/SukiSU-Nova/SukiSU-Nova | `4bec532dd447e2852aa8932afa768255350c103a` on builtin |
| SukiSU Nova manager reference | https://github.com/SukiSU-Nova/SukiSU-Nova | `c60f21b9e00e35e898f8d21e0612465b76b9beec`, v3.0.0 |
| ARM GCC 4.9 | https://github.com/LineageOS/android_prebuilts_gcc_linux-x86_arm_arm-linux-androideabi-4.9 | `111258a10e017f067b27e6cfcea7619d753f3309` |

The compiler identifies itself as real-arm-linux-androideabi-gcc 4.9.x 20150123 prerelease. The toolchain is downloaded separately and is not included in this repository.

## Integration

The source contains the changes recorded in `prime/patches`, applied in numeric order to the pinned Samsung base. The series imports Nova, ports it to ARMv7 / Linux 3.18, integrates the Enforcing policy handling, bounds the module-management buffer and removes the temporary fuel-gauge debug sweep. The patches are provided for review and provenance. They are already applied to the source. The unused precompiled ARM64 preinit runner header was removed from the import patch and source. ARM32 builds disable preinit through KSU_NO_PREINIT. The runner source remains available under drivers/kernelsu/preinit/common/runner.

The included full configuration is `arch/arm/configs/prime_j2y18lte_defconfig`. An empty `.scmversion` keeps the kernel release string independent of the hosting repository's Git commit. The build timestamp is pinned to the original build value for reproducibility.

## Exclusions

Precompiled host tools, vendor WLAN configuration and calibration data, unrelated device firmware, prepacked security rules, generated documentation binaries and the optional external qcdtc submodule are excluded. The latter was referenced by the base tree at `330fb14494f11fbe196b4f87323ebc3a7dbf5b5d` from https://github.com/Alberto97/platform_vendor_qcom-opensource_dtbtool. The documented zImage, modules and dtbs targets do not require it. Obtain device-specific files from a source you are authorized to use.

The public Android development certificate `verity_dev_keys.der.x509` is retained because the kernel includes root-level X.509 certificates in its trusted keyring. Its SHA-256 fingerprint is `8ad127abae8285b582ea36745f220ab8fe397ffb3b068df19ca22d122c7b3b86`. It matches the [AOSP kernel/msm certificate](https://android.googlesource.com/kernel/msm/+/26a2aa5d8e18a3685b393fd3f72c5934a649356b/verity_dev_keys.der.x509). No private key is included. This is a development certificate and production deployments should review their trust configuration.

Original copyright and license notices remain in the corresponding source files. The root kernel license is in `COPYING` and individual files can carry additional terms.

The unsanitized import patch SHA-256 was b810b1339e6fa0c5fe696744bc6e1a7ac3a3d7b619524218184e40e85b3be51a. The published import omits only the generated ARM64 runner header.

An unused upstream Makefile.bak was excluded as a backup file.
