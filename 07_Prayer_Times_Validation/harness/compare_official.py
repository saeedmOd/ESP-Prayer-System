#!/usr/bin/env python3
"""Compare a filled copy of OFFICIAL_REFERENCE_CAPTURE_TEMPLATE.csv (official Awqaf times, HH:MM, 24 h)
with the engine candidates (engine_harness.exe) and the astral reference (reference_astral.py).
Standard library only; read-only with respect to the repository.
Usage:  python compare_official.py <filled.csv>
Writes official_comparison_rows.csv and official_comparison_summary.csv next to the input file.
"""
import csv
import io
import subprocess
import sys
from collections import defaultdict
from pathlib import Path

HERE = Path(__file__).resolve().parent
PRAYERS = ["fajr", "sunrise", "dhuhr", "asr", "maghrib", "isha"]


def to_minutes(value):
    hours, minutes = value.strip().split(":")
    return int(hours) * 60 + int(minutes)


def load_calculated(years):
    calculated = {}
    for year in years:
        engine = subprocess.run([str(HERE / "engine_harness.exe"), str(year)], capture_output=True, text=True, check=True)
        reference = subprocess.run([sys.executable, str(HERE / "reference_astral.py"), str(year)], capture_output=True, text=True, check=True)
        for text_block in (engine.stdout, reference.stdout):
            for row in csv.DictReader(io.StringIO(text_block)):
                calculated[(row["config"], row["city"], row["date"])] = row
    return calculated


def main(path):
    with open(path, newline="", encoding="utf-8") as handle:
        official = [r for r in csv.DictReader(handle) if all(r.get(p, "").strip() for p in PRAYERS)]
    if not official:
        sys.exit("no completed rows")
    calculated = load_calculated(sorted({int(r["date"][:4]) for r in official}))
    configs = sorted({key[0] for key in calculated})
    rows = []
    for record in official:
        for config in configs:
            calc = calculated.get((config, record["city"], record["date"]))
            if calc is None:
                continue
            for prayer in PRAYERS:
                exact = float(calc[prayer]) * 60.0
                official_minutes = to_minutes(record[prayer])
                rows.append({
                    "city": record["city"], "date": record["date"], "config": config, "prayer": prayer,
                    "official_min": official_minutes,
                    "diff_exact_min": round(exact - official_minutes, 3),
                    "diff_displayed_min": round(exact) - official_minutes,
                })
    out_dir = Path(path).resolve().parent
    with open(out_dir / "official_comparison_rows.csv", "w", newline="", encoding="utf-8") as handle:
        writer = csv.DictWriter(handle, fieldnames=list(rows[0]))
        writer.writeheader()
        writer.writerows(rows)
    groups = defaultdict(list)
    for row in rows:
        groups[(row["config"], row["city"], row["prayer"])].append(row)
    summary = []
    for (config, city, prayer), items in sorted(groups.items()):
        exact = [i["diff_exact_min"] for i in items]
        shown = [i["diff_displayed_min"] for i in items]
        summary.append({
            "config": config, "city": city, "prayer": prayer, "n": len(items),
            "mean_exact": round(sum(exact) / len(exact), 2), "min_exact": min(exact), "max_exact": max(exact),
            "max_abs_displayed": max(abs(s) for s in shown),
            "exact_match_pct": round(100.0 * sum(s == 0 for s in shown) / len(shown), 1),
            "within_1min_pct": round(100.0 * sum(abs(s) <= 1 for s in shown) / len(shown), 1),
        })
    with open(out_dir / "official_comparison_summary.csv", "w", newline="", encoding="utf-8") as handle:
        writer = csv.DictWriter(handle, fieldnames=list(summary[0]))
        writer.writeheader()
        writer.writerows(summary)
    for item in summary:
        print(item)


if __name__ == "__main__":
    main(sys.argv[1])
