#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct Moby4Vars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 pad_1C[0x4];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ u8 pad_2C[0x4];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ u8 pad_34[0x2C];
    /* 0x60 */ f32 unk_60;
} Moby4Vars;

extern float g_spinning_moby_rot_rate __attribute__((sda));
extern void vec_scale_to_length(void *, void *, float);
extern void math_build_axis_angle_quat(void *, void *, float);
extern void FastVecScale(void *, void *, float);
extern void vec_rotate_by_quaternion(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern float fast_subtract_rotations(float, float);
extern void gfx_add_draw_callback_first(void *, void *);
extern void gfx_draw_beam_effect_passes(int);

/* Rebuilds the record's second frame and folds the resident angle step in. */
void moby_update_spinning_frame_orientation_pal(Moby *moby) {
    float buf[4];
    Moby4Vars *vars = moby->pvars;
    char *moby_pos = moby->position;
    char *vars_pos = &vars->unk_10;

    vec_scale_to_length(buf, (char *)vars + 0x40, 1.0f);
    math_build_axis_angle_quat(buf, buf, vars->unk_30);
    FastVecScale(vars_pos, vars, vars->unk_60);
    vec_rotate_by_quaternion(vars_pos, vars_pos, buf);
    vars->unk_20 = -vars->unk_10;
    vars->unk_24 = -vars->unk_14;
    vars->unk_28 = -vars->unk_18;
    FastVecAdd(vars_pos, moby_pos, vars_pos);
    FastVecAdd(&vars->unk_20, moby_pos, &vars->unk_20);
    vars->unk_30 =
        fast_subtract_rotations(vars->unk_30, g_spinning_moby_rot_rate * 0.0003490659f);
    gfx_add_draw_callback_first(gfx_draw_beam_effect_passes, moby);
}
