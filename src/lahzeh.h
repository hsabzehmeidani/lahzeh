/* In the name of Allah */
/**
 * @file lahzeh.h
 * @copyright (C) 2020-2021 Hossein Sabzehmeidani
 * @license GNU General Public License (GPLv3+)
 */

#ifndef LAHZEH_H
#define LAHZEH_H

#include "calendar.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <locale.h>
#include <time.h>
#include <libintl.h>

#define APP_NAME    "lahzeh"
#define APP_VERSION LAHZEH_VERSION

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
    enum lahzeh_lunar_mode lunar_mode;
    bool json;
    bool no_color;
    bool events;
    struct event_catalog *catalogs;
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

/* The functions in config.c */
const char *
config_option (const char *option);
bool
config_set (int argc, char *argv[], struct locale *l);

/* Calendar order for conversions and display: SH, LH, GC. */
extern const char *const calendars[3];
void
format_number (char output[LEN_DIGITS], int width, int number, bool localized);
void
format_date (struct locale l, struct lahzeh_date d, const char *c, const char *f,
             char output[LEN_PRINT]);

/* The functions in time.c */
bool
current_datetime (struct lahzeh_date *d, struct time *t);

void
print_dates (struct locale l, struct lahzeh_date dates[], int highlighted);
void
print_time (struct locale l, struct time t);

void
print_calendar (struct locale l, int year, int month);
void
print_holidays (struct locale l, struct lahzeh_date today);
void
print_measure (struct locale l, const char *name, int number);

/* The functions in option.c */
int
command_line_options (int argc,
                      char *argv[],
                      struct locale l,
                      struct lahzeh_date d,
                      struct time t);

/* The functions in date_check.c */
bool
check_date (const struct lahzeh_date *d, enum lahzeh_calendar calendar, enum lahzeh_lunar_mode mode);

/* The functions in event.c */
typedef void (*event_handler) (const char *text, void *context);
void
visit_events (struct locale l, struct lahzeh_date d, int calendar,
              event_handler handler, void *context);

#endif /* LAHZEH_H */
