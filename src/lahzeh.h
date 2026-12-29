/* In the name of Allah */
/**
 * @file lahzeh.h
 * @copyright (C) 2020-2021 Hossein Sabzehmeidani
 * @license GNU General Public License (GPLv3+)
 */

#ifndef LAHZEH_H
#define LAHZEH_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <locale.h>
#include <time.h>
#include <libintl.h>

#define APP_NAME    "lahzeh"
#define APP_VERSION "1.6.0"

#define _(string) gettext(string)

#define LEN_COUNTRY   2                                                 /* IR */
#define LEN_LANGUAGE  2                                                 /* fa */
#define LEN_CHARSET   5                                                 /* UTF-8 */
#define LEN_LOCALE    (LEN_COUNTRY + LEN_LANGUAGE + LEN_CHARSET + 2)
#define LEN_TIMEZONE  28                                                /* Asia/Tehran */
#define LEN_TIMEZONE3 5
#define LEN_PATH      4096
#define LEN_FILE      (LEN_PATH + 64)
#define LEN_DIGITS    32
#define LEN_FORMAT    17
#define LEN_PRINT     256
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
/*
 * Escape Character (Ascii 27)
 * Special:"\e", Octal:"\033", Hexadecimal:"\x1b", Unicode:"\u001b"
 */
#define ESC "\033"
#define RST ESC "[0m"  /* Reset / Normal (all attributes off) */
#define SET ESC "[1m"  /* Bold Format */
#define CLR ESC "[94m" /* Light Blue Color */


extern char path[LEN_PATH];

extern char dformat[LEN_FORMAT + 1];

extern char country_crescent[LEN_COUNTRY + 1];

struct event_catalog
{
    bool loaded;
    char *data;
    char *months[12];
};

struct locale
{
    char country[LEN_COUNTRY + 1];
    char language[LEN_LANGUAGE + 1];
    char charset[LEN_CHARSET + 1];
    char timezone[LEN_TIMEZONE + 1];
    enum { DIGITS_AUTO, DIGITS_FA, DIGITS_EN } digits;
    bool json;
    bool no_color;
    bool events;
    struct event_catalog *catalogs;
};

struct date
{
    int year;
    int month;
    int day;
    int week;
};

struct time
{
    int hour;
    int minute;
    int second;
    char timezone[LEN_TIMEZONE3 + 1];
};

struct mwname
{
    const char *mon[12];
    const char *month[12];
    const char *wee[7];
    const char *week[7];
};

struct crescent
{
    int month[12];
};
/* The functions in config.c */
const char *
config_option (const char *option);
bool
config_set (int argc, char *argv[], struct locale *l);

/* Calendar order for conversions and display: SH, LH, GC. */
extern const char *const calendars[3];
void
convert_dates (struct date input, int source, struct date dates[3]);
void
date_convert (const char *c1,
              const char *c2,
              struct date *d);
void
format_number (char output[LEN_DIGITS], int width, int number, bool localized);
void
format_date (struct locale l, struct date d, const char *c, const char *f,
             char output[LEN_PRINT]);

/* The functions in time.c */
bool
current_datetime (struct date *d, struct time *t);

void
print_dates (struct locale l, struct date dates[], int highlighted);
void
print_time (struct locale l, struct time t);

void
print_calendar (struct locale l, int year, int month);
void
print_holidays (struct locale l, struct date today);
void
print_measure (struct locale l, const char *name, int number);

/* The functions in option.c */
int
command_line_options (int argc,
                      char *argv[],
                      struct locale l,
                      struct date d,
                      struct time t);

/* The functions in leap_year.c */

int
solar_days_before_year (int year);

bool
solar_hijri_leap (int year);

bool
lunar_hijri_leap (int year);

bool
gregorian_leap (int year);

/* The functions in date_days.c */
int
solar_hijri_month_length (int year, int month);
int
solar_hijri_days (struct date d);
int
lunar_hijri_month_length (int year, int month);
int
lunar_hijri_days (struct date d);
int
gregorian_month_length (int year, int month);
int
gregorian_days (struct date d);

/* The functions in days_date.c */
void
solar_hijri_date (int days, struct date *d);
void
lunar_hijri_date (int days, struct date *d);
void
gregorian_date (int days, struct date *d);

/* The functions in date_check.c */
bool
solar_hijri_check (const struct date *d);
bool
lunar_hijri_check (const struct date *d);
bool
gregorian_check (const struct date *d);

/* The functions in crescent.c */
bool
lunar_hijri_crescent (int year, struct crescent *lhc);

/* The functions in event.c */
typedef void (*event_handler) (const char *text, void *context);
void
visit_events (struct locale l, struct date d, int calendar,
              event_handler handler, void *context);

#endif /* LAHZEH_H */
