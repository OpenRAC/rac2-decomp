#include "common.h"
#include "structs/flight_motion.h"
#include "pal_units.h"
#include "vector_math.h"

/* math_split_time_into_parts_pal, the PAL copy of math_split_time_into_parts: the same C, where expr 0.00027777778f becomes 0.00033333333f; lit 5.0f becomes 6.0f; rename func_00283CE0_6 becomes IntToFloat; rename func_00283CF0_9 becomes FloatToInt. */


/* follower_get_state: owner ABI/declaration review retained. */
extern FlightMotion *moby_get_motion_data(unsigned char *owner);

/* scene_get_state_word: owner ABI/declaration review retained. */
/* Decomposes a float returned by a bound producer into hours, minutes and hundredths written through three pointer arguments, rounding each step with a bound helper and clamping the last field at 99. */
int math_split_time_into_parts_pal(int value, int *out_hours, int *out_minutes, int *out_hundredths)
{
    float remaining;
    int hours;
    int hour_seconds;
    int minutes;
    int minute_seconds;
    int hundredths;

    remaining = IntToFloat(value);
    hours = FloatToInt(remaining * (0.00033333333f));
    *out_hours = hours;
    hour_seconds = FloatToInt((float)hours * 3000.0f);
    remaining = remaining - (float)hour_seconds;
    minutes = FloatToInt(remaining * 0.02f);
    *out_minutes = minutes;
    minute_seconds = FloatToInt((float)minutes * 50.0f);
    remaining = remaining - (float)minute_seconds;
    hundredths = FloatToInt(remaining * (PAL_SPEED(5.0f) / 3.0f));
    hundredths = hundredths > 99 ? 0 : hundredths;
    *out_hundredths = hundredths;
    return hundredths;
}

FlightMotion *moby_get_motion_data(u8 *a0);
