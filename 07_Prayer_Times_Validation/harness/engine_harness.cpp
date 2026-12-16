// P2 harness (outside the repository). Compiles the UNMODIFIED engine source by #include,
// so the file-static method table can be parameterised for candidate B without editing the engine.
#include <stdio.h>
#include <string.h>
#include "D:/Project/Dfplayer Athan/Dfplayer Athan/work/ESP-Prayer-System/common/lib/prayer_engine/src/PrayerTimes.cpp"

struct City { const char* name; float lat; float lon; float tz; };

static int days_in_month(int y, int m)
{
    static const int d[] = {31,28,31,30,31,30,31,31,30,31,30,31};
    if (m == 2 && ((y % 4 == 0 && y % 100 != 0) || y % 400 == 0)) return 29;
    return d[m - 1];
}

int main(int argc, char** argv)
{
    const int year = (argc > 1) ? atoi(argv[1]) : 2026;
    const City cities[] = {
        {"AbuDhabi", 24.4539f, 54.3773f, 4.0f},
        {"AlAin",    24.2075f, 55.7447f, 4.0f},
    };
    printf("config,city,date,fajr,sunrise,dhuhr,asr,maghrib,isha\n");
    for (const City& c : cities) {
        for (int cfg = 0; cfg < 3; ++cfg) {
            const char* name = "";
            float zero[6] = {0,0,0,0,0,0};
            if (cfg == 0) {
                // A: exactly what V1 firmware applies for settings "UAE" (prayer.cpp:112-119)
                float uaeTune[6] = {0, -5, 3, 1, 3, 0};
                setCalcMethod(UAE);
                setPrayerTune(uaeTune);
                name = "A_engine_V1_UAE";
            } else if (cfg == 1) {
                // B: same engine code, Dubai/UAE parameters as published by Adhan (18.2/18.2; -3,+3,+3,+3)
                methods[UAE].fajr = 18.2f;
                methods[UAE].isha = 18.2f;
                float dubaiTune[6] = {0, -3, 3, 3, 3, 0};
                setCalcMethod(UAE);
                setPrayerTune(dubaiTune);
                name = "B_engine_Dubai_params";
            } else {
                // C: V1 factory default (config.json calculation_method "MWL", no tune)
                setCalcMethod(MWL);
                setPrayerTune(zero);
                name = "C_engine_V1_default_MWL";
            }
            setAsrMethod(Shafii);
            for (int m = 1; m <= 12; ++m) {
                for (int d = 1; d <= days_in_month(year, m); ++d) {
                    float r[6];
                    getPrayerTimes(year, m, d, c.lat, c.lon, c.tz, r);
                    printf("%s,%s,%04d-%02d-%02d", name, c.name, year, m, d);
                    for (int i = 0; i < 6; ++i) {
                        float v = r[i];
                        while (v < 0) v += 24.0f;
                        printf(",%.6f", (double)v);
                    }
                    printf("\n");
                }
            }
            // restore the table entry so later configs start from the original value
            methods[UAE].fajr = 18.25f;
            methods[UAE].isha = 18.13f;
        }
    }
    return 0;
}
