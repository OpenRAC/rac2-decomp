#include "common.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/math.h"


#include "pvars/patrol_shooter.h"
#include "structs/moby.h"

extern int moby_move_over_ground(char *, char *, char *, int, float, float, float, float);
extern f32 math_approach_target_with_direction_mode(char *, float, float, float, float, char *, int);

/* Turns the actor toward its target and keeps the two angles it stores at +0x470 and
   +0x474 of its state; returns 1 when the actor's state changed. */
int actor_steer_toward_goal_pal(Moby *obj, char *goal, float goal_yaw, float speed_scale, float slow_distance, float turn_rate)
{
    PatrolShooterVars *state = obj->pvars;
    float to_goal[4];
    float step[4];
    float next_pos[4];
    float speed_value = 0.0f;
    float heading;
    float distance;
    float accel;
    int ret = 0;

    FastVecSub(to_goal, (float *)goal, obj->position);
    to_goal[2] = 0.0f;
    distance = FastVecLength(to_goal);
    accel = speed_scale * 0.0012f;
    if (slow_distance < distance) {
        int node_count = state->node_count;

        heading = 0.0f;
        ComputeRegionRouteHeading(obj->position, (int)goal, &heading, state->route_nodes, node_count, &state->route_node,
                          &state->route_next, turn_rate, 0.5f);
        math_approach_target_with_direction_mode(&obj->rot[2], heading, PAL_ACCEL(PER_SEC_SQ(DEG(780))),
                      PAL_ACCEL(PER_SEC_SQ(DEG(780))), PAL_SPEED(DEG_PER_SEC(1020)), &state->brake, 0);
        if (FastDiffRots(obj->rot[2], heading) < DEG(75)) {
            math_step_value_toward_target(&speed_value, &state->step_speed, distance, accel, accel, speed_scale * PAL_SPEED(PER_SEC(1)));
        } else {
            state->step_speed = 0.0f;
        }
    } else {
        math_approach_target_with_direction_mode(&obj->rot[2], goal_yaw, PAL_ACCEL(PER_SEC_SQ(DEG(780))),
                      PAL_ACCEL(PER_SEC_SQ(DEG(780))), PAL_SPEED(DEG_PER_SEC(1020)), &state->brake, 0);
        ApproachValue(&state->step_speed, 0.0f, accel);
        if (state->step_speed == 0.0f) {
            if (FastDiffRots(obj->rot[2], goal_yaw) < DEG(5)) {
                state->brake = 0.0f;
                ret = 1;
            }
        }
    }
    vec_scale_to_length(step, obj->rot_rows, state->step_speed);
    FastVecAdd(next_pos, step, obj->position);
    if (moby_move_over_ground(obj, obj->position, (char *)next_pos, 0, 0.9f, 1.0f, 0.5f,
                     DEG(45)) == 0) {
        state->shots_fired = state->shots_fired + 1;
    }
    /* The counter at +0x5A8 wraps at 0x14, and the actor then reports the change. */
    if (state->shots_fired >= 0x14) {
        state->shots_fired = 0;
        ret = 1;
    }
    return ret;
}
