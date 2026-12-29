/* In the name of Allah */
/**
 * @file option.c
 * @copyright (C) 2020-2021 Hossein Sabzehmeidani
 * @license GNU General Public License (GPLv3+)
 */

#include "lahzeh.h"

#include <errno.h>
#include <limits.h>

static void option_help (void);

static bool
parse_number (const char *input, int *number)
{
    /* Normalize Persian and Arabic-Indic digits before checked conversion. */
    char normalized[LEN_DIGITS];
    if (input[strspn (input, "0123456789")] != '\0')
    {
        size_t length = 0;
        const unsigned char *cursor = (const unsigned char *) input;
        while (*cursor)
        {
            if (length == sizeof normalized - 1)
                return false;
            if (cursor[0] == 0xdb && cursor[1] >= 0xb0 && cursor[1] <= 0xb9)
            {
                normalized[length++] = '0' + cursor[1] - 0xb0;
                cursor += 2;
            }
            else if (cursor[0] == 0xd9 && cursor[1] >= 0xa0 && cursor[1] <= 0xa9)
            {
                normalized[length++] = '0' + cursor[1] - 0xa0;
                cursor += 2;
            }
            else
                normalized[length++] = *cursor++;
        }
        normalized[length] = '\0';
        input = normalized;
    }
    char *end;
    errno = 0;
    long parsed = strtol (input, &end, 10);
    if (errno == ERANGE || end == input || *end != '\0'
            || parsed < INT_MIN || parsed > INT_MAX)
    {
        return false;
    }
    *number = (int) parsed;
    return true;
}

static bool
read_solar (int argc, char *argv[], int *index, int fields, struct lahzeh_date *date)
{
    int i = *index;
    *date = (struct lahzeh_date) { 1, 1, 1, 0 };
    if (argc - i <= fields || !parse_number (argv[i + 1], &date->year)
            || (fields >= 2 && !parse_number (argv[i + 2], &date->month))
            || (fields == 3 && !parse_number (argv[i + 3], &date->day)))
    {
        fprintf (stderr, "Expected a Solar Hijri %s.\n",
                 fields == 1 ? "year" : fields == 2 ? "year and month" : "date (YYYY MM DD)");
        return false;
    }
    *index += fields;
    return check_date (date, LAHZEH_SOLAR, LAHZEH_IRAN);
}

static bool
solar_query (const char *option, int argc, char *argv[], int *index,
             struct locale l, struct lahzeh_date today)
{
    struct lahzeh_date dates[3];
    convert_dates (today, LAHZEH_GREGORIAN, l.lunar_mode, dates);
    today = dates[LAHZEH_SOLAR];
    struct lahzeh_date input = today;
    bool month = strcmp (option, "--month") == 0;
    bool year = strcmp (option, "--year") == 0;
    bool week = strcmp (option, "--week") == 0;
    const char *next = *index + 1 < argc ? argv[*index + 1] : NULL;
    bool has_value = next && (next[0] != '-' || (next[1] >= '0' && next[1] <= '9')
                              || (unsigned char) next[1] >= 128);
    if (has_value || !(month || year || week))
    {
        int fields = month ? 2 : year ? 1 : 3;
        if (!read_solar (argc, argv, index, fields, &input))
            return false;
    }

    if (month || year)
        print_calendar (l, input.year, year ? 0 : input.month);
    else if (week)
    {
        struct lahzeh_date first = { input.year, 1, 1, 0 };
        convert_dates (first, LAHZEH_SOLAR, l.lunar_mode, dates);
        int offset = (dates[LAHZEH_SOLAR].week + 1) % 7;
        int elapsed = solar_hijri_days (input) - solar_hijri_days (first);
        print_measure (l, "week", 1 + (offset + elapsed) / 7);
    }
    else if (strcmp (option, "--diff") == 0)
    {
        struct lahzeh_date end;
        if (!read_solar (argc, argv, index, 3, &end))
            return false;
        print_measure (l, "days", abs (solar_hijri_days (end) - solar_hijri_days (input)));
    }
    else
    {
        if (solar_hijri_days (input) > solar_hijri_days (today))
        {
            fprintf (stderr, "Birth date is in the future.\n");
            return false;
        }
        bool before_birthday = today.month < input.month
                || (today.month == input.month && today.day < input.day);
        print_measure (l, "age", today.year - input.year - before_birthday);
    }
    return true;
}

