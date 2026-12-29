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

/* One catalog per calendar and CLI invocation. Month slices borrow data. */
static void
load_catalog (struct event_catalog *catalog, const char *country, int calendar)
{
    catalog->loaded = true;
    char file[LEN_FILE];
    snprintf (file, sizeof file, "%s/res/events/%s/%s.xml", path, country, calendars[calendar]);
    FILE *stream = fopen (file, "r");
    if (!stream)
        return;

    size_t capacity = 0;
    ssize_t length = getdelim (&catalog->data, &capacity, '\0', stream);
    fclose (stream);
    if (length <= 0)
        return;

    char *ends[12] = { 0 };
    for (int month = 1; month <= 12; month++)
    {
        char opening[16], closing[16];
        snprintf (opening, sizeof opening, "<M%d>", month);
        snprintf (closing, sizeof closing, "</M%d>", month);
        char *start = strstr (catalog->data, opening);
        if (!start)
            continue;
        ends[month - 1] = strstr (start, closing);
        if (ends[month - 1])
            catalog->months[month - 1] = start + strlen (opening);
    }
    for (int i = 0; i < 12; i++)
    {
        if (ends[i])
            *ends[i] = '\0';
    }
}

void
visit_events (struct locale l, struct lahzeh_date d, int calendar,
              event_handler handler, void *context)
{
    if (d.month < 1 || d.month > 12 || d.day < 1 || d.day > 31)
        return;

    struct event_catalog *catalog = &l.catalogs[calendar];
    if (!catalog->loaded)
        load_catalog (catalog, l.country, calendar);
    char *line = catalog->months[d.month - 1];
    if (!line)
        return;

    char day_open[16], day_close[16];
    snprintf (day_open, sizeof day_open, "<D%d>", d.day);
    snprintf (day_close, sizeof day_close, "</D%d>", d.day);
    int last_day = calendar == 1 ? lunar_hijri_month_length (d.year, d.month, l.lunar_mode) : 0;
    bool last_friday = calendar == 1 && d.month == 9 && d.week == 5 && d.day + 7 > last_day;

    while (*line)
    {
        char *next = strchr (line, '\n');
        if (next)
            *next = '\0';
        if (d.day == last_day)
            visit_line (line, "<D_last>", "</D_last>", handler, context);
        if (last_friday)
            visit_line (line, "<D_J>", "</D_J>", handler, context);
        visit_line (line, day_open, day_close, handler, context);
        if (!next)
            break;
        *next = '\n';
        line = next + 1;
    }
}
