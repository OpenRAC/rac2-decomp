#include "common.h"
#include "pvars/swinging.h"
#include "structs/moby.h"

extern f32 FastAddRotations(f32, f32);
extern s32 flag_set_first_pending(u8 *);
extern int PlayMobySound(s32, s32, u8 *);
/* Integer and FP argument banks retain their own order on EE. */
extern f32 math_approach_target_with_direction_mode(f32 *, f32, u8 *, f32, f32, f32, s32);
extern void moby_set_state(u8 *, s32, s32);

/* Turns the object back and forth between two angles, pausing at each end for a couple of seconds, with a turning sound. */
void swinging_update(Moby *moby) {
    SwingingVars *vars = moby->pvars;
    u16 ticks;
    s32 next_ticks;
    u32 state = moby->state;

    switch (state) {
    case 0:
        moby->update_dist = 0xFF;
        vars->start_angle = moby->rot[0];
        vars->goal_angle = FastAddRotations(moby->rot[0], 0.78539824f);
        moby->state = 1;
        moby->state_time = 0;
        return;
    case 1:
        if (flag_set_first_pending(moby))
            PlayMobySound(0, 0, moby);
        math_approach_target_with_direction_mode(moby->rot, vars->goal_angle, (u8 *)vars + 4, 0.00087266474f, 0.00087266474f,
                      0.10471977f, 0);
        ticks = moby->state_time;
        if (ticks < 0x79) {
            next_ticks = ticks + 1;
            break;
        }
        moby_set_state(moby, 3, -1);
        moby->state_time = 0;
        return;
    case 3:
        if (flag_set_first_pending(moby))
            PlayMobySound(0, 0, moby);
        math_approach_target_with_direction_mode(moby->rot, vars->start_angle, (u8 *)vars + 4, 0.00087266474f,
                      0.00087266474f, 0.10471977f, 0);
        ticks = moby->state_time;
        if (ticks < 0x79) {
            next_ticks = ticks + 1;
            break;
        }
        moby_set_state(moby, 1, -1);
        moby->state_time = 0;
        return;
    case 2:
    case 4:
        return;
    default:
        return;
    }
    moby->state_time = next_ticks;
}
