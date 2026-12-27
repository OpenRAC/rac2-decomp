#include "common.h"
#include "pal_units.h"
#include "pvars/collectable_pickup.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/render.h"

extern u8 g_map_visited_flags[] __attribute__((sda));
extern u8 g_visited_ship_shack __attribute__((sda));
extern int g_level_frame_count_l06 __attribute__((sda));
extern void hud_show_pickup_notice(void);

/* Updates a collectable pickup: it waits for the hero to touch it, gives the item, then shrinks and fades away (PAL: shorter timings). */
void collectable_pickup_update_pal(Moby *moby)
{
    CollectablePickupVars *vars = moby->pvars;
    float scale, inverse;
    switch ((u8)moby->state) {
    case 0:
        moby->update_dist = 0xFF;
        if (!g_map_visited_flags[vars->visited_flag]) moby_set_state(moby, 1, -1);
        else DeleteMoby(moby);
        break;
    case 1:
        if (vec_distance_xy(moby->position, g_hero.motion.pos) < 2.0f &&
            math_fabs(moby->position[2] - g_hero.motion.pos[2]) < 2.0f) {
            moby_mark_flag_and_append_to_list(vars->visited_flag);
            moby_set_state(moby, 2, -1);
            moby->flags |= MOBY_OWN_MATRIX;
            vars->timer = 150;
        }
        if (vars->visited_flag == 24 && g_visited_ship_shack) {
            moby_mark_flag_and_append_to_list(24);
            moby_set_state(moby, 2, -1);
            moby->flags |= MOBY_OWN_MATRIX;
            vars->timer = 150;
        }
        break;
    case 2:
        if ((moby->flags ^ 1) & 1) {
            scale = FastVecLength(moby->rot_rows);
            ApproachValue(&scale, 0, PAL_SPEED(PER_SEC(4)));
            inverse = 2.0f - scale;
            vec_scale_to_length(moby->rot_rows, moby->rot_rows, scale);
            vec_scale_to_length(moby->rot_rows[1], moby->rot_rows[1], scale);
            vec_scale_to_length(moby->rot_rows[2], moby->rot_rows[2], inverse);
            if (scale <= 0) {
                moby->in_view = 0;
                moby->flags |= MOBY_HIDDEN;
            }
        }
        gfx_add_draw_callback_first(hud_show_pickup_notice, moby);
        if ((g_level_frame_count_l06 ^ 1) & 1) vars->frames++;
        if (fast_dec_word_timer((int *)&vars->timer)) {
            ApproachValue(&vars->alpha, 0, 0.060000002f);
            if (vars->alpha <= 0) DeleteMoby(moby);
        } else {
            ApproachValue(&vars->alpha, 1, 0.060000002f);
        }
        break;
    }
}
