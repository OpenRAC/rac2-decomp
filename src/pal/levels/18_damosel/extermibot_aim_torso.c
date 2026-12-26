#include "include_asm.h"

#include "common.h"
#include "pvars/extermibot.h"
#include "structs/moby.h"
extern float FastDiffRots(float, float);
extern int moby_step_at_own_position_factor_pal(u8 *, float);
extern int moby_step_at_own_position_pal(u8 *);
extern float math_approach_target_with_direction_mode(void *, float, void *, float, float, float, int);
extern int ComputeRegionRouteHeading(void *, void *, void *, void *, int, void *, void *,
                              float, float);
extern int moby_step_controller_pal(u8 *, void *, float);
extern int moby_turn_toward_target_and_step_pal(u8 *, void *, float);

/* Turns the Extermibot's body and torso part toward its target, depending on which animation it is playing. (PAL version) */
/* A unit of its own: the switch's jump table is this unit's only .rodata. */
void extermibot_aim_torso_pal(Moby *moby) {
    ExtermibotVars *vars = moby->pvars;
    int animation = moby->seq;

    /* The byte is widened before the test, so it never equals -1; retail keeps
       the lbu, li -1, bne and the fallback load all the same. */
    if (animation == -1) animation = moby->next_seq;
    switch (animation) {
    case 1:
        if ((u8 *)vars->target_7C0) qcopy(vars->target_7C0->rot, moby->rot);
        break;
    case 3: case 4: case 5: case 6: case 7:
    case 10: case 11: case 12: case 13: case 14: case 15:
        if (vars->walk_mode == 1) {
            if (FastDiffRots(vars->aim_yaw, moby->rot[2]) > 0.6108652949333191f) {
                moby_step_at_own_position_factor_pal(moby, vars->aim_yaw);
            } else {
                if ((u8 *)vars->target_7C0)
                    math_approach_target_with_direction_mode(&vars->target_7C0->rot[2], vars->aim_yaw, &vars->target_turn_velocity,
                                  0.010053098f, 0.010053098f,
                                  0.25132746f, 0);
                moby_step_at_own_position_pal(moby);
            }
        } else {
            if (vars->walk_mode == 2) moby_step_at_own_position_factor_pal(moby, vars->aim_yaw);
            else moby_step_at_own_position_pal(moby);
            if ((u8 *)vars->target_7C0)
                math_approach_target_with_direction_mode(&vars->target_7C0->rot[2], moby->rot[2], &vars->target_turn_velocity,
                              0.010053098f, 0.010053098f,
                              0.25132746f, 0);
        }
        break;
    case 8: case 9:
        if (vars->route != -1) {
            ComputeRegionRouteHeading(moby->position, vars->target_750, &vars->heading, vars->route_nodes, vars->route_length,
                              &vars->route_node, &vars->route_next, 0.0f, 0.4f);
            moby_step_controller_pal(moby, vars->target_750, vars->heading);
        } else {
            moby_turn_toward_target_and_step_pal(moby, vars->target_750, vars->turn_speed);
        }
        if ((u8 *)vars->target_7C0) {
            if (vars->walk_mode == 1 &&
                FastDiffRots(vars->aim_yaw, moby->rot[2]) < 0.6108652949333191f) {
                math_approach_target_with_direction_mode(&vars->target_7C0->rot[2], vars->aim_yaw, &vars->target_turn_velocity,
                              0.010053098f, 0.010053098f,
                              0.25132746f, 0);
            } else {
                math_approach_target_with_direction_mode(&vars->target_7C0->rot[2], moby->rot[2], &vars->target_turn_velocity,
                              0.010053098f, 0.010053098f,
                              0.25132746f, 0);
            }
        }
        break;
    }
}
