/* In the name of Allah */
/**
 * @file event.c
 * @copyright (C) 2020-2021 Hossein Sabzehmeidani
 * @license GNU General Public License (GPLv3+)
 */

#include "lahzeh.h"

static void
visit_line (char *line, const char *opening, const char *closing,
            event_handler handler, void *context)
{
    char *start = strstr (line, opening);
    if (start == NULL)
    {
        return;
    }
    start += strlen (opening);
    char *end = strstr (start, closing);
    if (end != NULL)
    {
        *end = '\0';
        handler (start, context);
        *end = '<';
    }
}

void
visit_events (struct locale l, struct date d, const char *calendar,
              event_handler handler, void *context)
{
    if (d.month < 1 || d.month > 12 || d.day < 1 || d.day > 31)
    {
        return;
    }

    char month_open[16], month_close[16], day_open[16], day_close[16];
    snprintf (month_open, sizeof month_open, "<M%d>", d.month);
    snprintf (month_close, sizeof month_close, "</M%d>", d.month);
    snprintf (day_open, sizeof day_open, "<D%d>", d.day);
    snprintf (day_close, sizeof day_close, "</D%d>", d.day);

    char file[LEN_FILE];
    snprintf (file, sizeof file, "%s/res/events/%s/%s.xml", path, l.country, calendar);
    FILE *stream = fopen (file, "r");
    if (stream == NULL)
    {
        return;
    }

    char *line = NULL;
    size_t capacity = 0;
    bool in_month = false;
    bool lunar = strcmp (calendar, "LH") == 0;
    int last_day = lunar ? lunar_hijri_month_length (d.year, d.month) : 0;
    bool last_friday_of_ramadan = lunar && d.month == 9 && d.week == 5
            && d.day + 7 > last_day;

    /* Each event in the bundled data occupies a single XML line. */
    while (getline (&line, &capacity, stream) >= 0)
    {
        if (strstr (line, month_open) != NULL)
        {
            in_month = true;
        }
        if (in_month)
        {
            if (d.day == last_day)
            {
                visit_line (line, "<D_last>", "</D_last>", handler, context);
            }
            if (last_friday_of_ramadan)
            {
                visit_line (line, "<D_J>", "</D_J>", handler, context);
            }
            visit_line (line, day_open, day_close, handler, context);
            if (strstr (line, month_close) != NULL)
            {
                break;
            }
        }
    }

    free (line);
    fclose (stream);
}
