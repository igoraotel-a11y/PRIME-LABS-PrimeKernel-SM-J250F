# Fuel-gauge source release

Tag: fuel-gauge-20261220

This source release targets SM-J250F / j2y18lte on the working Android 13 baseline. It includes the SM5703 fuel-gauge debug sweep removal, SukiSU Nova and the Linux 3.18 ARMv7 compatibility work. HZ remains 500.

The archived reference boot image has SHA-256 `32a413bc74973b0109149239015392ad481b6854c2f0dd82b464ca9abacf4f5b`. The image is not distributed here. The user reported that the Fuel-gauge candidate booted. The installed boot partition was not independently hashed, so its exact identity remains unverified.

The rebuilt raw kernel matched the archived Fuel-gauge kernel exactly. The configuration, exported symbol CRCs, archived module CRCs and boot DT entries passed offline checks. Build and compatibility verification are described in [VALIDATION.md](VALIDATION.md). Keep a verified device-specific boot backup before any manual test. Hardware operation and security enforcement require testing on the device.
