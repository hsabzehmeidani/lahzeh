/* In the name of Allah */
/**
 * @file date_check.c
 * @copyright (C) 2020-2021 Hossein Sabzehmeidani
 * @license GNU General Public License (GPLv3+)
 */

#include "lahzeh.h"

bool
check_date (const struct lahzeh_date *d, enum lahzeh_calendar calendar, enum lahzeh_lunar_mode mode)
{
    int first_year = 1;
    int last_year = calendar == LAHZEH_GREGORIAN ? GC_YEAR_MAX : SH_YEAR_MAX;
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

    int last_day = lahzeh_month_length (calendar, mode, d->year, d->month);
    if (d->day < 1 || d->day > last_day)
    {
        fprintf (stderr, "Day must be between 1 and %d for this month.\n", last_day);
        return false;
    }
    return true;
}
