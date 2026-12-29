#include "lahzeh.h"

static void
print_text_dates (struct locale l, struct lahzeh_date dates[], int highlighted)
{
    const char *bold = l.no_color ? "" : SET;
    const char *reset = l.no_color ? "" : RST;
    const char *color = l.no_color ? "" : CLR;
    printf ("%s[", bold);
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
            printf ("> %s%s%s%s <", color, formatted, reset, bold);
        }
        else
        {
            printf (" %s", formatted);
        }
    }
    printf (" ]\n%s", reset);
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
print_dates (struct locale l, struct lahzeh_date dates[], int highlighted)
{
    if (l.json)
    {
        putchar ('{');
        for (int i = 0; i < 3; i++)
        {
            struct lahzeh_date d = dates[i];
            printf ("%s\"%s\":{\"year\":%d,\"month\":%d,\"day\":%d}",
                    i ? "," : "", calendars[i], d.year, d.month, d.day);
        }
        printf (",\"weekday\":%d", dates[2].week);
    }
    else
        print_text_dates (l, dates, highlighted);

    if (l.events)
    {
        bool first = true;
        if (l.json)
            printf (",\"events\":[");
        void *context = l.json ? &first : NULL;
        visit_events (l, dates[1], 1, print_event, context);
        visit_events (l, dates[0], 0, print_event, context);
        visit_events (l, dates[2], 2, print_event, context);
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
        printf ("%s[ %02i:%02i:%02i  %s ]\n%s", l.no_color ? "" : SET,
                t.hour, t.minute, t.second, t.timezone, l.no_color ? "" : RST);
}

static bool
solar_digits (struct locale l)
{
    return l.digits == DIGITS_FA
            || (l.digits == DIGITS_AUTO && strcmp (l.language, "fa") == 0);
}

void
print_measure (struct locale l, const char *name, int number)
{
    if (l.json)
    {
        printf ("{\"%s\":%d}\n", name, number);
        return;
    }
    char value[LEN_DIGITS];
    format_number (value, 1, number, solar_digits (l));
    printf ("%s: %s\n", name, value);
}

static void
print_month (struct locale l, int year, int month)
{
    struct lahzeh_date first = { year, month, 1, 0 };
    int length = solar_hijri_month_length (year, month);
    if (l.json)
    {
        for (int day = 1; day <= length; day++)
        {
            struct lahzeh_date dates[3];
            convert_dates ((struct lahzeh_date) { year, month, day, 0 }, LAHZEH_SOLAR, l.lunar_mode, dates);
            print_dates (l, dates, -1);
        }
        return;
    }

    struct lahzeh_date dates[3];
    convert_dates (first, LAHZEH_SOLAR, l.lunar_mode, dates);
    int offset = (dates[LAHZEH_SOLAR].week + 1) % 7;
    char y[LEN_DIGITS], m[LEN_DIGITS];
    bool localized = solar_digits (l);
    format_number (y, 4, year, localized);
    format_number (m, 2, month, localized);
    printf ("       %s/%s\n Sa Su Mo Tu We Th Fr\n", y, m);
    printf ("%*s", offset * 3, "");
    for (int day = 1; day <= length; day++)
    {
        char value[LEN_DIGITS];
        format_number (value, 1, day, localized);
        printf ("%s%s", day < 10 ? "  " : " ", value);
        if ((offset + day) % 7 == 0 || day == length)
            putchar ('\n');
    }
}

void
print_calendar (struct locale l, int year, int month)
{
    if (month)
    {
        print_month (l, year, month);
        return;
    }
    for (int current = 1; current <= 12; current++)
    {
        if (current > 1 && !l.json)
            putchar ('\n');
        print_month (l, year, current);
    }
}

static void
check_holiday (const char *text, void *context)
{
    bool *holiday = context;
    if (strstr (text, "تعطیل"))
        *holiday = true;
}

void
print_holidays (struct locale l, struct lahzeh_date today)
{
    int start = gregorian_days (today);
    l.events = true;
    for (int offset = 0; offset < 365; offset++)
    {
        struct lahzeh_date day, dates[3];
        gregorian_date (start + offset, &day);
        convert_dates (day, LAHZEH_GREGORIAN, l.lunar_mode, dates);
        bool holiday = false;
        for (int i = 0; i < 3 && !holiday; i++)
            visit_events (l, dates[i], i, check_holiday, &holiday);
        if (holiday)
            print_dates (l, dates, -1);
    }
}
