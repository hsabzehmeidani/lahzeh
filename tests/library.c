/* Exercise the public header independently of the CLI and internal headers. */
#include <liblahzeh.h>
#include <assert.h>
#include <limits.h>
#include <stddef.h>

int
main (void)
{
    struct lahzeh_date output[LAHZEH_CALENDAR_COUNT];
    struct lahzeh_date nowruz = { 1405, 1, 1, -1 };
    assert (lahzeh_convert (LAHZEH_SOLAR, LAHZEH_IRAN, nowruz, output));
    assert (output[LAHZEH_GREGORIAN].year == 2026);
    assert (output[LAHZEH_GREGORIAN].month == 3);
    assert (output[LAHZEH_GREGORIAN].day == 21);
    assert (output[LAHZEH_LUNAR].day == 1);
    for (int i = 0; i < LAHZEH_CALENDAR_COUNT; i++)
        assert (output[i].week == 6);

    assert (lahzeh_convert (LAHZEH_GREGORIAN, LAHZEH_ARITHMETIC,
                            output[LAHZEH_GREGORIAN], output));
    assert (output[LAHZEH_LUNAR].day == 2);
    assert (lahzeh_convert (LAHZEH_LUNAR, LAHZEH_IRAN, output[LAHZEH_LUNAR], output));
    assert (output[LAHZEH_SOLAR].day == 2);

    assert (lahzeh_month_length (LAHZEH_SOLAR, LAHZEH_IRAN, 1403, 12) == 30);
    assert (lahzeh_month_length (LAHZEH_LUNAR, LAHZEH_IRAN, 1447, 2) == 30);
    assert (lahzeh_month_length (LAHZEH_LUNAR, LAHZEH_ARITHMETIC, 1447, 2) == 29);
    assert (lahzeh_month_length (LAHZEH_GREGORIAN, LAHZEH_IRAN, 2100, 2) == 28);
    assert (!lahzeh_month_length (LAHZEH_GREGORIAN, LAHZEH_IRAN, INT_MAX, 2));
    assert (!lahzeh_month_length (LAHZEH_SOLAR, LAHZEH_IRAN, 1405, 0));
    assert (!lahzeh_convert (LAHZEH_CALENDAR_COUNT, LAHZEH_IRAN, nowruz, output));
    assert (!lahzeh_convert (LAHZEH_SOLAR, (enum lahzeh_lunar_mode) 42, nowruz, output));
    assert (!lahzeh_convert (LAHZEH_SOLAR, LAHZEH_IRAN, nowruz, NULL));
    struct lahzeh_date invalid = { 1404, 12, 30, 0 };
    assert (!lahzeh_convert (LAHZEH_SOLAR, LAHZEH_IRAN, invalid, output));
    assert (output[LAHZEH_SOLAR].day == 2);
    return 0;
}
