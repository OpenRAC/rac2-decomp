#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SwingingGlowPalVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 cuboid_index;
    /* 0x10 */ void *unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 glow;
    /* 0x1C */ f32 unk_1C;
} SwingingGlowPalVars;

/* func_PAL_L14_003E2AC0, the PAL copy of func_L14_003DE9B0 by way of USA v2.00's
 * func_US2_L14_003DFE88: case 0 also records the current angle at s + 0x1C and scales the
 * turn speed by 1.2 for 50 Hz, and case 2 fades the colour by the angle left to turn. */

/* Widen the packed high channels before combining the low channel, retaining
 * the original color-expression grouping with the pinned compiler. */

extern char *g_moby_l14_pool __attribute__((sda));
/* One unsplit `la`: it cannot fill the guard branch's delay slot, so the slot comes from the target. */
extern char g_identity_l14_matrix[] MACRO_ADDR;
extern void moby_set_state(void *, int, int);
extern int flag_set_first_pending(void *);
extern float fast_vec_dist(void *, void *);
extern int IsPointInCuboid(void *, int);
extern float FastSin(float);
extern void moby_set_flag_bit(void *, int);
extern void moby_rotate_about_point(void *, void *, float, float, float);
extern void euler_rotation_basis(void *, void *);

/* Spinning glow piece: waits for the hero, then turns half a revolution while its colour fades, and pulses its glow all the time. */
void swinging_glow_update_pal(Moby *self) {
    float v[4] __attribute__((aligned(16)));
    SwingingGlowPalVars *vars = self->pvars;
    int glow, fade;

    switch ((unsigned char)(s8)self->state) {
    case 0:
        if (*(int *)vars >= 0) {
            vars->unk_10 = g_moby_l14_pool + (*(int *)vars << 8);
            self->glow_color = 0x80404040;
            self->flags |= MOBY_GLOWS;
            vars->unk_14 = 0;
        } else {
            *(int *)&vars->unk_10 = 0;
        }
        vars->unk_04 *= 1.2f;
        if (vars->unk_08) {
            vars->unk_1C = self->rot[1];
        } else {
            vars->unk_1C = self->rot[2];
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
        } else if (IsPointInCuboid(&g_hero.motion, vars->cuboid_index)) {
            moby_set_state(self, 2, -1);
        }
        break;
    case 2:
        if (vars->unk_08) {
            fade = (int)((float)vars->glow * (self->rot[1] + 3.1415927f) * 0.31830987f);
        } else {
            fade = (int)((float)vars->glow * (3.1415927f - self->rot[2]) * 0.31830987f);
        }
        self->glow_color = (long long)(int)(0x80000000 | (fade << 16) | (fade << 8)) | vars->glow;
        if ((self->rot[2] >= 3.1415927f && !vars->unk_08) ||
            (self->rot[1] <= -3.1415927f && vars->unk_08)) {
            moby_set_state(self, 3, -1);
            break;
        }
        if (vars->unk_08) {
            self->rot[1] -= vars->unk_04;
        } else {
            self->rot[2] += vars->unk_04;
        }
        if (vars->unk_10) {
            qcopy(v, g_identity_l14_matrix);
            v[2] -= 0.5f;
            moby_rotate_about_point(vars->unk_10, v, vars->unk_04, 0.0f, 0.0f);
            euler_rotation_basis(((char *)vars->unk_10) + 0xC0, ((char *)vars->unk_10) + 0xF0);
        }
        break;
    case 3:
        if (flag_set_first_pending(self)) {
            self->rot[2] = 3.1415927f;
            if (vars->unk_10) {
                moby_set_flag_bit(vars->unk_10, 1);
            }
        }
        self->glow_color = vars->glow | 0x80000000;
        break;
    }
    ++vars->unk_14;
    vars->glow = (int)(FastSin((float)(vars->unk_14 % 150) * 0.041887905f) * 48.0f) + 80;
}
