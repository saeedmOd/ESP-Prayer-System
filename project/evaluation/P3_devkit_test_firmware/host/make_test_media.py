#!/usr/bin/env python3
"""Create corrupt and truncated copies of a test MP3 for the decoder robustness tests.

    python make_test_media.py source.mp3 --outdir ../sdcard_image

Writes test.mp3 (copy), corrupt.mp3 (random byte damage after the first 64 KB, fixed seed)
and truncated.mp3 (first 60 % of the file). Use only audio you have the right to copy.
"""
import argparse
import random
import shutil
from pathlib import Path


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("source")
    parser.add_argument("--outdir", required=True)
    parser.add_argument("--damage-percent", type=float, default=2.0)
    args = parser.parse_args()

    outdir = Path(args.outdir)
    outdir.mkdir(parents=True, exist_ok=True)
    data = bytearray(Path(args.source).read_bytes())
    shutil.copyfile(args.source, outdir / "test.mp3")

    rng = random.Random(20261205)
    corrupt = bytearray(data)
    start = min(64 * 1024, len(corrupt) // 4)
    for _ in range(int((len(corrupt) - start) * args.damage_percent / 100)):
        corrupt[rng.randrange(start, len(corrupt))] = rng.randrange(256)
    (outdir / "corrupt.mp3").write_bytes(corrupt)
    (outdir / "truncated.mp3").write_bytes(data[: int(len(data) * 0.6)])
    print(f"wrote test.mp3, corrupt.mp3, truncated.mp3 to {outdir}")


if __name__ == "__main__":
    main()
