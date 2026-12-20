# PRIME LABS PrimeKernel

PrimeKernel is an Android Linux 3.18.120 kernel source release for the Samsung Galaxy J2 SM-J250F (j2y18lte). This release is based on the working Android 13 GSI configuration and includes the SukiSU Nova integration and the SM5703 fuel-gauge debug cleanup.

## Scope

- ARMv7, 32-bit, with CONFIG_HZ=500 and module versioning enabled.
- Kernel release string: 3.18.120-PrimeKernel.
- SELinux support and thermal protection are retained. The Android userspace policy and boot arguments also determine enforcement.
- The fuel-gauge change removes a temporary register dump and its unbounded formatting. It leaves the normal fuel-gauge calculation and error handling in place.

This repository contains source code only. It does not include a boot image, ROM, vendor binaries, firmware or user data. A compatible boot image also needs the correct device ramdisk and device tree data. Do not install builds intended for another device.

## Build

Use a Linux or WSL environment with GNU make, a host C/C++ compiler, Python 3, Git, bc, bison, flex and the ARM GCC 4.9 toolchain listed in [SOURCE_PROVENANCE.md](SOURCE_PROVENANCE.md).

Clone the toolchain at the pinned revision outside this tree. Its GCC and G++ launchers may require changing their Python shebang from Python 2 to Python 3 on modern hosts. Follow the toolchain's own license terms.

~~~bash
git clone https://github.com/LineageOS/android_prebuilts_gcc_linux-x86_arm_arm-linux-androideabi-4.9.git /path/to/arm-gcc
git -C /path/to/arm-gcc checkout --detach 111258a10e017f067b27e6cfcea7619d753f3309
export CROSS_COMPILE=/path/to/arm-gcc/bin/arm-linux-androideabi-
bash prime/build.sh /path/to/new-build-output
~~~

The script uses the included full device configuration and builds zImage, modules and DTBs into a new output directory. After building, run `python3 prime/verify-build.py /path/to/new-build-output` to compare the configuration, normalized kernel, exported symbols and device trees with the archived reference. The comparison can fail when the compiler or embedded build paths differ.

Review the build log and configuration before using any output. See [RELEASE_NOTES.md](RELEASE_NOTES.md) for validation limits and [CHANGELOG.md](CHANGELOG.md) for changes.

## Safety and compatibility

Use a verified backup of the device's working boot partition for recovery. The source does not establish compatibility with every SM-J250F ROM, vendor image or module set. Compare module symbol versions, vermagic, device trees, the boot header and ramdisk against the intended working image before any manual installation. Never flash modem, EFS or calibration partitions as part of a kernel test.

## Credits and licensing

The Linux kernel and Samsung/Qualcomm device work retain their original authors and notices. This tree incorporates work from [msm8917-dev](https://github.com/msm8917-dev/android_kernel_samsung_msm8917) and [SukiSU Nova](https://github.com/SukiSU-Nova/SukiSU-Nova). See [COPYING](COPYING), the individual file notices and [drivers/kernelsu/LICENSE](drivers/kernelsu/LICENSE). Provenance and excluded upstream files are documented in [SOURCE_PROVENANCE.md](SOURCE_PROVENANCE.md).
