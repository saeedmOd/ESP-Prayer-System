#!/usr/bin/env python3
"""Web load generator for the P3 evaluation firmware (standard library only).

N clients poll GET /status at a fixed interval; one client loads GET / every `page_every` seconds.
Writes one CSV row per request and prints p50/p95/max latency and the error count at the end.

    python load_web.py --host 192.168.1.50 --password change-me --duration 7200 --out ../logs/c3_web.csv
"""
import argparse
import base64
import csv
import statistics
import threading
import time
import urllib.error
import urllib.request

lock = threading.Lock()
rows = []


def request(url, auth, timeout):
    req = urllib.request.Request(url, headers={"Authorization": auth})
    start = time.perf_counter()
    try:
        with urllib.request.urlopen(req, timeout=timeout) as response:
            response.read()
            status = response.status
    except urllib.error.HTTPError as error:
        status = error.code
    except Exception as error:  # timeout, connection refused, reset
        status = f"error:{type(error).__name__}"
    return status, (time.perf_counter() - start) * 1000.0


def client(name, url, interval, auth, stop_at, timeout):
    next_time = time.time()
    while time.time() < stop_at:
        status, latency_ms = request(url, auth, timeout)
        with lock:
            rows.append((time.time(), name, url.rsplit("/", 1)[-1] or "/", status, round(latency_ms, 1)))
        next_time += interval
        time.sleep(max(0.0, next_time - time.time()))


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--host", required=True)
    parser.add_argument("--user", default="eval")
    parser.add_argument("--password", required=True)
    parser.add_argument("--clients", type=int, default=3)
    parser.add_argument("--interval", type=float, default=1.0)
    parser.add_argument("--page-every", type=float, default=10.0)
    parser.add_argument("--duration", type=int, default=600)
    parser.add_argument("--timeout", type=float, default=5.0)
    parser.add_argument("--out", required=True)
    args = parser.parse_args()

    auth = "Basic " + base64.b64encode(f"{args.user}:{args.password}".encode()).decode()
    stop_at = time.time() + args.duration
    threads = [
        threading.Thread(target=client, args=(f"poll{i}", f"http://{args.host}/status", args.interval, auth, stop_at, args.timeout))
        for i in range(args.clients)
    ]
    threads.append(threading.Thread(target=client, args=("page", f"http://{args.host}/", args.page_every, auth, stop_at, args.timeout)))
    for thread in threads:
        thread.start()
    for thread in threads:
        thread.join()

    with open(args.out, "w", newline="", encoding="utf-8") as handle:
        writer = csv.writer(handle)
        writer.writerow(["unix_time", "client", "path", "status", "latency_ms"])
        writer.writerows(rows)
    ok = sorted(r[4] for r in rows if r[3] == 200)
    errors = [r for r in rows if r[3] != 200]
    if ok:
        p95 = ok[min(len(ok) - 1, int(0.95 * len(ok)))]
        print(f"requests={len(rows)} ok={len(ok)} errors={len(errors)} "
              f"p50={statistics.median(ok):.1f}ms p95={p95:.1f}ms max={ok[-1]:.1f}ms")
    else:
        print(f"requests={len(rows)} ok=0 errors={len(errors)}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
