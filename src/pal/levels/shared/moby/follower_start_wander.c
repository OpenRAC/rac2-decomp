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
void follower_start_wander_pal(char *obj)
{
    FlightMotion *vars;

    vars = moby_get_motion_data(obj);
    if (vars == 0)
        return;
    if (vars->target == 0)
        return;
    if (vars->wants_side_offset != 0) {
        SpaceMissionState *p = &g_space_mission_state_l05;
        int one = 1;

        vars->is_attacking = one;
        p->attackers += one;
        if (moby_get_state_value(obj) != 5) {
            follower_set_state(obj, 4);
            vars->side_offset[2] = (rand() & 1) ? -1.0f : 1.0f;
            if (rand() & 1)
                vars->side_offset[1] = -1.0f;
            else
                vars->side_offset[1] = 1.0f;
            vars->has_side_offset = one;
            *(int *)(vars->side_offset) = 0;
            *(int *)(&vars->side_offset[3]) = 0;
        } else {
            follower_set_state(obj, 7);
        }
        vars->state_timer = PAL_FRAMES(math_random_int_range(120, 500));
    } else {
        SpaceMissionState *p = &g_space_mission_state_l05;

        vars->is_attacking = 1;
        p->attackers += 1;
        if (moby_get_state_value(obj) != 5)
            follower_set_state(obj, 4);
        else
            follower_set_state(obj, 7);
        vars->state_timer = PAL_FRAMES(math_random_int_range(120, 500));
        vars->has_side_offset = 0;
    }
}
