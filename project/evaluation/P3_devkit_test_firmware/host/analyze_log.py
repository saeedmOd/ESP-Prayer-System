#!/usr/bin/env python3
"""Analyse a captured evaluation log against the P3 pass criteria (standard library only).

    python analyze_log.py ../logs/c3_run1.log --target c3 [--web ../logs/c3_web.csv] [--out report.md]

Criteria (proposed in P3_DEVKIT_PROCUREMENT_AND_TEST_PLAN.md section 3.4):
  - 0 audio underruns during the run
  - minimum free internal heap >= 30 KB (C3) / >= 60 KB (S3), largest free block >= 16 KB
  - no watchdog resets (boot events with reset=task_wdt/int_wdt/panic) except deliberate 'wdt' tests
  - scheduler jitter < 100 ms
Measured values are reported as-is; the verdict applies only to the captured run.
"""
import argparse
import csv
import re
import statistics
import sys

THRESHOLDS = {"c3": {"heap_min": 30 * 1024}, "s3": {"heap_min": 60 * 1024}}
LARGEST_BLOCK_MIN = 16 * 1024
JITTER_MAX_US = 100_000


def parse(path):
    header, metrics, events, tasks = None, [], [], []
    with open(path, encoding="utf-8", errors="replace") as handle:
        for raw in handle:
            line = raw.rstrip("\n").split("\t", 1)[-1]
            if line.startswith("H,"):
                header = line[2:].split(",")
            elif line.startswith("M,") and header:
                values = line[2:].split(",")
                if len(values) == len(header):
                    metrics.append({k: int(v) for k, v in zip(header, values) if re.fullmatch(r"-?\d+", v)})
            elif line.startswith("E,"):
                parts = line.split(",", 3)
                if len(parts) == 4:
                    events.append((int(parts[1]), parts[2], parts[3]))
            elif line.startswith("T,"):
                tasks.append(line)
    return metrics, events, tasks


def summarise(values):
    return (min(values), statistics.mean(values), max(values)) if values else (None, None, None)


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("log")
    parser.add_argument("--target", choices=["c3", "s3"], required=True)
    parser.add_argument("--web")
    parser.add_argument("--out")
    args = parser.parse_args()

    metrics, events, tasks = parse(args.log)
    if not metrics:
        print("no metric lines found")
        return 2
    duration_s = (metrics[-1]["ms"] - metrics[0]["ms"]) / 1000
    underruns = metrics[-1]["underruns"] - metrics[0]["underruns"]
    heap_min = min(m["heap_min"] for m in metrics)
    largest_min = min(m["heap_largest"] for m in metrics)
    jitter_max = max(m["sched_jitter_max_us"] for m in metrics)
    cpu0 = [m["cpu0"] for m in metrics if m["cpu0"] >= 0]
    cpu1 = [m["cpu1"] for m in metrics if m["cpu1"] >= 0]
    dec_avg = [m["dec_us_avg"] for m in metrics if m["dec_us_avg"] > 0]
    dec_max = max((m["dec_us_max"] for m in metrics), default=0)
    lead = [m["min_lead_ms"] for m in metrics if m["min_lead_ms"] >= 0]
    dl_rates = [m["dl_kBps"] for m in metrics if m["dl_state"] == 2]
    boots = [e for e in events if e[1] == "boot"]
    deliberate_wdt = sum(1 for e in events if e[1] == "fault" and "wdt_hog" in e[2])
    bad_resets = [e for e in boots if re.search(r"reset=(task_wdt|int_wdt|panic|other_wdt|brownout)", e[2])]

    limits = THRESHOLDS[args.target]
    checks = [
        ("Audio underruns = 0", underruns == 0, f"{underruns}"),
        (f"Min free internal heap >= {limits['heap_min'] // 1024} KB", heap_min >= limits["heap_min"], f"{heap_min / 1024:.1f} KB"),
        ("Largest free internal block >= 16 KB", largest_min >= LARGEST_BLOCK_MIN, f"{largest_min / 1024:.1f} KB"),
        ("No unplanned watchdog/panic/brown-out resets", len(bad_resets) <= deliberate_wdt, f"{len(bad_resets)} resets, {deliberate_wdt} deliberate"),
        ("Scheduler jitter < 100 ms", jitter_max < JITTER_MAX_US, f"{jitter_max / 1000:.1f} ms"),
    ]
    lines = [
        f"# P3 run analysis: {args.log}",
        f"Target: {args.target.upper()} - duration {duration_s / 60:.1f} min - {len(metrics)} samples",
        "",
        "| Check | Result | Measured |",
        "|---|---|---|",
    ]
    lines += [f"| {name} | {'PASS' if ok else 'FAIL'} | {value} |" for name, ok, value in checks]
    lines += [
        "",
        "| Metric | min / mean / max |",
        "|---|---|",
        "| CPU core 0 load % | {} |".format(" / ".join(f"{v:.0f}" for v in summarise(cpu0)) if cpu0 else "n/a"),
        "| CPU core 1 load % | {} |".format(" / ".join(f"{v:.0f}" for v in summarise(cpu1)) if cpu1 else "n/a (single core)"),
        "| Decode time per call (us, window averages) | {} ; max {} |".format(
            " / ".join(f"{v:.0f}" for v in summarise(dec_avg)) if dec_avg else "n/a", dec_max),
        "| Audio lead per window (ms) | {} |".format(" / ".join(f"{v:.0f}" for v in summarise(lead)) if lead else "n/a"),
        "| Download rate while receiving (kB/s) | {} |".format(" / ".join(f"{v:.0f}" for v in summarise(dl_rates)) if dl_rates else "n/a"),
        f"| Download cycles ok / failures / resumes | {metrics[-1]['dl_cycles']} / {metrics[-1]['dl_failures']} / {metrics[-1]['dl_resumes']} |",
        f"| Decode errors / file errors | {metrics[-1]['decode_errors']} / {metrics[-1]['file_errors']} |",
        f"| Wi-Fi disconnects | {metrics[-1]['wifi_disconnects']} |",
        f"| Boots in log | {len(boots)} |",
    ]
    if args.web:
        with open(args.web, newline="", encoding="utf-8") as handle:
            web = list(csv.DictReader(handle))
        ok = sorted(float(r["latency_ms"]) for r in web if r["status"] == "200")
        errors = len(web) - len(ok)
        if ok:
            p95 = ok[min(len(ok) - 1, int(0.95 * len(ok)))]
            lines.append(f"| Web latency p50 / p95 / max (ms) | {statistics.median(ok):.0f} / {p95:.0f} / {ok[-1]:.0f} (errors {errors}) |")
    lines += ["", "Events:"] + [f"- {ms / 1000:.1f}s {kind}: {detail}" for ms, kind, detail in events[:200]]
    report = "\n".join(lines) + "\n"
    if args.out:
        with open(args.out, "w", encoding="utf-8") as handle:
            handle.write(report)
    print(report)
    return 0 if all(ok for _, ok, _ in checks) else 1


if __name__ == "__main__":
    sys.exit(main())
