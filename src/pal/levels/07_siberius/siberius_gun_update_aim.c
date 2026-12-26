#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct GunVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ u8 pad_26[0x11A];
    /* 0x140 */ f32 unk_140[4];
    /* 0x150 */ u8 pad_150[0x178];
    /* 0x2C8 */ f32 unk_2C8;
    /* 0x2CC */ u8 pad_2CC[0x74];
    /* 0x340 */ f32 unk_340[4];
    /* 0x350 */ u8 pad_350[0x78];
    /* 0x3C8 */ f32 unk_3C8;
} GunVars;

extern void ship_attach_parts(void *);
extern void gfx_update_color_fade_pal(void *, void *);
extern f32 IntToFloat(s32);
extern void hud_start_overlay(s32, s32, f32);
extern s32 fast_dec_word_timer(void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void vec_transform_by_object_or_given(void *, void *, void *, s32);
extern f32 fast_arc_tan(f32, f32);
extern f32 fast_subtract_rotations(f32, f32);
extern void value_set_and_smooth_pal(void *, void *, s32, s32, f32);
extern void moby_update_eased_node(void *, void *, s32, f32, f32);
extern f32 vec_length_xy(void *);
extern void FastVecScale(void *, void *, f32);
extern f32 g_gun_muzzle_offset[4] __attribute__((sda));
extern f32 g_gun_aim_vector[4] __attribute__((sda));
extern f32 g_gun_pitch_limit __attribute__((sda));
extern f32 g_gun_aim_pitch_scale __attribute__((sda));

/* Updates a Siberius gun enemy: turns its body and head joints to face the player within limits (PAL). */
void siberius_gun_update_aim_pal(Moby *moby)
{
    f32 delta[4], position[4];
    GunVars *vars = moby->pvars;
    f32 angle, pitch, limit;
    if (moby->behavior != 2) ship_attach_parts(moby);
    gfx_update_color_fade_pal(moby, (u8 *)vars + 0x160);
    if (moby->behavior < 2) hud_start_overlay(6, 0, vars->unk_20 / IntToFloat(vars->unk_24));
    (moby->state_time)++;
    fast_dec_word_timer((u8 *)vars + 0x42C);
    matrix_mul_vec3(position, g_gun_muzzle_offset, moby->rot_rows);
    FastVecAdd(position, position, moby->position);
    FastVecSub(delta, vars->unk_140, position);
    vec_transform_by_object_or_given(moby, delta, delta, 0);
    angle = fast_arc_tan(delta[0], delta[1]);
    switch (moby->next_seq) { case 2: case 3: angle = fast_subtract_rotations(angle, 3.14159274f); break; }
    value_set_and_smooth_pal(moby, (u8 *)vars + 0x360, 2, 0, 2.5f);
    if (angle > 0.785398244f) angle = 0.785398244f;
    else if (angle < -0.785398244f) angle = -0.785398244f;
    vars->unk_3C8 = angle * 0.5f;
    moby_update_eased_node(moby, (u8 *)vars + 0x360, 2, 0.0432f, 0.43200004f);
    if ((u32)(moby->next_seq - 2) < 2) {
        pitch = fast_arc_tan(vec_length_xy(delta), delta[2]) * g_gun_aim_pitch_scale;
        limit = g_gun_pitch_limit * 0.0174532942f;
        if (pitch > limit) pitch = limit;
        else if (pitch < -limit) pitch = -limit;
        FastVecScale(vars->unk_340, g_gun_aim_vector, pitch);
        vars->unk_2C8 = angle * 0.5f;
    }
    moby_update_eased_node(moby, (u8 *)vars + 0x2E0, 3, 0.0432f, 0.43200004f);
    moby_update_eased_node(moby, (u8 *)vars + 0x260, 1, 0.0432f, 0.43200004f);
}
