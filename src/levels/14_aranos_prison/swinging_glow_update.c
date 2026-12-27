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

/* Widen the packed high channels before combining the low channel, retaining
 * the original color-expression grouping with the pinned compiler. */

extern Moby *g_moby_pool_start_l14 __attribute__((sda));
/* One unsplit `la`: it cannot fill the guard branch's delay slot, so the slot comes from the target. */
extern Vec4 g_zero_vector_l14 MACRO_ADDR;

/* Updates a moby of class 2791: a glowing light that pulses, swings around to a half turn and then settles, carrying a linked object with it. */
void swinging_glow_update(Moby *self) {
    float link_pos[4] __attribute__((aligned(16)));
    SwingingGlowVars *vars = self->pvars;
    int glow, base_glow, scaled_glow;

    switch ((unsigned char)(s8)self->state) {
    case 0:
        if (vars->linked_moby >= 0) {
            vars->pivot_moby = &g_moby_pool_start_l14[vars->linked_moby];
            self->glow_color = 0x80404040;
            self->flags |= MOBY_GLOWS;
            vars->glow_frames = 0;
        } else {
            vars->pivot_moby = 0;
        }
        moby_set_state(self, 1, -1);
        break;
    case 1:
        glow = vars->glow;
        self->glow_color = (long long)(int)(0x80000000 | (glow << 16) | (glow << 8)) | glow;
        if (vars->cuboid_index == -1) {
            if (fast_vec_dist(g_hero.motion.pos, self->position) < 10.0f) {
                moby_set_state(self, 2, -1);
            }
        } else if (IsPointInCuboid(g_hero.motion.pos, vars->cuboid_index)) {
            moby_set_state(self, 2, -1);
        }
        break;
    case 2:
        if (flag_set_first_pending(self)) {
            vars->glow_percent = 100;
        }
        if (vars->glow_percent) {
            --vars->glow_percent;
        }
        base_glow = vars->glow;
        scaled_glow = (int)((float)base_glow * (float)vars->glow_percent * 0.01f);
        self->glow_color = (long long)(int)(0x80000000 | (scaled_glow << 16) | (scaled_glow << 8)) | base_glow;
        if ((self->rot[2] >= PI && !vars->swings_back) ||
            (self->rot[1] <= -PI && vars->swings_back)) {
            moby_set_state(self, 3, -1);
            break;
        }
        if (vars->swings_back) {
            self->rot[1] -= vars->unk_04;
        } else {
            self->rot[2] += vars->unk_04;
        }
        if (vars->pivot_moby) {
            qcopy(link_pos, &g_zero_vector_l14);
            link_pos[2] -= 0.5f;
            moby_rotate_about_point(vars->pivot_moby, link_pos, vars->unk_04, 0.0f, 0.0f);
            euler_rotation_basis(((void *)vars->pivot_moby) + 0xC0, ((void *)vars->pivot_moby) + 0xF0);
        }
        break;
    case 3:
        if (flag_set_first_pending(self)) {
            self->rot[2] = PI;
            if (vars->pivot_moby) {
                moby_set_flag_bit(vars->pivot_moby, 1);
            }
        }
        self->glow_color = vars->glow | 0x80000000;
        break;
    }
    ++vars->glow_frames;
    vars->glow = (int)(FastSin((float)(vars->glow_frames % 150) * 0.041887905f) * 48.0f) + 80;
}
