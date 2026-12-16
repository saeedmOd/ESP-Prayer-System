#!/usr/bin/env python3
"""P2 reference generator (outside the repository).
Independent solar reference: astral 3.2 (NOAA algorithms).
Parameter set "Dubai/UAE" as published in batoulapps/adhan-js CalculationMethod.Dubai():
Fajr 18.2 deg, Isha 18.2 deg, Asr Shafii (factor 1), adjustments sunrise -3, dhuhr +3, asr +3, maghrib +3 min.
Also writes the unadjusted geometric times (suffix _geo) so precision and parameter effects can be separated.
"""
import csv
import datetime as dt
import math
import sys

from astral import Observer, sun

CITIES = [("AbuDhabi", 24.4539, 54.3773), ("AlAin", 24.2075, 55.7447)]
TZ = dt.timezone(dt.timedelta(hours=4))
ADJ = {"fajr": 0, "sunrise": -3, "dhuhr": 3, "asr": 3, "maghrib": 3, "isha": 0}


def hours(t):
    local = t.astimezone(TZ)
    return local.hour + local.minute / 60 + local.second / 3600 + local.microsecond / 3.6e9


def asr_utc(obs, day):
    noon = sun.noon(obs, day)
    noon_alt = sun.elevation(obs, noon, with_refraction=False)
    target = math.degrees(math.atan(1.0 / (1.0 + 1.0 / math.tan(math.radians(noon_alt)))))
    lo, hi = noon, noon + dt.timedelta(hours=8)
    for _ in range(60):
        mid = lo + (hi - lo) / 2
        if sun.elevation(obs, mid, with_refraction=False) > target:
            lo = mid
        else:
            hi = mid
    return lo


def main(year):
    writer = csv.writer(sys.stdout, lineterminator="\n")
    writer.writerow(["config", "city", "date", "fajr", "sunrise", "dhuhr", "asr", "maghrib", "isha"])
    for name, lat, lon in CITIES:
        obs = Observer(latitude=lat, longitude=lon, elevation=0)
        day = dt.date(year, 1, 1)
        while day.year == year:
            geo = {
                "fajr": hours(sun.dawn(obs, day, depression=18.2)),
                "sunrise": hours(sun.sunrise(obs, day)),
                "dhuhr": hours(sun.noon(obs, day)),
                "asr": hours(asr_utc(obs, day)),
                "maghrib": hours(sun.sunset(obs, day)),
                "isha": hours(sun.dusk(obs, day, depression=18.2)),
            }
            order = ["fajr", "sunrise", "dhuhr", "asr", "maghrib", "isha"]
            writer.writerow(["R_geo_18.2", name, day.isoformat()] + [f"{geo[k]:.6f}" for k in order])
            writer.writerow(["R_Dubai_adhan_params", name, day.isoformat()] + [f"{geo[k] + ADJ[k] / 60:.6f}" for k in order])
            day += dt.timedelta(days=1)


if __name__ == "__main__":
    main(int(sys.argv[1]) if len(sys.argv) > 1 else 2026)
