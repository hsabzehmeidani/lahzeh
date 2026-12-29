#include "lahzeh.h"

#include <assert.h>

static struct lahzeh_date
convert (struct lahzeh_date input, enum lahzeh_calendar source, enum lahzeh_calendar target,
         enum lahzeh_lunar_mode mode)
{
    struct lahzeh_date result[3];
    assert (lahzeh_convert (source, mode, input, result));
    return result[target];
}

static void
same_date (struct lahzeh_date a, struct lahzeh_date b)
{
    assert (a.year == b.year);
    assert (a.month == b.month);
    assert (a.day == b.day);
}

int
main (void)
{
    const struct lahzeh_date first = { 1926, 1, 1, 0 };
    const struct lahzeh_date last = { 2026, 12, 31, 0 };
    int begin = gregorian_days (first);
    int end = gregorian_days (last);

    for (int days = begin; days <= end; days++)
    {
        struct lahzeh_date gregorian;
        int weekday = days % 7;
        gregorian_date (days, &gregorian);
        assert (gregorian_days (gregorian) == days);
        assert (gregorian.week == weekday);

        struct lahzeh_date solar = gregorian;
        solar = convert (solar, LAHZEH_GREGORIAN, LAHZEH_SOLAR, LAHZEH_IRAN);
        assert (solar.day >= 1 && solar.day <= solar_hijri_month_length (solar.year, solar.month));
        assert (solar.week == gregorian.week);
        solar = convert (solar, LAHZEH_SOLAR, LAHZEH_GREGORIAN, LAHZEH_IRAN);
        same_date (solar, gregorian);
    }

    /* Verify both sides of every Esfand boundary in the supported range. */
    for (int year = SH_YEAR_MIN; year <= SH_YEAR_MAX; year++)
    {
        struct lahzeh_date last_solar = { year, 12, solar_hijri_month_length (year, 12), 0 };
        int days = solar_hijri_days (last_solar);
        struct lahzeh_date solar;
        solar_hijri_date (days, &solar);
        same_date (solar, last_solar);
        solar_hijri_date (days + 1, &solar);
        same_date (solar, (struct lahzeh_date) { year + 1, 1, 1, 0 });
    }

    /* Every lunar month boundary, including the first and last table years. */
    const enum lahzeh_lunar_mode modes[] = { LAHZEH_IRAN, LAHZEH_ARITHMETIC };
    for (size_t i = 0; i < sizeof modes / sizeof modes[0]; i++)
    {
        enum lahzeh_lunar_mode mode = modes[i];
        int cumulative_days = 0;
        for (int year = 1; year <= LH_YEAR_MAX; year++)
        {
            for (int month = 1; month <= 12; month++)
            {
                struct lahzeh_date last_day = { year, month, lunar_hijri_month_length (year, month, mode), 0 };
                struct lahzeh_date lunar;
                cumulative_days += last_day.day;
                assert (lunar_hijri_days (last_day, mode) == cumulative_days);
                lunar_hijri_date (cumulative_days, &lunar, mode);
                same_date (lunar, last_day);
            }
        }
    }

    /* Iranian month starts and the transition back to arithmetic dates. */
    struct lahzeh_date safar = { 2000, 5, 6, 0 };
    safar = convert (safar, LAHZEH_GREGORIAN, LAHZEH_LUNAR, LAHZEH_IRAN);
    same_date (safar, (struct lahzeh_date) { 1421, 2, 1, 0 });
    struct lahzeh_date muharram = { 2001, 3, 27, 0 };
    muharram = convert (muharram, LAHZEH_GREGORIAN, LAHZEH_LUNAR, LAHZEH_IRAN);
    same_date (muharram, (struct lahzeh_date) { 1422, 1, 1, 0 });
    const struct lahzeh_date starts[] = {
        { 2022, 7, 30, 0 }, { 2023, 7, 19, 0 }, { 2024, 7, 7, 0 },
        { 2025, 6, 27, 0 }, { 2026, 6, 16, 0 }, { 2027, 6, 6, 0 }
    };
    for (size_t i = 0; i < sizeof starts / sizeof starts[0]; i++)
    {
        struct lahzeh_date lunar = starts[i];
        lunar = convert (lunar, LAHZEH_GREGORIAN, LAHZEH_LUNAR, LAHZEH_IRAN);
        same_date (lunar, (struct lahzeh_date) { 1444 + (int) i, 1, 1, 0 });
    }
    struct lahzeh_date eid = { 2022, 5, 3, 0 };
    eid = convert (eid, LAHZEH_GREGORIAN, LAHZEH_LUNAR, LAHZEH_IRAN);
    same_date (eid, (struct lahzeh_date) { 1443, 10, 1, 0 });
    struct lahzeh_date arithmetic = { 2026, 3, 21, 0 };
    arithmetic = convert (arithmetic, LAHZEH_GREGORIAN, LAHZEH_LUNAR, LAHZEH_ARITHMETIC);
    same_date (arithmetic, (struct lahzeh_date) { 1447, 10, 2, 0 });

    struct lahzeh_date leap_day = { 2025, 3, 20, 0 };
    leap_day = convert (leap_day, LAHZEH_GREGORIAN, LAHZEH_SOLAR, LAHZEH_IRAN);
    same_date (leap_day, (struct lahzeh_date) { 1403, 12, 30, 0 });
    struct lahzeh_date before_epoch = { 622, 3, 21, 0 };
    before_epoch = convert (before_epoch, LAHZEH_GREGORIAN, LAHZEH_SOLAR, LAHZEH_IRAN);
    assert (before_epoch.day == -1 && before_epoch.week == 4);

    printf ("Checked %d Gregorian dates and %d lunar month boundaries.\n",
            end - begin + 1, 2 * LH_YEAR_MAX * 12);
    return 0;
}