int
command_line_options (int argc, char *argv[], struct locale l,
                      struct lahzeh_date d, struct time t)
{
    static const char *const conversion_options[] = { "-sh", "-lh", "-gc" };

    if (argc == 1)
    {
        printf ("Usage: %s [OPTION]...\nTry \"%s --help\" for more options.\n",
                APP_NAME, APP_NAME);
    }

    bool displayed = false;
    for (int i = 1; i < argc; i++)
    {
        const char *option = argv[i];
        if (strcmp (option, "-t") == 0 || strcmp (option, "--time") == 0)
        {
            print_time (l, t);
            displayed = true;
        }
        else if (strcmp (option, "-d") == 0 || strcmp (option, "--date") == 0)
        {
            struct lahzeh_date dates[3];
            convert_dates (d, LAHZEH_GREGORIAN, l.lunar_mode, dates);
            print_dates (l, dates, -1);
            displayed = true;
        }
        else if (strcmp (option, "--tomorrow") == 0 || strcmp (option, "--yesterday") == 0)
        {
            struct lahzeh_date day, dates[3];
            int offset = strcmp (option, "--tomorrow") == 0 ? 1 : -1;
            gregorian_date (gregorian_days (d) + offset, &day);
            convert_dates (day, LAHZEH_GREGORIAN, l.lunar_mode, dates);
            print_dates (l, dates, -1);
            displayed = true;
        }
        else if (strcmp (option, "--holidays") == 0)
        {
            print_holidays (l, d);
            displayed = true;
        }
        else if (strcmp (option, "--month") == 0 || strcmp (option, "--year") == 0
                 || strcmp (option, "--week") == 0 || strcmp (option, "--age") == 0
                 || strcmp (option, "--diff") == 0)
        {
            if (!solar_query (option, argc, argv, &i, l, d))
                return EXIT_FAILURE;
            displayed = true;
        }
        else if (strcmp (option, "--json") == 0 || strcmp (option, "--no-color") == 0)
        {
            continue;
        }
        else if (strcmp (option, "-v") == 0 || strcmp (option, "--version") == 0)
        {
            printf ("%s %s\n", APP_NAME, APP_VERSION);
            return EXIT_SUCCESS;
        }
        else if (strcmp (option, "-h") == 0 || strcmp (option, "--help") == 0)
        {
            option_help ();
            return EXIT_SUCCESS;
        }
        else if (config_option (option) != NULL)
        {
            i++;
        }
        else if (strcmp (option, "-e") != 0 && strcmp (option, "--event") != 0)
        {
            int source = 0;
            while (source < 3 && strcmp (option, conversion_options[source]) != 0)
            {
                source++;
            }
            if (source == 3)
            {
                fprintf (stderr, "Unknown option '%s'. Try --help.\n", option);
                return EXIT_FAILURE;
            }
            struct lahzeh_date input = { 0 };
            if (argc - i <= 3 || !parse_number (argv[i + 1], &input.year)
                    || !parse_number (argv[i + 2], &input.month)
                    || !parse_number (argv[i + 3], &input.day))
            {
                fprintf (stderr, "Option '%s' requires a date in YYYY MM DD form.\n", option);
                return EXIT_FAILURE;
            }
            struct lahzeh_date dates[3];
            if (!lahzeh_convert (source, l.lunar_mode, input, dates))
            {
                check_date (&input, source, l.lunar_mode);
                return EXIT_FAILURE;
            }
            print_dates (l, dates, source);
            displayed = true;
            i += 3;
        }
    }
    if (l.json && !displayed)
    {
        struct lahzeh_date dates[3];
        convert_dates (d, LAHZEH_GREGORIAN, l.lunar_mode, dates);
        print_dates (l, dates, -1);
    }
    return EXIT_SUCCESS;
}

