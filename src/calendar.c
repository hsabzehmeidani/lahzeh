/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "calendar.h"

int
calendar_month_length (enum lahzeh_calendar calendar, enum lahzeh_lunar_mode mode,
                       int year, int month)
{
    switch (calendar)
    {
        case LAHZEH_SOLAR:
            return solar_hijri_month_length (year, month);
        case LAHZEH_LUNAR:
            return lunar_hijri_month_length (year, month, mode);
        case LAHZEH_GREGORIAN:
            return gregorian_month_length (year, month);
        default:
            return 0;
    }
}

int
lahzeh_month_length (enum lahzeh_calendar calendar, enum lahzeh_lunar_mode mode,
                     int year, int month)
{
    if (mode != LAHZEH_IRAN && mode != LAHZEH_ARITHMETIC)
        return 0;
    int limit = calendar == LAHZEH_GREGORIAN ? GC_YEAR_MAX : SH_YEAR_MAX;
    if (year < 1 || year > limit || month < 1 || month > 12)
        return 0;
    return calendar_month_length (calendar, mode, year, month);
}

/* Use one Gregorian ordinal for all results. Internal callers may pass a
 * converted year beyond the public input limits. */
void
convert_dates (struct lahzeh_date input, enum lahzeh_calendar source,
               enum lahzeh_lunar_mode mode, struct lahzeh_date dates[3])
{
    const int solar_offset = gregorian_days ((struct lahzeh_date) { 622, 3, 22, 0 }) - 1;
    const int lunar_offset = gregorian_days ((struct lahzeh_date) { 622, 7, 19, 0 }) - 1;
    int ordinal;
    if (source == LAHZEH_SOLAR)
        ordinal = solar_hijri_days (input) + solar_offset;
    else if (source == LAHZEH_LUNAR)
        ordinal = lunar_hijri_days (input, mode) + lunar_offset;
    else
        ordinal = gregorian_days (input);

    input.week = ordinal % 7;
    dates[source] = input;
    if (source != LAHZEH_SOLAR)
        solar_hijri_date (ordinal - solar_offset, &dates[LAHZEH_SOLAR]);
    if (source != LAHZEH_LUNAR)
        lunar_hijri_date (ordinal - lunar_offset, &dates[LAHZEH_LUNAR], mode);
    if (source != LAHZEH_GREGORIAN)
        gregorian_date (ordinal, &dates[LAHZEH_GREGORIAN]);
}

bool
lahzeh_convert (enum lahzeh_calendar source, enum lahzeh_lunar_mode mode,
                struct lahzeh_date input, struct lahzeh_date output[LAHZEH_CALENDAR_COUNT])
{
    if (!output || input.day < 1
            || input.day > lahzeh_month_length (source, mode, input.year, input.month))
        return false;
    convert_dates (input, source, mode, output);
    return true;
}
