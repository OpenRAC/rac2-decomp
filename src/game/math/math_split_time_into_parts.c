#include "common.h"
#include "structs/space_mission.h"
#include "structs/moby.h"
#include "structs/flight_motion.h"
#include "vector_math.h"


/* follower_get_state: owner ABI/declaration review retained. */
extern FlightMotion *moby_get_motion_data(Moby *owner);

/* scene_get_state_word: owner ABI/declaration review retained. */
extern unsigned int g_scene_state_word;

/* Decomposes a float returned by a bound producer into hours, minutes and hundredths written through three pointer arguments, rounding each step with a bound helper and clamping the last field at 99. */
int math_split_time_into_parts(int value, int *outHours, int *outMinutes, int *outHundredths)
{
    float remaining;
    int hours;
    int hourSeconds;
    int minutes;
    int minuteSeconds;
    int hundredths;

    remaining = IntToFloat(value);
    hours = FloatToInt(remaining * (1.0f / 3600.0f));
    *outHours = hours;
    hourSeconds = FloatToInt((float)hours * 3600.0f);
    remaining = remaining - (float)hourSeconds;
    minutes = FloatToInt(remaining * 0.01666667f);
    *outMinutes = minutes;
    minuteSeconds = FloatToInt((float)minutes * 60.0f);
    remaining = remaining - (float)minuteSeconds;
    hundredths = FloatToInt(remaining * (5.0f / 3.0f));
    hundredths = hundredths > 99 ? 0 : hundredths;
    *outHundredths = hundredths;
    return hundredths;
}


/* Returns the object-specific data pointer of an object, or nothing if it has none. */
FlightMotion *moby_get_motion_data(Moby *a0) {
 if((a0->flags&MOBY_HAS_BLOCKS)==0) return 0;
 return (((s32 *)a0->pvars))[5];
}

/* Returns a saved scene setting. */
unsigned int scene_get_state_word(void)
{
    return g_scene_state_word;
}


extern SpaceMissionState g_space_mission_state;

/* Frees an object's motion slot if it was in use. */
void moby_release_motion_slot(unsigned char *owner)
{
    FlightMotion *data = moby_get_motion_data(owner);
    if (data != 0 && data->is_attacking == 1) {
        data->is_attacking = 0;
        g_space_mission_state.attackers--;
    }
}
