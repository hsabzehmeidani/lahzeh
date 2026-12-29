/* SPDX-License-Identifier: GPL-3.0-or-later */
#ifndef LIBLAHZEH_H
#define LIBLAHZEH_H

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

#define LAHZEH_VERSION "1.7.0-dev"

enum lahzeh_calendar
{
    LAHZEH_SOLAR,
    LAHZEH_LUNAR,
    LAHZEH_GREGORIAN,
    LAHZEH_CALENDAR_COUNT
};

enum lahzeh_lunar_mode
{
    LAHZEH_IRAN,
    LAHZEH_ARITHMETIC
};

struct lahzeh_date
{
    int year;
    int month;
    int day;
    int week; /* Weekday, Sunday = 0. Ignored on input. */
};

/* Returns zero for invalid arguments. Valid years start at 1 and end at
 * 1500 for Hijri calendars or 2100 for Gregorian dates. */
int lahzeh_month_length (enum lahzeh_calendar calendar, enum lahzeh_lunar_mode mode,
                         int year, int month);

/* Fill all three entries indexed by enum lahzeh_calendar. Invalid inputs
 * return false and leave output untouched. Dates before an epoch have
 * year = month = 1 and a negative day offset from the epoch. */
bool lahzeh_convert (enum lahzeh_calendar source, enum lahzeh_lunar_mode mode,
                     struct lahzeh_date input, struct lahzeh_date output[LAHZEH_CALENDAR_COUNT]);

#ifdef __cplusplus
}
#endif
#endif
