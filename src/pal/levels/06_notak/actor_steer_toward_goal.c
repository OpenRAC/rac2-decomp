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
int actor_steer_toward_goal_pal(Moby *moby, char *goal, float default_yaw, float speed_scale, float slow_distance, float turn_rate)
{
    PatrolShooterVars *vars = moby->pvars;
    float to_goal[4];
    float step[4];
    float next_pos[4];
    float speed_value = 0.0f;
    float desired_yaw;
    float distance;
    float accel_step;
    int changed = 0;

    FastVecSub(to_goal, (float *)goal, moby->position);
    to_goal[2] = 0.0f;
    distance = FastVecLength(to_goal);
    accel_step = speed_scale * 0.0012f;
    if (slow_distance < distance) {
        int path_count = vars->node_count;

        desired_yaw = 0.0f;
        ComputeRegionRouteHeading(moby->position, (int)goal, &desired_yaw, vars->route_nodes, path_count, &vars->route_node,
                          &vars->route_next, turn_rate, 0.5f);
        math_approach_target_with_direction_mode(&moby->rot[2], desired_yaw, PAL_ACCEL(PER_SEC_SQ(DEG(780))),
                      PAL_ACCEL(PER_SEC_SQ(DEG(780))), PAL_SPEED(DEG_PER_SEC(1020)), &vars->brake, 0);
        if (FastDiffRots(moby->rot[2], desired_yaw) < DEG(75)) {
            math_step_value_toward_target(&speed_value, &vars->step_speed, distance, accel_step, accel_step, speed_scale * PAL_SPEED(PER_SEC(1)));
        } else {
            vars->step_speed = 0.0f;
        }
    } else {
        math_approach_target_with_direction_mode(&moby->rot[2], default_yaw, PAL_ACCEL(PER_SEC_SQ(DEG(780))),
                      PAL_ACCEL(PER_SEC_SQ(DEG(780))), PAL_SPEED(DEG_PER_SEC(1020)), &vars->brake, 0);
        ApproachValue(&vars->step_speed, 0.0f, accel_step);
        if (vars->step_speed == 0.0f) {
            if (FastDiffRots(moby->rot[2], default_yaw) < DEG(5)) {
                vars->brake = 0.0f;
                changed = 1;
            }
        }
    }
    vec_scale_to_length(step, moby->rot_rows, vars->step_speed);
    FastVecAdd(next_pos, step, moby->position);
    if (moby_move_over_ground(moby, moby->position, (char *)next_pos, 0, 0.9f, 1.0f, 0.5f,
                     DEG(45)) == 0) {
        vars->shots_fired = vars->shots_fired + 1;
    }
    /* The counter at +0x5A8 wraps at 0x14, and the actor then reports the change. */
    if (vars->shots_fired >= 0x14) {
        vars->shots_fired = 0;
        changed = 1;
    }
    return changed;
}
