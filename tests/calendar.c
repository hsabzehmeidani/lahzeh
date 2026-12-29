#include "lahzeh.h"

#include <assert.h>

char country_crescent[LEN_COUNTRY + 1];

static void
same_date (struct date a, struct date b)
{
    assert (a.year == b.year);
    assert (a.month == b.month);
    assert (a.day == b.day);
}

int
main (void)
{
    const struct date first = { 1926, 1, 1, 0 };
    const struct date last = { 2026, 12, 31, 0 };
    int begin = gregorian_days (first);
    int end = gregorian_days (last);

    for (int days = begin; days <= end; days++)
    {
        struct date gregorian;
        int weekday = days % 7;
        gregorian_date (days, &gregorian);
        assert (gregorian_days (gregorian) == days);
        assert (gregorian.week == weekday);

        struct date solar = gregorian;
        date_convert ("GC", "SH", &solar);
        assert (solar.day >= 1 && solar.day <= solar_hijri_month_length (solar.year, solar.month));
        assert (solar.week == gregorian.week);
        date_convert ("SH", "GC", &solar);
        same_date (solar, gregorian);
    }

    /* Verify both sides of every Esfand boundary in the supported range. */
    for (int year = SH_YEAR_MIN; year <= SH_YEAR_MAX; year++)
    {
        struct date last_solar = { year, 12, solar_hijri_month_length (year, 12), 0 };
        int days = solar_hijri_days (last_solar);
        struct date solar;
        solar_hijri_date (days, &solar);
        same_date (solar, last_solar);
        solar_hijri_date (days + 1, &solar);
        same_date (solar, (struct date) { year + 1, 1, 1, 0 });
    }

    /* Every lunar month boundary, including the first and last table years. */
    const char *countries[] = { "IR", "US" };
    for (size_t i = 0; i < sizeof countries / sizeof countries[0]; i++)
    {
        strcpy (country_crescent, countries[i]);
        int cumulative_days = 0;
        for (int year = 1; year <= LH_YEAR_MAX; year++)
        {
            for (int month = 1; month <= 12; month++)
            {
                struct date last_day = { year, month, lunar_hijri_month_length (year, month), 0 };
                struct date lunar;
                cumulative_days += last_day.day;
                assert (lunar_hijri_days (last_day) == cumulative_days);
                lunar_hijri_date (cumulative_days, &lunar);
                same_date (lunar, last_day);
            }
        }
    }

    /* Iranian month starts and the transition back to arithmetic dates. */
    strcpy (country_crescent, "IR");
    struct date safar = { 2000, 5, 6, 0 };
    date_convert ("GC", "LH", &safar);
    same_date (safar, (struct date) { 1421, 2, 1, 0 });
    struct date muharram = { 2001, 3, 27, 0 };
    date_convert ("GC", "LH", &muharram);
    same_date (muharram, (struct date) { 1422, 1, 1, 0 });
    const struct date starts[] = {
        { 2022, 7, 30, 0 }, { 2023, 7, 19, 0 }, { 2024, 7, 7, 0 },
        { 2025, 6, 27, 0 }, { 2026, 6, 16, 0 }, { 2027, 6, 6, 0 }
    };
    for (size_t i = 0; i < sizeof starts / sizeof starts[0]; i++)
    {
        struct date lunar = starts[i];
        date_convert ("GC", "LH", &lunar);
        same_date (lunar, (struct date) { 1444 + (int) i, 1, 1, 0 });
    }
    struct date eid = { 2022, 5, 3, 0 };
    date_convert ("GC", "LH", &eid);
    same_date (eid, (struct date) { 1443, 10, 1, 0 });
    strcpy (country_crescent, "US");
    struct date arithmetic = { 2026, 3, 21, 0 };
    date_convert ("GC", "LH", &arithmetic);
    same_date (arithmetic, (struct date) { 1447, 10, 2, 0 });

    struct date leap_day = { 2025, 3, 20, 0 };
    date_convert ("GC", "SH", &leap_day);
    same_date (leap_day, (struct date) { 1403, 12, 30, 0 });
    struct date before_epoch = { 622, 3, 21, 0 };
    date_convert ("GC", "SH", &before_epoch);
    assert (before_epoch.day == -1 && before_epoch.week == 4);

    printf ("Checked %d Gregorian dates and %d lunar month boundaries.\n",
            end - begin + 1, 2 * LH_YEAR_MAX * 12);
    return 0;
}
