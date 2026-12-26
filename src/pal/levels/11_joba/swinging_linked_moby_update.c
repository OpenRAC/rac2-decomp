#include "common.h"
#include "pal_units.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "vector_math.h"

#include "pvars/swinging_linked.h"
#include "structs/moby.h"
extern s32 joba_enemy_is_active(u8 *arg0);
extern u8 g_sound_l11_slot_table[];
extern u8 g_camera_l11_position[];
extern s32 g_hero_control_locked __attribute__((sda));
extern s32 g_hero_l11_input_blocked __attribute__((sda));
extern u8 g_hero_l11_position[];
extern u8 *g_moby_l11_table[] __attribute__((sda));
extern s32 g_current_map_index[] __attribute__((sda));
extern u8 g_moby_group_flags[][16];


/* Steps a seven-state swing, easing the angle at 0xF0 between -90 and -75/-85 degrees, then
   places the linked table entity at this one's position, offset along two of its axes. */
void swinging_linked_moby_update_pal(u8 *moby) {
    f32 up_offset[4], side_offset[4];
    Moby *swing = moby;
    SwingingLinkedVars *vars = swing->pvars;
    Moby *linked = g_moby_l11_table[0] + vars->linked_moby * 256;
    u8 *linked_pos;

    switch (swing->state) {
    case 0:
        moby_set_state(swing, 1, -1);
        break;
    case 1:
        if (flag_is_third_pending_set(linked)) {
            PlayMobySound(0, 0, swing);
            moby_set_state(swing, 2, -1);
        }
        if (g_moby_group_flags[g_current_map_index[0]][swing->mission] & 0x80) {
            swing->rot[0] = fast_subtract_rotations(swing->rot[0], DEG(90));
            moby_set_state(swing, 6, -1);
        }
        break;
    case 2:
        math_step_value_toward_target(swing->rot, &vars->velocity, -DEG(90), 0.000767945f,
                      251.32744f, 349.06592f);
        if (swing->rot[0] <= -DEG(90)) {
            vars->velocity = 0;
            moby_set_state(swing, 3, -1);
            PlayMobySound(1, 0, swing);
        }
        break;
    case 3:
        math_step_value_toward_target(swing->rot, &vars->velocity, -PAL_TO_USA_SPEED(DEG(90)), PAL_ACCEL(DEG(1)),
                      PAL_ACCEL(DEG_PER_SEC_SQ(90)), PAL_SPEED(DEG_PER_SEC(3000)));
        if (swing->rot[0] >= -PAL_TO_USA_SPEED(DEG(90))) {
            vars->velocity = 0;
            moby_set_state(swing, 4, -1);
        }
        break;
    case 4:
        math_step_value_toward_target(swing->rot, &vars->velocity, -DEG(90), PAL_ACCEL(DEG_PER_SEC_SQ(90)),
                      PAL_ACCEL(DEG(10)), PAL_SPEED(PER_SEC(DEG(10000))));
        if (swing->rot[0] <= -DEG(90)) {
            vars->velocity = 0;
            moby_set_state(swing, 5, -1);
            PlayMobySound(1, 0, swing);
        }
        break;
    case 5:
        math_step_value_toward_target(swing->rot, &vars->velocity, -DEG(85), PAL_ACCEL(DEG(1)),
                      PAL_ACCEL(DEG_PER_SEC_SQ(90)), PAL_SPEED(DEG_PER_SEC(3000)));
        if (swing->rot[0] >= -DEG(85)) {
            vars->velocity = 0;
            moby_set_state(swing, 6, -1);
        }
        break;
    case 6:
        math_step_value_toward_target(swing->rot, &vars->velocity, -DEG(90), PAL_ACCEL(DEG_PER_SEC_SQ(90)),
                      PAL_ACCEL(DEG(10)), PAL_SPEED(PER_SEC(DEG(10000))));
        if (swing->rot[0] <= -DEG(90)) {
            vars->velocity = 0;
            moby_set_state(swing, 7, -1);
            PlayMobySound(1, 0, swing);
        }
        break;
    }
    linked_pos = linked->position;
    qcopy(linked_pos, swing->position);
    vec_scale_to_length(up_offset, swing->rot_rows[2], 5.7f);
    FastVecAdd(linked_pos, linked_pos, up_offset);
    vec_scale_to_length(side_offset, swing->rot_rows[1], 0.35f);
    FastVecAdd(linked_pos, linked_pos, side_offset);
}
