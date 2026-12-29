/* In the name of Allah */
/**
 * @file date.c
 * @copyright (C) 2020-2021 Hossein Sabzehmeidani
 * @license GNU General Public License (GPLv3+)
 */

#include "lahzeh.h"

/*****************************************************************************/
/**
 * Convert Date
 *
 * @since 1.0.0
 */
void
date_convert (const char *c1,
              const char *c2,
              struct date *d)
{
    struct date diff_gc_sh =
    { 622, 3, 22, 5 };
    struct date diff_gc_lh =
    { 622, 7, 19, 5 };
    struct date diff_sh_lh =
    { 1, 4, 27, 5 };

    /* Gregorian -> Solar */
    if (strcmp (c1, "GC") == 0 && strcmp (c2, "SH") == 0)
    {
        solar_hijri_date (gregorian_days (*d)
                          - gregorian_days (diff_gc_sh) + 1, d);
    }

    /* Solar -> Gregorian */
    else if (strcmp (c1, "SH") == 0 && strcmp (c2, "GC") == 0)
    {
        gregorian_date (solar_hijri_days (*d)
                                  + gregorian_days (diff_gc_sh) - 1, d);
    }

    /* Gregorian -> Lunar */
    else if (strcmp (c1, "GC") == 0 && strcmp (c2, "LH") == 0)
    {
        lunar_hijri_date (gregorian_days (*d)
                          - gregorian_days (diff_gc_lh) + 1, d);
    }

    /* Lunar -> Gregorian */
    else if (strcmp (c1, "LH") == 0 && strcmp (c2, "GC") == 0)
    {
        gregorian_date (lunar_hijri_days (*d)
                                  + gregorian_days (diff_gc_lh) - 1, d);
    }

    /* Solar -> Lunar */
    else if (strcmp (c1, "SH") == 0 && strcmp (c2, "LH") == 0)
    {
        lunar_hijri_date (solar_hijri_days (*d)
                          - solar_hijri_days (diff_sh_lh) + 1, d);
    }

    /* Lunar -> Solar */
    else if (strcmp (c1, "LH") == 0 && strcmp (c2, "SH") == 0)
    {
        solar_hijri_date (lunar_hijri_days (*d)
                          + solar_hijri_days (diff_sh_lh) - 1, d);
    }

    else
    {
        d->year = 1;
        d->month = 1;
        d->day = 1;
        d->week = 5;
    }
}
const char *const calendars[] = { "SH", "LH", "GC" };

void
convert_dates (struct date input, int source, struct date dates[3])
{
    for (int i = 0; i < 3; i++)
    {
        dates[i] = input;
        if (i != source)
        {
            date_convert (calendars[source], calendars[i], &dates[i]);
        }
    }
    dates[source].week = dates[(source + 1) % 3].week;
}

/* A signed 32-bit integer requires at most 11 characters, plus the NUL.
 * The localized digits each occupy two bytes in UTF-8. */
static void
format_number (char output[LEN_DIGITS], int width, int number, bool localized)
{
    static const char digits[] = "۰۱۲۳۴۵۶۷۸۹";
    char ascii[16];
    snprintf (ascii, sizeof ascii, "%0*d", width, number);

    char *next = output;
    for (const char *p = ascii; *p != '\0'; p++)
    {
        if (localized && *p >= '0' && *p <= '9')
        {
            memcpy (next, digits + 2 * (*p - '0'), 2);
            next += 2;
        }
        else
        {
            *next++ = *p;
        }
    }
    *next = '\0';
}

/*****************************************************************************/
/**
 * Format a date for display
 *
 * @since 1.0.0
 */
