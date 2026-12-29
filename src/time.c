/* In the name of Allah */
/**
 * @file time.c
 * @copyright (C) 2020-2021 Hossein Sabzehmeidani
 * @license GNU General Public License (GPLv3+)
 */

#include "lahzeh.h"

/* Read the clock once so the date and time use the same local instant. */
bool
current_datetime (struct lahzeh_date *d, struct time *t)
{
    time_t now = time (NULL);
    struct tm local;
    if (now == (time_t) -1 || localtime_r (&now, &local) == NULL)
    {
        return false;
    }

    d->year = local.tm_year + 1900;
    d->month = local.tm_mon + 1;
    d->day = local.tm_mday;
    d->week = local.tm_wday;

    t->hour = local.tm_hour;
    t->minute = local.tm_min;
    t->second = local.tm_sec;
    return strftime (t->timezone, sizeof t->timezone, "%z", &local) > 0;
}
