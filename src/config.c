/* In the name of Allah */
/**
 * @file config.c
 * @copyright (C) 2020-2021 Hossein Sabzehmeidani
 * @license GNU General Public License (GPLv3+)
 */

#include "lahzeh.h"

#include <ctype.h>

static char *
trim (char *text)
{
    while (isspace ((unsigned char) *text))
    {
        text++;
    }
    char *end = text + strlen (text);
    while (end > text && isspace ((unsigned char) end[-1]))
    {
        *--end = '\0';
    }
    return text;
}

static bool
set_value (const char *key, const char *value, struct locale *l)
{
    if (strcmp (key, "digits") == 0)
    {
        if (strcmp (value, "fa") == 0)
            l->digits = DIGITS_FA;
        else if (strcmp (value, "en") == 0)
            l->digits = DIGITS_EN;
        else if (strcmp (value, "auto") == 0)
            l->digits = DIGITS_AUTO;
        else
        {
            fprintf (stderr, "Expected digits to be auto, fa or en.\n");
            return false;
        }
        return true;
    }

    const struct
    {
        const char *key;
        char *destination;
        size_t capacity;
    } settings[] = {
        { "path", path, sizeof path },
        { "dformat", dformat, sizeof dformat },
        { "country", l->country, sizeof l->country },
        { "language", l->language, sizeof l->language },
        { "charset", l->charset, sizeof l->charset },
        { "timezone", l->timezone, sizeof l->timezone }
    };

    for (size_t i = 0; i < sizeof settings / sizeof settings[0]; i++)
    {
        if (strcmp (key, settings[i].key) == 0)
        {
            size_t length = strlen (value);
            if (length == 0 || length >= settings[i].capacity)
            {
                fprintf (stderr, "Invalid length for setting '%s'.\n", key);
                return false;
            }
            if (strcmp (key, "country") == 0 || strcmp (key, "language") == 0)
            {
                if (length != 2 || strspn (value,
                        "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz") != 2)
                {
                    fprintf (stderr, "Setting '%s' requires a two-letter code.\n", key);
                    return false;
                }
            }
            memcpy (settings[i].destination, value, length + 1);
            return true;
        }
    }

    fprintf (stderr, "Unknown setting '%s'.\n", key);
    return false;
}

static bool
config_load (const char *file, struct locale *l)
{
    FILE *stream = fopen (file, "r");
    if (stream == NULL)
    {
        perror (file);
        return false;
    }

    char *buffer = NULL;
    size_t capacity = 0;
    unsigned line_number = 0;
    bool ok = true;

    while (getline (&buffer, &capacity, stream) >= 0)
    {
        line_number++;
        char *line = trim (buffer);
        if (*line == '\0' || *line == '#')
        {
            continue;
        }

        char *separator = strchr (line, '=');
        if (separator != NULL)
        {
            *separator = '\0';
            if (set_value (trim (line), trim (separator + 1), l))
            {
                continue;
            }
        }
        fprintf (stderr, "%s:%u: invalid configuration entry.\n", file, line_number);
        ok = false;
        break;
    }

    if (!feof (stream) && ok)
    {
        fprintf (stderr, "Could not read configuration file '%s'.\n", file);
        ok = false;
    }
    free (buffer);
    fclose (stream);
    return ok;
}

const char *
config_option (const char *option)
{
    static const char *const options[] = {
        "config", "path", "dformat", "country", "language", "charset", "timezone", "digits"
    };

    if (strcmp (option, "-c") == 0)
    {
        return "config";
    }
    if (strcmp (option, "-p") == 0)
    {
        return "path";
    }
    if (strncmp (option, "--", 2) == 0)
    {
        for (size_t i = 0; i < sizeof options / sizeof options[0]; i++)
        {
            if (strcmp (option + 2, options[i]) == 0)
            {
                return options[i];
            }
        }
    }
    return NULL;
}

bool
config_set (int argc, char *argv[], struct locale *l)
{
    for (int i = 1; i < argc; i++)
    {
        if (strcmp (argv[i], "-e") == 0 || strcmp (argv[i], "--event") == 0)
        {
            l->events = true;
            continue;
        }

        if (strcmp (argv[i], "--no-color") == 0)
        {
            l->no_color = true;
            continue;
        }
        if (strcmp (argv[i], "--json") == 0)
        {
            l->json = true;
            continue;
        }
        const char *key = config_option (argv[i]);
        if (key == NULL)
        {
            continue;
        }
        if (i + 1 == argc || argv[i + 1][0] == '-')
        {
            fprintf (stderr, "Option '%s' requires a value.\n", argv[i]);
            return false;
        }

        const char *value = argv[++i];
        bool ok = strcmp (key, "config") == 0
                ? config_load (value, l) : set_value (key, value, l);
        if (!ok)
        {
            return false;
        }
    }
    return true;
}
