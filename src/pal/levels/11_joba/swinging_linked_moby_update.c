#include "common.h"
#include "missions.h"
#include "structs/camera.h"
#include "structs/hero.h"
#include "pal_units.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "vector_math.h"

#include "pvars/swinging_linked.h"
#include "structs/moby.h"
extern Moby *g_moby_pool_start_l11[] __attribute__((sda));
extern s32 g_current_map_index[] __attribute__((sda));
extern u8 g_saved_mission_flags[];

/* Steps a seven-state swing, easing the angle at 0xF0 between -90 and -75/-85 degrees, then
   places the linked table entity at this one's position, offset along two of its axes. */
void swinging_linked_moby_update_pal(u8 *moby_arg) {
    f32 front_offset[4], side_offset[4];
    Moby *moby = moby_arg;
    SwingingLinkedVars *vars = moby->pvars;
    Moby *linked = &g_moby_pool_start_l11[0][vars->linked_moby];
    u8 *pos;

    switch (moby->state) {
    case 0:
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (moby_is_switched_on(linked)) {
            PlayMobySound(0, 0, moby);
            moby_set_state(moby, 2, -1);
        }
        if (MISSION_IS_DONE_ON(g_current_map_index[0], moby->mission)) {
            moby->rot[0] = fast_subtract_rotations(moby->rot[0], DEG(90));
            moby_set_state(moby, 6, -1);
        }
        break;
    case 2:
        math_step_value_toward_target(moby->rot, &vars->velocity, -DEG(90), 0.000767945f,
                      251.32744f, 349.06592f);
        if (moby->rot[0] <= -DEG(90)) {
            vars->velocity = 0;
            moby_set_state(moby, 3, -1);
            PlayMobySound(1, 0, moby);
        }
        break;
    case 3:
        math_step_value_toward_target(moby->rot, &vars->velocity, -PAL_TO_USA_SPEED(DEG(90)), PAL_ACCEL(DEG(1)),
                      PAL_ACCEL(DEG_PER_SEC_SQ(90)), PAL_SPEED(DEG_PER_SEC(3000)));
        if (moby->rot[0] >= -PAL_TO_USA_SPEED(DEG(90))) {
            vars->velocity = 0;
            moby_set_state(moby, 4, -1);
        }
        break;
    case 4:
        math_step_value_toward_target(moby->rot, &vars->velocity, -DEG(90), PAL_ACCEL(DEG_PER_SEC_SQ(90)),
                      PAL_ACCEL(DEG(10)), PAL_SPEED(PER_SEC(DEG(10000))));
        if (moby->rot[0] <= -DEG(90)) {
            vars->velocity = 0;
            moby_set_state(moby, 5, -1);
            PlayMobySound(1, 0, moby);
        }
        break;
    case 5:
        math_step_value_toward_target(moby->rot, &vars->velocity, -DEG(85), PAL_ACCEL(DEG(1)),
                      PAL_ACCEL(DEG_PER_SEC_SQ(90)), PAL_SPEED(DEG_PER_SEC(3000)));
        if (moby->rot[0] >= -DEG(85)) {
            vars->velocity = 0;
            moby_set_state(moby, 6, -1);
        }
        break;
    case 6:
        math_step_value_toward_target(moby->rot, &vars->velocity, -DEG(90), PAL_ACCEL(DEG_PER_SEC_SQ(90)),
                      PAL_ACCEL(DEG(10)), PAL_SPEED(PER_SEC(DEG(10000))));
        if (moby->rot[0] <= -DEG(90)) {
            vars->velocity = 0;
            moby_set_state(moby, 7, -1);
            PlayMobySound(1, 0, moby);
        }
        break;
    }
    pos = linked->position;
    qcopy(pos, moby->position);
    vec_scale_to_length(front_offset, moby->rot_rows[2], 5.7f);
    FastVecAdd(pos, pos, front_offset);
    vec_scale_to_length(side_offset, moby->rot_rows[1], 0.35f);
    FastVecAdd(pos, pos, side_offset);
}
