/* In the name of Allah */
/**
 * @file lahzeh.c
 * @copyright (C) 2020-2021 Hossein Sabzehmeidani
 * @license GNU General Public License (GPLv3+)
 */

#include "lahzeh.h"

char path[LEN_PATH] = ".";
char dformat[LEN_FORMAT + 1] = "WWWW DD MMMM YYYY";

int
main (int argc, char *argv[])
{
    struct event_catalog catalogs[3] = { 0 };
    struct locale l = {
        .catalogs = catalogs,
        .country = "IR", .language = "fa", .charset = "UTF-8",
        .timezone = "Asia/Tehran", .digits = DIGITS_AUTO
    };
    if (!config_set (argc, argv, &l))
    {
        return EXIT_FAILURE;
    }
    l.lunar_mode = strcmp (l.country, "IR") == 0 ? LAHZEH_IRAN : LAHZEH_ARITHMETIC;

    char language[LEN_LOCALE + 1];
    snprintf (language, sizeof language, "%s_%s.%s", l.language, l.country, l.charset);
    if (setenv ("LANGUAGE", l.language, 1) != 0 || setenv ("TZ", l.timezone, 1) != 0)
    {
        perror ("Could not configure the environment");
        return EXIT_FAILURE;
    }
    if (setlocale (LC_ALL, language) == NULL)
    {
        setlocale (LC_ALL, "C.UTF-8");
    }
    tzset ();

    char folder[LEN_FILE];
    snprintf (folder, sizeof folder, "%s/res/languages", path);
    bindtextdomain (APP_NAME, folder);
    bind_textdomain_codeset (APP_NAME, "UTF-8");
    textdomain (APP_NAME);

    struct lahzeh_date d;
    struct time t;
    if (!current_datetime (&d, &t))
    {
        fprintf (stderr, "Could not read the local date and time.\n");
        return EXIT_FAILURE;
    }
    int status = command_line_options (argc, argv, l, d, t);
    for (int i = 0; i < 3; i++)
        free (catalogs[i].data);
    return status;
}
