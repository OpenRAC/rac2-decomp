#include "common.h"
#include "pal_units.h"
#include "game/audio.h"
#include "game/math.h"
#include "game/moby.h"


#include "pvars/secret_door.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
extern u8 *g_moby_list_start MACRO_ADDR;
extern void matrix_mul_vec3(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern char g_hero_prev_position[];
extern float vec_distance_xy(void *, void *);
extern void FastVecScale(float, void *, void *);

/* Slides the door open while the hero or buddy is near its switch, and closes it again a moment after they leave (PAL: 50 Hz timings). */
void secret_door_update_pal(Moby *moby)
{
    SecretDoorVars *vars = moby->pvars;
    int state = moby->state;
    f32 open_offset[4];

    switch (state) {
    case 0:
        qcopy(vars->closed_position, moby->position);
        moby_set_state(moby, 1, -1);
        moby->update_dist = 0x7F;
        break;
    case 1:
        if (vec_distance_xy(moby->position, g_moby_list_start + (vars->linked_moby << 8) + 0x10) < 5.0f) {
            vars->closes_behind = state;
            vars->open_delay = 0x32;
        } else if ((IsPointInCuboid(g_hero.motion.pos, vars->cuboid_index) && vars->closes_behind != 0) ||
                   (IsPointInCuboid(g_hero_prev_position, vars->cuboid_index) && vars->closes_behind != 0)) {
            vars->open_delay = 0x32;
        }
        if (fast_dec_word_timer(&vars->open_delay))
            math_step_value_toward_target(&vars->open_amount, &vars->open_speed, 0.0f, PAL_ACCEL(PER_SEC_SQ(2)), PAL_ACCEL(PER_SEC_SQ(2)), PAL_SPEED(PER_SEC(4)));
        else
            math_step_value_toward_target(&vars->open_amount, &vars->open_speed, 1.0f, PAL_ACCEL(PER_SEC_SQ(2)), PAL_ACCEL(PER_SEC_SQ(2)), PAL_SPEED(PER_SEC(4)));
        if (vars->open_speed != 0.0f) {
            *(VecQuad *)open_offset = 0;
            open_offset[0] = 1.0f;
            open_offset[2] = 3.0f;
            matrix_mul_vec3(open_offset, open_offset, moby->rot_rows);
            FastVecScale(vars->open_amount, open_offset, open_offset);
            FastVecAdd(moby->position, vars->closed_position, open_offset);
            if (vars->frames % 120 == 0)
                PlayMobySound(0, 0, (s32)moby);
            vars->frames++;
        } else {
            vars->frames = 0;
        }
        break;
    }
}
