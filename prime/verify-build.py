#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-2.0-only
"""Compare a clean build with the archived Fuel-gauge reference hashes."""
import argparse
import hashlib
import json
from pathlib import Path
import struct
import sys

def sha(data):
    return hashlib.sha256(data).hexdigest()

def normalize_build_id(data):
    note = struct.pack("<III", 4, 20, 3) + b"GNU\0"
    if data.count(note) != 1:
        raise ValueError("Expected exactly one GNU build ID note")
    offset = data.index(note) + len(note)
    return data[:offset] + bytes(20) + data[offset + 20:]

def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("output", type=Path)
    args = parser.parse_args()
    ref = json.loads((Path(__file__).parent / "reference.json").read_text())
    out = args.output
    checks = {
        "config": (sha((out / ".config").read_bytes()), ref["config_sha256"]),
        "kernel after build ID normalization": (
            sha(normalize_build_id((out / "arch/arm/boot/Image").read_bytes())),
            ref["normalized_image_sha256"],
        ),
        "module symbol versions": (
            sha((out / "Module.symvers").read_bytes()), ref["module_symvers_sha256"]
        ),
    }
    dtroot = out / "arch/arm/boot/dts"
    actual = {str(p.relative_to(dtroot)): sha(p.read_bytes()) for p in dtroot.rglob("*.dtb")}
    checks["device trees"] = (actual, ref["dtbs"])
    failed = False
    for name, (actual_value, expected) in checks.items():
        ok = actual_value == expected
        print(("PASS " if ok else "FAIL ") + name)
        failed |= not ok
    if failed:
        print("Build differs from the reference. Review source paths, toolchain and configuration.", file=sys.stderr)
        return 1
    print("All recorded build comparisons passed.")
    return 0

if __name__ == "__main__":
    sys.exit(main())
