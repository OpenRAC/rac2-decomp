#include "common.h"
#include "pvars/rotation_cycle.h"
#include "structs/moby.h"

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
        vars->angle = 0;
        vars->unk_08 = 0;
        vars->unk_0C = 0;
        vars->frames = 0;
        first_rate = vars->timer_14;
        angle = self->rot[0];
        second_rate = vars->timer_18;
        vars->saved_angle = angle;
        vars->unk_24 = self->command;
        vars->first_rate = first_rate;
        vars->second_rate = second_rate;
        vars->timer_14 = (first_rate * 5.0f + 2.0f) * 0.16666667f;
        vars->timer_18 = (second_rate * 5.0f + 2.0f) * 0.16666667f;
        moby_set_state(self, 1, -1);
        break;
    case 1:
        if (self->command)
            moby_set_state(self, 4, -1);
        break;
    case 4:
        if (vars->frames < 180) {
            self->rot[0] = FastAddRotations(self->rot[0], 0.0872664749622345f);
            vars->frames += 5;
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
        if (vars->frames > 0) {
            self->rot[0] = fast_subtract_rotations(self->rot[0], 0.0872664749622345f);
            vars->frames -= 5;
        } else {
            self->command = *(u8 *)&vars->unk_24;
            vars->timer_14 = (vars->first_rate * 5.0f + 2.0f) * 0.16666667f;
            vars->timer_18 = (vars->second_rate * 5.0f + 2.0f) * 0.16666667f;
            self->rot[0] = vars->saved_angle;
            moby_set_state(self, 1, -1);
        }
        break;
    }
}
