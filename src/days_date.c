/* In the name of Allah */
/**
 * @file days_date.c
 * @copyright (C) 2020-2021 Hossein Sabzehmeidani
 * @license GNU General Public License (GPLv3+)
 */

#include "calendar.h"

static int
year_length (enum lahzeh_calendar calendar, int year, enum lahzeh_lunar_mode mode)
{
    if (calendar == LAHZEH_LUNAR)
        return 354 + lunar_hijri_leap (year, mode);
    return 365 + (calendar == LAHZEH_SOLAR ? solar_hijri_leap (year) : gregorian_leap (year));
}

/* Day 1 is the first day of the calendar. Earlier dates keep the
 * historical representation of a negative day offset from the epoch. */
static void
date_from_days (int days, struct lahzeh_date *d, enum lahzeh_calendar calendar,
                enum lahzeh_lunar_mode mode)
{
    int weekday_offset = calendar == LAHZEH_GREGORIAN ? 0 : 4;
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
    if (calendar != LAHZEH_LUNAR)
    {
        d->year += (days - 1) / 366;
        int days_before = calendar == LAHZEH_SOLAR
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

    int length = year_length (calendar, d->year, mode);
    while (days > length)
    {
        days -= length;
        d->year++;
        length = year_length (calendar, d->year, mode);
    }

    length = calendar_month_length (calendar, mode, d->year, d->month);
    while (days > length)
    {
        days -= length;
        d->month++;
        length = calendar_month_length (calendar, mode, d->year, d->month);
    }

    d->day = days;
}

void
solar_hijri_date (int days, struct lahzeh_date *d)
{
    date_from_days (days, d, LAHZEH_SOLAR, LAHZEH_IRAN);
}

void
lunar_hijri_date (int days, struct lahzeh_date *d, enum lahzeh_lunar_mode mode)
{
    date_from_days (days, d, LAHZEH_LUNAR, mode);
}

void
gregorian_date (int days, struct lahzeh_date *d)
{
    date_from_days (days, d, LAHZEH_GREGORIAN, LAHZEH_IRAN);
}
