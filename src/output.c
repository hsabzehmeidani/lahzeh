#include "lahzeh.h"

static void
print_text_dates (struct locale l, struct date dates[], int highlighted)
{
    printf (SET"[");
    for (int i = 0; i < 3; i++)
    {
        char formatted[LEN_PRINT];
        format_date (l, dates[i], calendars[i], dformat, formatted);
        if (i > 0)
        {
            printf (" |");
        }
        if (i == highlighted)
        {
            printf ("> "CLR"%s"RST SET" <", formatted);
        }
        else
        {
            printf (" %s", formatted);
        }
    }
    printf (" ]\n"RST);
}

static void
print_event (const char *text, void *context)
{
    if (!context)
    {
        puts (text);
        return;
    }

    bool *first = context;
    if (!*first)
        putchar (',');
    *first = false;
    putchar ('"');
    for (const unsigned char *p = (const unsigned char *) text; *p; p++)
    {
        if (*p < 32)
            printf ("\\u%04x", (unsigned) *p);
        else
        {
            if (*p == '"' || *p == '\\')
                putchar ('\\');
            putchar (*p);
        }
    }
    putchar ('"');
}

void
print_dates (struct locale l, struct date dates[], int highlighted)
{
    if (l.json)
    {
        putchar ('{');
        for (int i = 0; i < 3; i++)
        {
            struct date d = dates[i];
            printf ("%s\"%s\":{\"year\":%d,\"month\":%d,\"day\":%d}",
                    i ? "," : "", calendars[i], d.year, d.month, d.day);
        }
        printf (",\"weekday\":%d", dates[2].week);
    }
    else
        print_text_dates (l, dates, highlighted);

    if (date_event)
    {
        bool first = true;
        if (l.json)
            printf (",\"events\":[");
        void *context = l.json ? &first : NULL;
        visit_events (l, dates[1], "LH", print_event, context);
        visit_events (l, dates[0], "SH", print_event, context);
        visit_events (l, dates[2], "GC", print_event, context);
        if (l.json)
            putchar (']');
    }
    if (l.json)
        puts ("}");
}

void
print_time (struct locale l, struct time t)
{
    if (l.json)
        printf ("{\"time\":\"%02d:%02d:%02d\",\"offset\":\"%s\"}\n",
                t.hour, t.minute, t.second, t.timezone);
    else
        printf (SET"[ %02i:%02i:%02i  %s ]\n"RST,
                t.hour, t.minute, t.second, t.timezone);
}
