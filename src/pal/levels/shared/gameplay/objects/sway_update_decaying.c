#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct Sway2Vars {
    /* 0x00 */ u8 pad_00[0xB0];
    /* 0xB0 */ f32 unk_B0;
    /* 0xB4 */ u8 pad_B4[0x8];
    /* 0xBC */ f32 amplitude;
    /* 0xC0 */ f32 unk_C0;
    /* 0xC4 */ f32 phase;
} Sway2Vars;

typedef int TI128 __attribute__((mode(TI)));
extern f32 math_fabs(f32 f);
extern f32 FastSin(f32);
extern f32 FastCos(f32);
extern void matrix_mul_vec3(f32 *, const f32 *, const f32 *);
extern void FastVecAdd(char *, char *, char *);
extern f32 FastAddRotations(f32, f32);
extern f32 ApproachValue(f32 *, f32, f32);
extern float g_sway_amplitude_decay_rate __attribute__((sda));
extern f32 FastVecDot(void *, void *);
extern f32 IntToFloat(int);
extern f32 math_lerp_float(f32, f32, f32);
extern u8 g_camera_l22_position[];
extern f32 g_linked_toggle_near_b __attribute__((sda));
extern f32 g_linked_toggle_far_b __attribute__((sda));
extern f32 g_linked_toggle_near_a __attribute__((sda));
extern f32 g_linked_toggle_far_a __attribute__((sda));
extern u8 *g_toggle_link_table_b;
extern u8 *g_toggle_link_table_a;

/* Scales the controller of the object: when the controller is idle its position is copied to
 * the object, otherwise the controller's values are scaled and written back.
 */
void sway_update_decaying_pal(Moby *obj) {
    Sway2Vars *vars = obj->pvars;
    f32 offset[4];
    f32 phase_sin, amount, dx, dy, decay_rate, new_phase;

    if (vars->amplitude == 0.0f) {
        if (vars->unk_C0 == 0.0f)
            return;
        *(TI128 *)obj->rot_rows[2] = *(TI128 *)vars;
        vars->unk_C0 = 0.0f;
        return;
    }
    phase_sin = FastSin(vars->phase);
    amount = vars->amplitude;
    dx = FastCos(vars->unk_B0);
    amount = amount * phase_sin;
    dx = dx * amount;
    offset[0] = dx;
    dy = FastSin(vars->unk_B0);
    dy = dy * amount;
    offset[1] = dy;
    offset[2] = 0.0f;
    matrix_mul_vec3(offset, offset, obj->rot_rows);
    offset[3] = 0.0f;
    FastVecAdd(obj->rot_rows[2], offset, vars);
    new_phase = FastAddRotations(vars->phase, vars->unk_C0);
    decay_rate = g_sway_amplitude_decay_rate;
    vars->phase = new_phase;
    ApproachValue(&vars->amplitude, 0.0f, decay_rate * (0.020000001f));
}
