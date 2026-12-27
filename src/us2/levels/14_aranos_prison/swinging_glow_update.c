#include "common.h"
#include "structs/vector.h"
#include "units.h"
#include "pvars/swinging_glow.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"

/* swinging_glow_update_us2, the USA v2.00 copy of swinging_glow_update: case 0 also records the
 * current angle at vars + 0x1C, and case 2 fades the colour by the angle left to turn instead
 * of a hit timer. */

/* Widen the packed high channels before combining the low channel, retaining
 * the original color-expression grouping with the pinned compiler. */

extern Moby *g_moby_pool_start_l14 __attribute__((sda));
/* One unsplit `la`: it cannot fill the guard branch'vars delay slot, so the slot comes from the target. */
extern Vec4 g_zero_vector_l14 MACRO_ADDR;

/* Swinging glow update (USA v2.00): turns the glowing bar about its pivot when the hero is near,
   pulsing its colour. */
void swinging_glow_update_us2(Moby *moby) {
    float pivot[4] __attribute__((aligned(16)));
    SwingingGlowVars *vars = moby->pvars;
    int brightness, fade;

    switch ((unsigned char)(s8)moby->state) {
    case 0:
        if (vars->linked_moby >= 0) {
            vars->pivot_moby = &g_moby_pool_start_l14[vars->linked_moby];
            moby->glow_color = 0x80404040;
            moby->flags |= MOBY_GLOWS;
            vars->glow_frames = 0;
        } else {
            vars->pivot_moby = 0;
        }
        if (vars->swings_back) {
            *(f32 *)&vars->glow_percent = moby->rot[1];
        } else {
            *(f32 *)&vars->glow_percent = moby->rot[2];
        }
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        brightness = vars->glow;
        moby->glow_color = (long long)(int)(0x80000000 | (brightness << 16) | (brightness << 8)) | brightness;
        if (vars->cuboid_index == -1) {
            if (fast_vec_dist(g_hero.motion.pos, moby->position) < 10.0f) {
                moby_set_state(moby, 2, -1);
            }
        } else if (IsPointInCuboid(g_hero.motion.pos, vars->cuboid_index)) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (vars->swings_back) {
            fade = (int)((float)vars->glow * (moby->rot[1] + PI) * 0.31830987f);
        } else {
            fade = (int)((float)vars->glow * (PI - moby->rot[2]) * 0.31830987f);
        }
        moby->glow_color = (long long)(int)(0x80000000 | (fade << 16) | (fade << 8)) | vars->glow;
        if ((moby->rot[2] >= PI && !vars->swings_back) ||
            (moby->rot[1] <= -PI && vars->swings_back)) {
            moby_set_state(moby, 3, -1);
            break;
        }
        if (vars->swings_back) {
            moby->rot[1] -= vars->unk_04;
        } else {
            moby->rot[2] += vars->unk_04;
        }
        if (vars->pivot_moby) {
            qcopy(pivot, &g_zero_vector_l14);
            pivot[2] -= 0.5f;
            moby_rotate_about_point(vars->pivot_moby, pivot, vars->unk_04, 0.0f, 0.0f);
            euler_rotation_basis((vars->pivot_moby) + 0xC0, (vars->pivot_moby) + 0xF0);
        }
        break;
    case 3:
        if (flag_set_first_pending(moby)) {
            moby->rot[2] = PI;
            if (vars->pivot_moby) {
                moby_set_flag_bit(vars->pivot_moby, 1);
            }
        }
        moby->glow_color = vars->glow | 0x80000000;
        break;
    }
    ++vars->glow_frames;
    vars->glow = (int)(FastSin((float)(vars->glow_frames % 150) * 0.041887905f) * 48.0f) + 80;
}
