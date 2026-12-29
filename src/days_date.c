/* In the name of Allah */
/**
 * @file days_date.c
 * @copyright (C) 2020-2021 Hossein Sabzehmeidani
 * @license GNU General Public License (GPLv3+)
 */

#include "lahzeh.h"

/* Day 1 is the first day of the calendar. Earlier dates keep the
 * historical representation of a negative day offset from the epoch. */
static void
date_from_days (int days, struct date *d, int weekday_offset, int common_year,
                bool (*is_leap) (int), int (*month_length) (int, int))
{
    d->week = ((days % 7 + weekday_offset) % 7 + 7) % 7;
    d->year = 1;
    d->month = 1;
    d->day = 1;

    if (days <= 0)
    {
        d->day = days - 1;
        return;
    }

    /* A year has at most 366 days, so this skips only complete years. */
    if (common_year == 365)
    {
        d->year += (days - 1) / 366;
        int days_before = is_leap == solar_hijri_leap
                ? solar_days_before_year (d->year) : gregorian_days (*d) - 1;
        days -= days_before;
    }
    else
    {
        int cycles = (days - 1) / LH_CYCLE_DAYS;
        if (cycles > LH_FULL_CYCLES)
            cycles = LH_FULL_CYCLES;
        days -= cycles * LH_CYCLE_DAYS;
        d->year += cycles * LH_CYCLE_YEARS;
    }

    int length = common_year + is_leap (d->year);
    while (days > length)
    {
        days -= length;
        d->year++;
        length = common_year + is_leap (d->year);
    }

    length = month_length (d->year, d->month);
    while (days > length)
    {
        days -= length;
        d->month++;
        length = month_length (d->year, d->month);
    }

    d->day = days;
}

void
solar_hijri_date (int days, struct date *d)
{
    date_from_days (days, d, 4, 365, solar_hijri_leap, solar_hijri_month_length);
}

void
lunar_hijri_date (int days, struct date *d)
{
    date_from_days (days, d, 4, 354, lunar_hijri_leap, lunar_hijri_month_length);
}

void
gregorian_date (int days, struct date *d)
{
    date_from_days (days, d, 0, 365, gregorian_leap,
                    gregorian_month_length);
}
