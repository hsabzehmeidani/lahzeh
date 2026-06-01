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

    /* Every lunar month boundary, including the first and last table years. */
    const char *countries[] = { "IR", "US" };
    for (size_t i = 0; i < sizeof countries / sizeof countries[0]; i++)
    {
        strcpy (country_crescent, countries[i]);
        for (int year = 1; year <= LH_YEAR_MAX; year++)
        {
            for (int month = 1; month <= 12; month++)
            {
                struct date last_day = { year, month, lunar_hijri_month_length (year, month), 0 };
                struct date lunar;
                lunar_hijri_date (lunar_hijri_days (last_day), &lunar);
                same_date (lunar, last_day);
            }
        }
    }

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
