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

int
command_line_options (int argc, char *argv[], struct locale l,
                      struct date d, struct time t)
{
    static const char *const conversion_options[] = { "-sh", "-lh", "-gc" };
    static bool (*const validate[]) (const struct date *) = {
        solar_hijri_check, lunar_hijri_check, gregorian_check
    };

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
            struct date dates[3];
            convert_dates (d, 2, dates);
            print_dates (l, dates, -1);
            displayed = true;
        }
        else if (strcmp (option, "--json") == 0)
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
            struct date input = { 0 };
            if (argc - i <= 3 || !parse_number (argv[i + 1], &input.year)
                    || !parse_number (argv[i + 2], &input.month)
                    || !parse_number (argv[i + 3], &input.day))
            {
                fprintf (stderr, "Option '%s' requires a date in YYYY MM DD form.\n", option);
                return EXIT_FAILURE;
            }
            if (!validate[source] (&input))
            {
                return EXIT_FAILURE;
            }
            struct date dates[3];
            convert_dates (input, source, dates);
            print_dates (l, dates, source);
            displayed = true;
            i += 3;
        }
    }
    if (l.json && !displayed)
    {
        struct date dates[3];
        convert_dates (d, 2, dates);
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

    printf ("Conversion:\n");
    printf ("  -sh YYYY MM DD      convert a Solar Hijri date\n");
    printf ("                          -sh 1405 01 01\n");
    printf ("  -lh YYYY MM DD      convert a Lunar Hijri date\n");
    printf ("                          -lh 1443 12 29\n");
    printf ("  -gc YYYY MM DD      convert a Gregorian date\n");
    printf ("                          -gc 2026 03 20\n");
    printf ("\n");

    printf ("Output (date inputs accept English, Persian and Arabic-Indic digits):\n");
    printf ("  --json              one JSON object per date or time (default: today)\n");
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
