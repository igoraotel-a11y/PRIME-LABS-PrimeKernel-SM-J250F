#!/usr/bin/env bash
set -Eeuo pipefail
root=$(cd -- "$(dirname -- "$0")/.." && pwd -P)
out=$(realpath -m "${1:?Usage: bash prime/build.sh NEW_OUTPUT_DIRECTORY}")
[[ ! -e "$out" || ( -d "$out" && -z $(ls -A "$out") ) ]] || { echo "Output directory must be new or empty" >&2; exit 2; }
export ARCH=arm SUBARCH=arm
export CROSS_COMPILE="${CROSS_COMPILE:-arm-linux-androideabi-}"
command -v "${CROSS_COMPILE}gcc" >/dev/null
export HOSTCFLAGS="${HOSTCFLAGS:--O2 -fcommon}"
export KBUILD_BUILD_USER=prime KBUILD_BUILD_HOST=prime-kernel KBUILD_BUILD_VERSION=1
export KBUILD_BUILD_TIMESTAMP='Thu Dec 19 00:00:00 UTC 2026'
mkdir -p "$out"
cp "$root/arch/arm/configs/prime_j2y18lte_defconfig" "$out/.config"
make -C "$root" O="$out" olddefconfig
cmp "$root/arch/arm/configs/prime_j2y18lte_defconfig" "$out/.config"
for flag in CONFIG_ARM=y CONFIG_HZ=500 CONFIG_MODVERSIONS=y CONFIG_KSU=y CONFIG_SECURITY_SELINUX=y CONFIG_THERMAL=y; do
  grep -qx "$flag" "$out/.config" || { echo "Missing $flag" >&2; exit 3; }
done
make -C "$root" O="$out" -j"${JOBS:-4}" zImage modules dtbs
