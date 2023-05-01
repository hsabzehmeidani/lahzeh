/* In the name of Allah */
/**
 * @file crescent.c
 * @copyright (C) 2020-2021 Hossein Sabzehmeidani
 * @license GNU General Public License (GPLv3+)
 */

#include "lahzeh.h"

/*****************************************************************************/
/**
 * Crescent Lunar Hijri
 *
 * @since 1.1.0
 */
bool
lunar_hijri_crescent (int year, struct crescent *lhc)
{
    /* IR Country Data */
    static const int crescent_data[][13] =
    {
    { 1421, 29, 29, 30, 29, 29, 29, 30, 30, 30, 30, 29, 30 },
    { 1422, 30, 29, 29, 30, 29, 29, 29, 30, 30, 30, 30, 30 },
    { 1423, 29, 30, 30, 29, 29, 30, 29, 30, 29, 30, 29, 30 },
    { 1424, 30, 29, 30, 29, 30, 29, 30, 29, 30, 29, 30, 29 },
    { 1425, 30, 29, 30, 30, 29, 30, 30, 29, 29, 30, 29, 30 },
    { 1426, 29, 29, 30, 29, 30, 30, 30, 29, 30, 30, 29, 29 },
    { 1427, 30, 29, 29, 30, 29, 30, 30, 30, 29, 30, 29, 30 },
    { 1428, 29, 30, 29, 29, 29, 30, 30, 29, 30, 30, 30, 29 },
    { 1429, 30, 29, 30, 29, 29, 29, 30, 30, 29, 30, 30, 29 },
    { 1430, 30, 30, 29, 29, 30, 29, 30, 29, 29, 30, 30, 29 },
    { 1431, 30, 30, 29, 30, 29, 30, 29, 30, 29, 29, 30, 29 },
    { 1432, 30, 30, 29, 30, 30, 30, 29, 30, 29, 29, 30, 29 },
    { 1433, 29, 30, 29, 30, 30, 30, 29, 30, 29, 30, 29, 30 },
    { 1434, 29, 29, 30, 29, 30, 30, 29, 30, 30, 29, 30, 29 } };

    long row = (long) year - crescent_data[0][0];
    if (row < 0 || (size_t) row >= sizeof crescent_data / sizeof crescent_data[0])
    {
        return false;
    }

    memcpy (lhc->month, &crescent_data[row][1], sizeof lhc->month);
    return true;
}
