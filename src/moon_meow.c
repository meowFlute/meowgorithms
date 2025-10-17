#include "moon_meow.h"

#include <time.h> /* struct tm */

MoonPhaseInfoType meow_get_moon_info(struct tm time)
{
    MoonPhaseEnumType moon_phase = NEW_MOON;
    MoonPhaseInfoType moon_info = {moon_phase, 1.0F};

    /* calculate something */

    return moon_info;
}

MoonPhaseEnumType meow_get_moon_phase(struct tm time)
{
    MoonPhaseEnumType moon_phase = NEW_MOON;

    /* calculate something */

    return moon_phase;
}

float meow_get_moon_illumination(struct tm time)
{
    /* calculate something */

    return 1.0F;
}
