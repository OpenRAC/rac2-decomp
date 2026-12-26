#include "common.h"
#include "structs/moby.h"
#include "pvars/extermibot.h"

extern float FastDiffRots(float, float);
extern int moby_step_at_own_position_factor(u8 *, float);
extern int moby_step_at_own_position(u8 *);
extern float math_approach_target_with_direction_mode(void *, float, void *, float, float, float, int);
extern int ComputeRegionRouteHeading(void *, void *, void *, void *, int, void *, void *,
                              float, float);
extern int moby_step_controller(u8 *, void *, float);
extern int moby_turn_toward_target_and_step(u8 *, void *, float);


/* A unit of its own: the switch's jump table is this unit's only .rodata. */
/* Turns the Extermibot's body and torso part toward its target, depending on which animation it is playing. */
void extermibot_aim_torso(Moby *moby) {
    ExtermibotVars *vars = moby->pvars;
    int animation = moby->seq;

    /* The byte is widened before the test, so it never equals -1; retail keeps
       the lbu, li -1, bne and the fallback load all the same. */
    if (animation == -1) animation = moby->next_seq;
    switch (animation) {
    case 1:
        if ((void *)vars->target_7C0) qcopy(((u8 *)(void *)vars->target_7C0) + 0xF0, moby->rot);
        break;
    case 3: case 4: case 5: case 6: case 7:
    case 10: case 11: case 12: case 13: case 14: case 15:
        if (vars->unk_808 == 1) {
            if (FastDiffRots(vars->unk_7A4, moby->rot[2]) > 0.6108652949333191f) {
                moby_step_at_own_position_factor(moby, vars->unk_7A4);
            } else {
                if ((void *)vars->target_7C0)
                    math_approach_target_with_direction_mode(((u8 *)(void *)vars->target_7C0) + 0xF8, vars->unk_7A4, (u8 *)vars + 0x7CC,
                                  0.006981317885220051f, 0.006981317885220051f,
                                  0.20943955f, 0);
                moby_step_at_own_position(moby);
            }
        } else {
            if (vars->unk_808 == 2) moby_step_at_own_position_factor(moby, vars->unk_7A4);
            else moby_step_at_own_position(moby);
            if ((void *)vars->target_7C0)
                math_approach_target_with_direction_mode(((u8 *)(void *)vars->target_7C0) + 0xF8, moby->rot[2], (u8 *)vars + 0x7CC,
                              0.006981317885220051f, 0.006981317885220051f,
                              0.20943955f, 0);
        }
        break;
    case 8: case 9:
        if (vars->unk_7D4 != -1) {
            ComputeRegionRouteHeading(moby->position, vars->target_750, &vars->heading, (u8 *)vars + 0x210, vars->unk_780,
                              (u8 *)vars + 0x78C, (u8 *)vars + 0x7D8, 0.0f, 0.4f);
            moby_step_controller(moby, vars->target_750, vars->heading);
        } else {
            moby_turn_toward_target_and_step(moby, vars->target_750, vars->unk_7A0);
        }
        if ((void *)vars->target_7C0) {
            if (vars->unk_808 == 1 &&
                FastDiffRots(vars->unk_7A4, moby->rot[2]) < 0.6108652949333191f) {
                math_approach_target_with_direction_mode(((u8 *)(void *)vars->target_7C0) + 0xF8, vars->unk_7A4, (u8 *)vars + 0x7CC,
                              0.006981317885220051f, 0.006981317885220051f,
                              0.20943955f, 0);
            } else {
                math_approach_target_with_direction_mode(((u8 *)(void *)vars->target_7C0) + 0xF8, moby->rot[2], (u8 *)vars + 0x7CC,
                              0.006981317885220051f, 0.006981317885220051f,
                              0.20943955f, 0);
            }
        }
        break;
    }
}
