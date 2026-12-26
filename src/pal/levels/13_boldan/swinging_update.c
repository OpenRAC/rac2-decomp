#include "common.h"
#include "pal_units.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "game/moby.h"
#include "vector_math.h"

#include "pvars/swinging.h"
#include "structs/moby.h"
extern f32 math_approach_target_with_direction_mode(f32 *, f32, u8 *, f32, f32, f32, s32);

/* Swings the object between two angles, pausing 120 frames at each end, with a sound at each swing (PAL: counts the same frames). */
void swinging_update_pal(Moby *moby) {
    SwingingVars *vars = moby->pvars;
    u16 frame_count;
    s32 next_frame_count;
    u32 state = moby->state;

    switch (state) {
    case 0:
        moby->update_dist = 0xFF;
        vars->start_angle = moby->rot[0];
        vars->goal_angle = FastAddRotations(moby->rot[0], DEG(45));
        moby->state = 1;
        moby->state_time = 0;
        return;
    case 1:
        if (flag_set_first_pending(moby))
            PlayMobySound(0, 0, moby);
        math_approach_target_with_direction_mode(moby->rot, vars->goal_angle, (u8 *)vars + 4, PAL_ACCEL(DEG_PER_SEC(3)), PAL_ACCEL(DEG_PER_SEC(3)),
                      PAL_SPEED(PER_SEC(DEG(360))), 0);
        frame_count = moby->state_time;
        if (frame_count < 0x79) {
            next_frame_count = frame_count + 1;
            break;
        }
        moby_set_state(moby, 3, -1);
        moby->state_time = 0;
        return;
    case 3:
        if (flag_set_first_pending(moby))
            PlayMobySound(0, 0, moby);
        math_approach_target_with_direction_mode(moby->rot, vars->start_angle, (u8 *)vars + 4, PAL_ACCEL(DEG_PER_SEC(3)),
                      PAL_ACCEL(DEG_PER_SEC(3)), PAL_SPEED(PER_SEC(DEG(360))), 0);
        frame_count = moby->state_time;
        if (frame_count < 0x79) {
            next_frame_count = frame_count + 1;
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
    moby->state_time = next_frame_count;
}
