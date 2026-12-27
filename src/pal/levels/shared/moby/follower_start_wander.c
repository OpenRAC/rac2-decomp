#include "common.h"
#include "structs/space_mission.h"
#include "pal_frames.h"
#include "game/moby.h"
#include "vector_math.h"
#include "structs/flight_motion.h"
#include "game/math.h"

extern SpaceMissionState g_space_mission_state_l05;
extern SpaceMissionState g_space_mission_state_l05;

/* looks up an object, then sets flags, arms a stored value and calls one of two helper pairs before building a timer */
void follower_start_wander_pal(char *moby)
{
    FlightMotion *motion;

    motion = moby_get_flight_motion(moby);
    if (motion == 0)
        return;
    if (motion->target == 0)
        return;
    if (motion->wants_side_offset != 0) {
        SpaceMissionState *challenge_state = &g_space_mission_state_l05;
        int one = 1;

        motion->is_attacking = one;
        challenge_state->attackers += one;
        if (moby_get_state_value(moby) != 5) {
            follower_set_state(moby, 4);
            motion->side_offset[2] = (rand() & 1) ? -1.0f : 1.0f;
            if (rand() & 1)
                motion->side_offset[1] = -1.0f;
            else
                motion->side_offset[1] = 1.0f;
            motion->has_side_offset = one;
            *(int *)(motion->side_offset) = 0;
            *(int *)(&motion->side_offset[3]) = 0;
        } else {
            follower_set_state(moby, 7);
        }
        motion->state_timer = PAL_FRAMES(math_random_int_range(120, 500));
    } else {
        SpaceMissionState *challenge_state = &g_space_mission_state_l05;

        motion->is_attacking = 1;
        challenge_state->attackers += 1;
        if (moby_get_state_value(moby) != 5)
            follower_set_state(moby, 4);
        else
            follower_set_state(moby, 7);
        motion->state_timer = PAL_FRAMES(math_random_int_range(120, 500));
        motion->has_side_offset = 0;
    }
}