void
format_date (struct locale l, struct date d, const char *c, const char *f,
             char output[LEN_PRINT])
{
    struct mwname mw;

    if (strcmp (c, "SH") == 0)
    {
        mw.mon[0] = _("Far");
        mw.mon[1] = _("Ord");
        mw.mon[2] = _("Kho");
        mw.mon[3] = _("Tir");
        mw.mon[4] = _("Mor");
        mw.mon[5] = _("Sha");
        mw.mon[6] = _("Meh");
        mw.mon[7] = _("Aba");
        mw.mon[8] = _("Aza");
        mw.mon[9] = _("Dey");
        mw.mon[10] = _("Bah");
        mw.mon[11] = _("Esf");

        mw.month[0] = _("Farvardin");
        mw.month[1] = _("Ordibehesht");
        mw.month[2] = _("Khordad");
        mw.month[3] = _("Tir");
        mw.month[4] = _("Mordad");
        mw.month[5] = _("Shahrivar");
        mw.month[6] = _("Mehr");
        mw.month[7] = _("Aban");
        mw.month[8] = _("Azar");
        mw.month[9] = _("Dey");
        mw.month[10] = _("Bahman");
        mw.month[11] = _("Esfand");

        mw.wee[0] = _("Ye");
        mw.wee[1] = _("Do");
        mw.wee[2] = _("Se");
        mw.wee[3] = _("Ch");
        mw.wee[4] = _("Pa");
        mw.wee[5] = _("Jo");
        mw.wee[6] = _("Sh");

        mw.week[0] = _("YekShanbeh");
        mw.week[1] = _("DoShanbeh");
        mw.week[2] = _("SehShanbeh");
        mw.week[3] = _("ChaharShanbeh");
        mw.week[4] = _("PanjShanbeh");
        mw.week[5] = _("Jomeh");
        mw.week[6] = _("Shanbeh");
    }

    else if (strcmp (c, "LH") == 0)
    {
        mw.mon[0] = _("Muh");
        mw.mon[1] = _("Saf");
        mw.mon[2] = _("RaA");
        mw.mon[3] = _("RaT");
        mw.mon[4] = _("JuA");
        mw.mon[5] = _("JuT");
        mw.mon[6] = _("Raj");
        mw.mon[7] = _("Sha");
        mw.mon[8] = _("Ram");
        mw.mon[9] = _("Shw");
        mw.mon[10] = _("ZiQ");
        mw.mon[11] = _("ZiH");

        mw.month[0] = _("Muharram");
        mw.month[1] = _("Safar");
        mw.month[2] = _("Rabi-alAwwal");
        mw.month[3] = _("Rabi-athThani");
        mw.month[4] = _("Jumada-alAwwal");
        mw.month[5] = _("Jumada-athThani");
        mw.month[6] = _("Rajab");
        mw.month[7] = _("Shaban");
        mw.month[8] = _("Ramadan");
        mw.month[9] = _("Shawwal");
        mw.month[10] = _("Zi-alQadah");
        mw.month[11] = _("Zi-alHijjah");

        mw.wee[0] = _("Ah");
        mw.wee[1] = _("It");
        mw.wee[2] = _("Th");
        mw.wee[3] = _("Ar");
        mw.wee[4] = _("Kh");
        mw.wee[5] = _("Ju");
        mw.wee[6] = _("Sa");

        mw.week[0] = _("alAhad");
        mw.week[1] = _("alIthnayn");
        mw.week[2] = _("alThulatha");
        mw.week[3] = _("alArbia");
        mw.week[4] = _("alKhamis");
        mw.week[5] = _("alJumah");
        mw.week[6] = _("asSabt");
    }

    else
    {
        mw.mon[0] = _("Jan");
        mw.mon[1] = _("Feb");
        mw.mon[2] = _("Mar");
        mw.mon[3] = _("Apr");
        mw.mon[4] = _("May");
        mw.mon[5] = _("Jun");
        mw.mon[6] = _("Jul");
        mw.mon[7] = _("Aug");
        mw.mon[8] = _("Sep");
        mw.mon[9] = _("Oct");
        mw.mon[10] = _("Nov");
        mw.mon[11] = _("Dec");

        mw.month[0] = _("January");
        mw.month[1] = _("February");
        mw.month[2] = _("March");
        mw.month[3] = _("April");
        mw.month[4] = _("May");
        mw.month[5] = _("June");
        mw.month[6] = _("July");
        mw.month[7] = _("August");
        mw.month[8] = _("September");
        mw.month[9] = _("October");
        mw.month[10] = _("November");
        mw.month[11] = _("December");

        mw.wee[0] = _("Su");
        mw.wee[1] = _("Mo");
        mw.wee[2] = _("Tu");
        mw.wee[3] = _("We");
        mw.wee[4] = _("Th");
        mw.wee[5] = _("Fr");
        mw.wee[6] = _("Sa");

        mw.week[0] = _("Sunday");
        mw.week[1] = _("Monday");
        mw.week[2] = _("Tuesday");
        mw.week[3] = _("Wednesday");
        mw.week[4] = _("Thursday");
        mw.week[5] = _("Friday");
        mw.week[6] = _("Saturday");
    }

    char YYYY[LEN_DIGITS], YY[LEN_DIGITS], MM[LEN_DIGITS];
    char M[LEN_DIGITS], DD[LEN_DIGITS], D[LEN_DIGITS];
    bool local_digits = (strcmp (l.language, "fa") == 0 && strcmp (c, "SH") == 0)
            || (strcmp (l.language, "ar") == 0 && strcmp (c, "LH") == 0);

    if (l.digits != DIGITS_AUTO)
    {
        local_digits = l.digits == DIGITS_FA;
    }
    format_number (YYYY, 4, d.year, local_digits);
    format_number (YY, 2, d.year % 100, local_digits);
    format_number (MM, 2, d.month, local_digits);
    format_number (M, 1, d.month, local_digits);
    format_number (DD, 2, d.day, local_digits);
    format_number (D, 1, d.day, local_digits);

    if (strcmp (f, "YY-M-D") == 0)
    {
        snprintf (output, LEN_PRINT, "%s-%s-%s", YY, M, D);
    }
    else if (strcmp (f, "YY/M/D") == 0)
    {
        snprintf (output, LEN_PRINT, "%s/%s/%s", YY, M, D);
    }
    else if (strcmp (f, "YY.M.D") == 0)
    {
        snprintf (output, LEN_PRINT, "%s.%s.%s", YY, M, D);
    }
    else if (strcmp (f, "YY M D") == 0)
    {
        snprintf (output, LEN_PRINT, "%s %s %s", YY, M, D);
    }

    else if (strcmp (f, "YYYY-MM-DD") == 0)
    {
        snprintf (output, LEN_PRINT, "%s-%s-%s", YYYY, MM, DD);
    }
    else if (strcmp (f, "YYYY/MM/DD") == 0)
    {
        snprintf (output, LEN_PRINT, "%s/%s/%s", YYYY, MM, DD);
    }
    else if (strcmp (f, "YYYY.MM.DD") == 0)
    {
        snprintf (output, LEN_PRINT, "%s.%s.%s", YYYY, MM, DD);
    }
    else if (strcmp (f, "YYYY MM DD") == 0)
    {
        snprintf (output, LEN_PRINT, "%s %s %s", YYYY, MM, DD);
    }

    else if (strcmp (f, "WWW YY-M-D") == 0)
    {
        snprintf (output, LEN_PRINT, "%s %s-%s-%s", mw.wee[d.week], YY, M, D);
    }
    else if (strcmp (f, "WWW YY/M/D") == 0)
    {
        snprintf (output, LEN_PRINT, "%s %s/%s/%s", mw.wee[d.week], YY, M, D);
    }
    else if (strcmp (f, "WWW YY.M.D") == 0)
    {
        snprintf (output, LEN_PRINT, "%s %s.%s.%s", mw.wee[d.week], YY, M, D);
    }
    else if (strcmp (f, "WWW YY M D") == 0)
    {
        snprintf (output, LEN_PRINT, "%s %s %s %s", mw.wee[d.week], YY, M, D);
    }

    else if (strcmp (f, "WWWW YYYY-MM-DD") == 0)
    {
        snprintf (output, LEN_PRINT, "%s %s-%s-%s", mw.week[d.week], YYYY, MM, DD);
    }
    else if (strcmp (f, "WWWW YYYY/MM/DD") == 0)
    {
        snprintf (output, LEN_PRINT, "%s %s/%s/%s", mw.week[d.week], YYYY, MM, DD);
    }
    else if (strcmp (f, "WWWW YYYY.MM.DD") == 0)
    {
        snprintf (output, LEN_PRINT, "%s %s.%s.%s", mw.week[d.week], YYYY, MM, DD);
    }
    else if (strcmp (f, "WWWW YYYY MM DD") == 0)
    {
        snprintf (output, LEN_PRINT, "%s %s %s %s", mw.week[d.week], YYYY, MM, DD);
    }

    else if (strcmp (f, "WWW D MMM YY") == 0)
    {
        snprintf (output, LEN_PRINT,
                 "%s %s %s %s",
                 mw.wee[d.week],
                 D,
                 mw.mon[d.month - 1],
                 YY);
    }
    else if (strcmp (f, "WWW DD MMM YYYY") == 0)
    {
        snprintf (output, LEN_PRINT,
                 "%s %s %s %s",
                 mw.wee[d.week],
                 DD,
                 mw.mon[d.month - 1],
                 YYYY);
    }
    else if (strcmp (f, "WWWW DD MMMM YYYY") == 0)
    {
        snprintf (output, LEN_PRINT,
                 "%s %s %s %s",
                 mw.week[d.week],
                 DD,
                 mw.month[d.month - 1],
                 YYYY);
    }

    else
    {
        snprintf (output, LEN_PRINT, "%s%s%s", YYYY, MM, DD);
    }
}
