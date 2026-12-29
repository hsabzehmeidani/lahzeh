/* In the name of Allah */
/**
 * @file date_days.c
 * @copyright (C) 2020-2021 Hossein Sabzehmeidani
 * @license GNU General Public License (GPLv3+)
 */

#include "calendar.h"

int
solar_hijri_month_length (int year, int month)
{
    if (month <= 6)
    {
        return 31;
    }
    return month == 12 ? 29 + solar_hijri_leap (year) : 30;
}

int
lunar_hijri_month_length (int year, int month, enum lahzeh_lunar_mode mode)
{
    struct crescent data;
    if (mode == LAHZEH_IRAN
            && lunar_hijri_crescent (year, &data))
    {
        return data.month[month - 1];
    }
    return 29 + (month % 2 == 1 || (month == 12 && lunar_hijri_leap (year, mode)));
}

int
gregorian_month_length (int year, int month)
{
    static const int lengths[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    return lengths[month - 1] + (month == 2 && gregorian_leap (year));
}

static int
days_before_month (struct lahzeh_date d, int (*month_length) (int, int))
{
    int days = 0;
    for (int month = 1; month < d.month; month++)
    {
        days += month_length (d.year, month);
    }
    return days;
}

int
solar_hijri_days (struct lahzeh_date d)
{
    return solar_days_before_year (d.year)
            + days_before_month (d, solar_hijri_month_length) + d.day;
}

int
lunar_hijri_days (struct lahzeh_date d, enum lahzeh_lunar_mode mode)
{
    int days = d.day;
    for (int month = 1; month < d.month; month++)
        days += lunar_hijri_month_length (d.year, month, mode);
    int cycles = (d.year - 1) / LH_CYCLE_YEARS;
    if (cycles > LH_FULL_CYCLES)
        cycles = LH_FULL_CYCLES;
    days += cycles * LH_CYCLE_DAYS;
    for (int year = 1 + cycles * LH_CYCLE_YEARS; year < d.year; year++)
    {
        days += 354 + lunar_hijri_leap (year, mode);
    }
    return days;
}

int
gregorian_days (struct lahzeh_date d)
{
    int years = d.year - 1;
    return years * 365 + years / 4 - years / 100 + years / 400
            + days_before_month (d, gregorian_month_length) + d.day;
}
