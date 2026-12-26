#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct RotationCycleVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ f32 timer_14;
    /* 0x18 */ f32 timer_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ f32 saved_angle;
} RotationCycleVars;

extern f32 FastAddRotations(f32, f32);
extern f32 fast_subtract_rotations(f32, f32);
extern s32 fast_dec_float_timer(char *);
extern void rotation_cycle_apply_wobble_pal(char *);
extern void moby_set_state(char *, s32, s32);

/* func_PAL_L16_00421AFC, the PAL copy of func_L16_0041C7A0: the same C, where the two rates are scaled for 50 Hz. */
void rotation_cycle_update_pal(Moby *self) {
    RotationCycleVars *vars = self->pvars;
    f32 first_rate, second_rate, angle;
    switch (self->state) {
    case 0:
        vars->unk_00 = 0;
        vars->unk_04 = 0;
        vars->unk_08 = 0;
        vars->unk_0C = 0;
        vars->unk_10 = 0;
        first_rate = vars->timer_14;
        angle = self->rot[0];
        second_rate = vars->timer_18;
        vars->saved_angle = angle;
        vars->unk_24 = self->unk_BC;
        vars->unk_1C = first_rate;
        vars->unk_20 = second_rate;
        vars->timer_14 = (first_rate * 5.0f + 2.0f) * 0.16666667f;
        vars->timer_18 = (second_rate * 5.0f + 2.0f) * 0.16666667f;
        moby_set_state(self, 1, -1);
        break;
    case 1:
        if (self->unk_BC)
            moby_set_state(self, 4, -1);
        break;
    case 4:
        if (vars->unk_10 < 180) {
            self->rot[0] = FastAddRotations(self->rot[0], 0.0872664749622345f);
            vars->unk_10 += 5;
        } else moby_set_state(self, 2, -1);
        break;
    case 2:
        if (fast_dec_float_timer(&vars->timer_14)) moby_set_state(self, 3, -1);
        break;
    case 3:
        if (fast_dec_float_timer(&vars->timer_18)) moby_set_state(self, 5, -1);
        rotation_cycle_apply_wobble_pal(self);
        break;
    case 5:
        if (vars->unk_10 > 0) {
            self->rot[0] = fast_subtract_rotations(self->rot[0], 0.0872664749622345f);
            vars->unk_10 -= 5;
        } else {
            self->unk_BC = *(u8 *)&vars->unk_24;
            vars->timer_14 = (vars->unk_1C * 5.0f + 2.0f) * 0.16666667f;
            vars->timer_18 = (vars->unk_20 * 5.0f + 2.0f) * 0.16666667f;
            self->rot[0] = vars->saved_angle;
            moby_set_state(self, 1, -1);
        }
        break;
    }
}
