#!/usr/bin/env python3
"""Read-only check of a NodeMCU full-flash backup (no device access).

Usage:
    python check_backup.py backup_A.bin [backup_B.bin]

Checks:
  1. size is exactly 4 MiB (4194304 bytes)
  2. if two reads are given, they are byte-identical (stable serial read)
  3. the application image at 0x0 starts with the ESP8266 image magic 0xE9
  4. the LittleFS region of env:nodemcu (eagle.flash.4m1m.ld: 0x300000..0x3FA000,
     block 8192, page 256) unpacks with mklittlefs and contains config.json

A failure of check 4 means the field unit's filesystem is NOT at the offset/format
expected by the new firmware; its first boot would auto-format LittleFS and erase
the stored configuration. Do not flash in that case.
"""
import hashlib
import os
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

FLASH_SIZE = 0x400000
FS_START, FS_END = 0x300000, 0x3FA000
FS_BLOCK, FS_PAGE = 8192, 256
MKLITTLEFS = Path(os.environ.get("USERPROFILE", "~")).expanduser() / ".platformio/packages/tool-mklittlefs/mklittlefs.exe"


def sha256(data):
    return hashlib.sha256(data).hexdigest()


def main(argv):
    if len(argv) < 2:
        print(__doc__)
        return 2
    a = Path(argv[1]).read_bytes()
    ok = True
    print(f"backup A: {argv[1]}  {len(a)} bytes  sha256 {sha256(a)}")
    if len(a) != FLASH_SIZE:
        print(f"FAIL size: expected {FLASH_SIZE} bytes (4 MiB) - check flash_id / read_flash length")
        ok = False
    if len(argv) > 2:
        b = Path(argv[2]).read_bytes()
        same = a == b
        print(f"backup B: {argv[2]}  sha256 {sha256(b)}  -> {'IDENTICAL' if same else 'DIFFERENT'}")
        ok &= same
    magic_ok = len(a) > 0 and a[0] == 0xE9
    print(f"image magic at 0x0: 0x{a[0]:02X} -> {'OK' if magic_ok else 'FAIL'}")
    ok &= magic_ok
    fs = a[FS_START:FS_END]
    if not MKLITTLEFS.exists():
        print(f"FAIL mklittlefs not found at {MKLITTLEFS}")
        return 1
    tmp = Path(tempfile.mkdtemp(prefix="fscheck_"))
    try:
        img = tmp / "fs.bin"
        img.write_bytes(fs)
        out = tmp / "unpacked"
        # mklittlefs prefixes "./" to the destination: use relative paths inside tmp
        r = subprocess.run([str(MKLITTLEFS), "-u", "unpacked", "-b", str(FS_BLOCK), "-p", str(FS_PAGE),
                            "-s", str(FS_END - FS_START), "fs.bin"], capture_output=True, text=True, cwd=str(tmp))
        files = sorted(str(p.relative_to(out)).replace("\\", "/") for p in out.rglob("*") if p.is_file()) if out.exists() else []
        print(f"LittleFS unpack rc={r.returncode}, {len(files)} files")
        for f in files:
            print("   ", f)
        has_cfg = "config.json" in files
        print(f"config.json present: {'YES' if has_cfg else 'NO'}")
        ok &= r.returncode == 0 and has_cfg
    finally:
        shutil.rmtree(tmp, ignore_errors=True)
    print("RESULT:", "PASS - filesystem layout compatible with env:nodemcu" if ok else "FAIL - DO NOT FLASH")
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv))
