// PC-only harness: Lotconn/adhan-cpp (pinned 8d65a29), Dubai method, Abu Dhabi and Al Ain, every day of a year.
// Output: local decimal hours (UTC+4), rounding None (exact) and Nearest (library default display rounding).
#include <adhan/CalculationMethod.hpp>
#include <adhan/Coordinates.hpp>
#include <adhan/PrayerTimes.hpp>
#include <chrono>
#include <cstdio>
#include <cstdlib>

using namespace std::chrono;

static double local_hours(const Adhan::OptInstant &t, year_month_day day) {
    if (!t) return -1.0;
    auto local = *t + hours(4);
    auto midnight = sys_days(day);
    return duration<double>(local - midnight).count() / 3600.0;
}

int main(int argc, char **argv) {
    int y = argc > 1 ? std::atoi(argv[1]) : 2026;
    struct City { const char *name; double lat, lon; } cities[] = {
        {"AbuDhabi", 24.4539, 54.3773}, {"AlAin", 24.2075, 55.7447}};
    std::printf("config,city,date,fajr,sunrise,dhuhr,asr,maghrib,isha\n");
    for (auto &c : cities) {
        Adhan::Coordinates coords(c.lat, c.lon);
        for (int mode = 0; mode < 2; ++mode) {
            auto params = Adhan::CalculationMethod::Dubai();
            params.rounding = mode == 0 ? Adhan::Rounding::None : Adhan::Rounding::Nearest;
            const char *cfg = mode == 0 ? "D_adhancpp_Dubai_exact" : "D_adhancpp_Dubai_rounded";
            for (auto d = sys_days(year{y} / January / 1); d < sys_days(year{y + 1} / January / 1); d += days{1}) {
                year_month_day ymd{d};
                Adhan::PrayerTimes p(coords, ymd, params);
                std::printf("%s,%s,%04d-%02u-%02u,%.6f,%.6f,%.6f,%.6f,%.6f,%.6f\n", cfg, c.name, (int)ymd.year(),
                            (unsigned)ymd.month(), (unsigned)ymd.day(), local_hours(p.fajr, ymd), local_hours(p.sunrise, ymd),
                            local_hours(p.dhuhr, ymd), local_hours(p.asr, ymd), local_hours(p.maghrib, ymd), local_hours(p.isha, ymd));
            }
        }
    }
    return 0;
}
