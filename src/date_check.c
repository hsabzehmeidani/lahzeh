/* In the name of Allah */
/**
 * @file date_check.c
 * @copyright (C) 2020-2021 Hossein Sabzehmeidani
 * @license GNU General Public License (GPLv3+)
 */

#include "lahzeh.h"

static bool
check_date (const struct date *d, int first_year, int last_year,
            int (*month_length) (int, int))
{
    if (d->year < first_year || d->year > last_year)
    {
        fprintf (stderr, "Year must be between %d and %d.\n", first_year, last_year);
        return false;
    }
    if (d->month < 1 || d->month > 12)
    {
        fprintf (stderr, "Month must be between 1 and 12.\n");
        return false;
    }

    int last_day = month_length (d->year, d->month);
    if (d->day < 1 || d->day > last_day)
    {
        fprintf (stderr, "Day must be between 1 and %d for this month.\n", last_day);
        return false;
    }
    return true;
}

bool
solar_hijri_check (const struct date *d)
{
    return check_date (d, SH_YEAR_MIN, SH_YEAR_MAX, solar_hijri_month_length);
}

bool
lunar_hijri_check (const struct date *d)
{
    return check_date (d, LH_YEAR_MIN, LH_YEAR_MAX, lunar_hijri_month_length);
}

bool
gregorian_check (const struct date *d)
{
    return check_date (d, GC_YEAR_MIN, GC_YEAR_MAX, gregorian_month_length);
}
