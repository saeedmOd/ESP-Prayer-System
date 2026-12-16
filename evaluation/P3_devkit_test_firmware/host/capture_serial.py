#!/usr/bin/env python3
"""Capture the evaluation firmware's serial output to a log file (host side, P3 evaluation).

Each line is prefixed with the host time in ISO format and a tab. Commands typed on the
console are not supported here; use the web endpoint /cmd or a terminal program for faults.

    python capture_serial.py --port COM9 --out ../logs/c3_run1.log --duration 7200
Requires pyserial (already present in the PlatformIO Python environment).
"""
import argparse
import datetime as dt
import sys
import time

import serial


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--port", required=True)
    parser.add_argument("--baud", type=int, default=115200)
    parser.add_argument("--out", required=True)
    parser.add_argument("--duration", type=int, default=0, help="seconds; 0 = until Ctrl+C")
    args = parser.parse_args()

    deadline = time.time() + args.duration if args.duration else None
    with serial.Serial(args.port, args.baud, timeout=1) as port, open(args.out, "a", encoding="utf-8") as log:
        print(f"capturing {args.port} -> {args.out}")
        while deadline is None or time.time() < deadline:
            raw = port.readline()
            if not raw:
                continue
            line = raw.decode("utf-8", errors="replace").rstrip("\r\n")
            log.write(f"{dt.datetime.now().isoformat(timespec='milliseconds')}\t{line}\n")
            if line.startswith(("E,", "R,")):
                print(line)
            log.flush()
    return 0


if __name__ == "__main__":
    sys.exit(main())
