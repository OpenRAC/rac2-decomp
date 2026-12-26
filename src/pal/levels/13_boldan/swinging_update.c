#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
extern f32 FastAddRotations(f32, f32);
extern s32 flag_set_first_pending(u8 *);
extern int PlayMobySound(s32, s32, u8 *);
extern f32 math_approach_target_with_direction_mode(f32 *, f32, u8 *, f32, f32, f32, s32);
extern void moby_set_state(u8 *, s32, s32);

/* Swings the object between two angles, pausing 120 frames at each end, with a sound at each swing (PAL: counts the same frames). */
void swinging_update_pal(Moby *moby) {
    u8 *vars = moby->pvars;
    u16 frame_count;
    s32 next_frame_count;
    u32 state = moby->state;

    switch (state) {
    case 0:
        moby->update_dist = 0xFF;
        *(f32 *)(vars + 8) = moby->rot[0];
        *(f32 *)vars = FastAddRotations(moby->rot[0], 0.78539824f);
        moby->state = 1;
        moby->state_time = 0;
        return;
    case 1:
        if (flag_set_first_pending(moby))
            PlayMobySound(0, 0, moby);
        math_approach_target_with_direction_mode(moby->rot, *(f32 *)vars, vars + 4, 0.0012566373f, 0.0012566373f,
                      0.12566373f, 0);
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
        math_approach_target_with_direction_mode(moby->rot, *(f32 *)(vars + 8), vars + 4, 0.0012566373f,
                      0.0012566373f, 0.12566373f, 0);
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
