#ifndef MOON_MEOW_H
#define MOON_MEOW_H

/* we'll simplify things by using struct tm */
#include <time.h>

/* return types */
typedef enum
{
    NEW_MOON,
    WAXING_CRESCENT,
    FIRST_QUARTER,
    WAXING_GIBBOUS,
    FULL_MOON,
    WANING_GIBBOUS,
    THIRD_QUARTER,
    WANING_CRESCENT
} MoonPhaseEnumType;

typedef struct
{
    MoonPhaseEnumType moon_phase; /* current phase of the moon */
    float moon_illumination_pct;  /* illumination percent 0.0 - 1.0 */
} MoonPhaseInfoType;

/* get raw phase and illumination percentage */
MoonPhaseInfoType meow_get_moon_info(struct tm time);

/* get either individually */
/* get moon phase */
MoonPhaseEnumType meow_get_moon_phase(struct tm time);
/* percent illuminated 0.0 - 1.0 */
float meow_get_moon_illumination(struct tm time);

#endif /* MOON_MEOW_H */