/**
 * Help Option
 *
 * @since 1.0.0
 */
static void
option_help (void)
{
    printf ("In the name of Allah\n");
    printf ("\n");

    printf ("%s %s is a command-line calendar for Solar Hijri, Lunar Hijri, and Gregorian dates.\n",
            APP_NAME,
            APP_VERSION);
    printf ("\n");

    printf ("Usage: %s [OPTION]...\n", APP_NAME);
    printf ("\n");

    printf ("Startup:\n");
    printf ("  -v,  --version      display version\n");
    printf ("  -h,  --help         print this help\n");
    printf ("\n");

    printf ("General:\n");
    printf ("  -t,  --time         display the current time\n");
    printf ("  -d,  --date         display the current date\n");
    printf ("  -e,  --event        include events with date output\n");
    printf ("\n");

    printf ("  --yesterday, --tomorrow  display the adjacent local date\n");
    printf ("  --holidays          holidays in the next 365 days including today\n\n");
    printf ("Solar Hijri queries:\n");
    printf ("  --month [YYYY MM]   month grid (default: current month)\n");
    printf ("  --year [YYYY]       twelve month grids (default: current year)\n");
    printf ("  --week [YYYY MM DD] week number, starting Saturday (default: today)\n");
    printf ("  --age YYYY MM DD    completed years since birth\n");
    printf ("  --diff YYYY MM DD YYYY MM DD   absolute distance in days\n\n");
    printf ("Conversion:\n");
    printf ("  -sh YYYY MM DD      convert a Solar Hijri date\n");
    printf ("                          -sh 1405 01 01\n");
    printf ("  -lh YYYY MM DD      convert a Lunar Hijri date\n");
    printf ("                          -lh 1443 12 29\n");
    printf ("  -gc YYYY MM DD      convert a Gregorian date\n");
    printf ("                          -gc 2026 03 20\n");
    printf ("\n");

    printf ("Output (date inputs accept English, Persian and Arabic-Indic digits):\n");
    printf ("  --no-color          omit terminal escape codes\n");
    printf ("  --json              one JSON object per result (default: today)\n");
    printf ("  --digits MODE       date digits: auto, fa or en\n\n");
    printf ("Configuration:\n");
    printf ("  -c,  --config FILE  specify config file\n");
    printf ("                          /path_to/%s/res/config-startup-file\n", APP_NAME);
    printf ("  -p,  --path FOLDER  set the directory containing res/\n");
    printf ("                          /path_to/%s/\n", APP_NAME);
    printf ("  --dformat  ***      specify date format\n");
    printf ("                          \"YY-M-D\", \"YY/M/D\", \"YY.M.D\"\n");
    printf ("                          \"YYYY-MM-DD\", \"YYYY/MM/DD\", \"YYYY.MM.DD\"\n");
    printf ("                          \"WWW YY-M-D\", \"WWW YY/M/D\", \"WWW YY.M.D\"\n");
    printf ("                          \"WWWW YYYY-MM-DD\", \"WWWW YYYY/MM/DD\",\"WWWW YYYY.MM.DD\"\n");
    printf ("                          \"WWW D MMM YY\", \"WWW DD MMM YYYY\", \"WWWW DD MMMM YYYY\"\n");
    printf ("  --country  **       specify country\n");
    printf ("                          IR, IQ, CN, RU, US\n");
    printf ("  --language **       specify language\n");
    printf ("                          fa, ar, zh, ru, en\n");
    printf ("  --charset  ***      specify charset\n");
    printf ("                          UTF-8\n");
    printf ("  --timezone ***      specify timezone\n");
    printf ("                          Etc/GMT\n");
    printf ("                          Asia/Tehran, Asia/Baghdad\n");
    printf ("                          Asia/Shanghai, Europe/Moscow, America/New_York\n");
    printf ("\n");

    printf ("Report issues at <https://github.com/hsabzehmeidani/lahzeh>\n");
    printf ("Copyright (C) 2020-2021 Hossein Sabzehmeidani <H.Sabzehmeidani@chmail.ir>\n");
    printf ("License GPL-3.0-or-later\n");
}
