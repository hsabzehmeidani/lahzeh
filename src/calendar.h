/* Internal calendar operations for validated dates. */
#ifndef LAHZEH_CALENDAR_H
#define LAHZEH_CALENDAR_H

#include "liblahzeh.h"
#include <stddef.h>

#define SH_YEAR_MIN   1
#define SH_YEAR_MAX   1500
/* Each arithmetic lunar cycle includes 11 leap days. Stop before the
 * first year whose month lengths may come from Iranian observations. */
#define LH_CYCLE_YEARS 30
#define LH_CYCLE_DAYS (354 * LH_CYCLE_YEARS + 11)
#define LH_FIRST_OBSERVED 1421
#define LH_FULL_CYCLES ((LH_FIRST_OBSERVED - 1) / LH_CYCLE_YEARS)
#define LH_YEAR_MIN   1
#define LH_YEAR_MAX   1500
#define GC_YEAR_MIN   1
#define GC_YEAR_MAX   2100

struct crescent
{
    int month[12];
};

int
calendar_month_length (enum lahzeh_calendar calendar, enum lahzeh_lunar_mode mode,
                       int year, int month);
void
convert_dates (struct lahzeh_date input, enum lahzeh_calendar source,
               enum lahzeh_lunar_mode mode, struct lahzeh_date dates[3]);

/* The functions in leap_year.c */

int
solar_days_before_year (int year);

bool
solar_hijri_leap (int year);

bool
lunar_hijri_leap (int year, enum lahzeh_lunar_mode mode);

bool
gregorian_leap (int year);

/* The functions in date_days.c */
int
solar_hijri_month_length (int year, int month);
int
solar_hijri_days (struct lahzeh_date d);
int
lunar_hijri_month_length (int year, int month, enum lahzeh_lunar_mode mode);
int
lunar_hijri_days (struct lahzeh_date d, enum lahzeh_lunar_mode mode);
int
gregorian_month_length (int year, int month);
int
gregorian_days (struct lahzeh_date d);

/* The functions in days_date.c */
void
solar_hijri_date (int days, struct lahzeh_date *d);
void
lunar_hijri_date (int days, struct lahzeh_date *d, enum lahzeh_lunar_mode mode);
void
gregorian_date (int days, struct lahzeh_date *d);

/* The functions in crescent.c */
bool
lunar_hijri_crescent (int year, struct crescent *lhc);

#endif
