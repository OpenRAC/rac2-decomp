#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct OozlaMutantFireflyVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ void *unk_10;
    /* 0x14 */ u8 pad_14[0x14];
    /* 0x28 */ u8 unk_28;
    /* 0x29 */ u8 pad_29[0x7];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ u8 pad_34[0x14];
    /* 0x48 */ u8 unk_48;
    /* 0x49 */ u8 pad_49[0x1];
    /* 0x4A */ u8 unk_4A;
    /* 0x4B */ u8 pad_4B[0x15];
    /* 0x60 */ u8 unk_60;
    /* 0x61 */ u8 pad_61[0x8];
    /* 0x69 */ u8 unk_69;
    /* 0x6A */ u8 unk_6A;
    /* 0x6B */ u8 pad_6B[0x15];
    /* 0x80 */ f32 unk_80;
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ s16 unk_88;
    /* 0x8A */ u8 pad_8A[0x2];
    /* 0x8C */ f32 unk_8C;
    /* 0x90 */ u8 pad_90[0x8];
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ u8 pad_9C[0x2A];
    /* 0xC6 */ u8 unk_C6;
    /* 0xC7 */ u8 pad_C7[0x5];
    /* 0xCC */ s32 unk_CC;
    /* 0xD0 */ f32 unk_D0[4];
    /* 0xE0 */ u8 pad_E0[0xB0];
    /* 0x190 */ void *unk_190;
    /* 0x194 */ u8 pad_194[0x1C];
    /* 0x1B0 */ f32 unk_1B0;
    /* 0x1B4 */ u8 pad_1B4[0xC];
    /* 0x1C0 */ f32 unk_1C0;
    /* 0x1C4 */ u8 pad_1C4[0xC];
    /* 0x1D0 */ f32 unk_1D0[4];
    /* 0x1E0 */ f32 unk_1E0[4];
    /* 0x1F0 */ f32 unk_1F0[4];
    /* 0x200 */ u8 unk_200;
    /* 0x201 */ u8 unk_201;
    /* 0x202 */ s16 unk_202;
    /* 0x204 */ f32 unk_204;
    /* 0x208 */ s32 unk_208;
    /* 0x20C */ u8 pad_20C[0x4];
    /* 0x210 */ s32 unk_210;
    /* 0x214 */ s32 unk_214;
    /* 0x218 */ u8 pad_218[0x8];
    /* 0x220 */ s32 unk_220;
    /* 0x224 */ f32 unk_224;
    /* 0x228 */ u8 pad_228[0x4];
    /* 0x22C */ f32 unk_22C;
    /* 0x230 */ u8 pad_230[0x10];
    /* 0x240 */ f32 unk_240;
    /* 0x244 */ u8 pad_244[0x8];
    /* 0x24C */ f32 unk_24C;
    /* 0x250 */ s32 *unk_250;
    /* 0x254 */ u8 pad_254[0xC];
    /* 0x260 */ f32 unk_260;
    /* 0x264 */ f32 unk_264;
    /* 0x268 */ f32 unk_268;
    /* 0x26C */ f32 unk_26C;
    /* 0x270 */ f32 unk_270;
    /* 0x274 */ f32 unk_274;
    /* 0x278 */ u8 pad_278[0x18];
    /* 0x290 */ s32 unk_290;
    /* 0x294 */ s32 unk_294;
    /* 0x298 */ s32 unk_298;
    /* 0x29C */ s32 unk_29C;
} OozlaMutantFireflyVars;

extern char *g_path_l01_table[];
extern float math_random_float_range(float, float);
extern int func_001163B0(void);
extern void anim_start_blended(void *, int, int, int);
extern void FastVecAdd(void *, void *, void *);
extern int g_oozla_intro_stage;
typedef struct {
    char pad[0x2C];
    float radius;
} L01RadiusRecord;
extern L01RadiusRecord *g_firefly_radius_record;
extern char g_str_firefly_default[] SDATA(D_L01_001AFE38);
extern void moby_update_floor_and_ceiling_heights(void *);
extern int FloatToInt(float);
extern float path_l01_compute_segment_lengths(void *);
extern void moby_set_state(void *, int, int);

/* Sets up a Mutant Firefly when it first appears: size, starting height, random spin, timers and its first animation. */
void mutant_firefly_init(Moby *moby)
{
    OozlaMutantFireflyVars *vars = moby->pvars;
    float radius_value;
    L01RadiusRecord *record;

    if (!g_oozla_intro_stage) *vars->unk_250 = 0;
    qcopy(vars->unk_1D0, moby->position);
    moby_update_floor_and_ceiling_heights(moby);
    radius_value = 0.0f;
    vars->unk_48 = FloatToInt(10.0f);
    vars->unk_4A = FloatToInt(4.0f);
    vars->unk_200 = moby->update_dist;
    if (vars->unk_294 != -1) {
        record = g_firefly_radius_record;
        record += vars->unk_294;
        radius_value = record->radius;
    }
    if (radius_value > 0.0f) moby->update_dist = FloatToInt(radius_value + 2.0f);
    vars->unk_200 = vars->unk_201 = moby->update_dist;
    if (vars->unk_298 != -1) {
        record = g_firefly_radius_record;
        record += vars->unk_298;
        radius_value = record->radius;
    }
    if (radius_value > 0.0f) vars->unk_200 = FloatToInt(radius_value + 2.0f);
    if (vars->unk_210 != -1) path_l01_compute_segment_lengths(g_path_l01_table[vars->unk_210]);
    if (vars->unk_214 != -1) path_l01_compute_segment_lengths(g_path_l01_table[vars->unk_214]);
    vars->unk_10 = (char *)vars + 0x50;
    vars->unk_60 = 9;
    vars->unk_80 = 0.3f;
    vars->unk_8C = 0.4f;
    vars->unk_C6 = 1;
    vars->unk_69 = 1;
    vars->unk_88 = 0;
    vars->unk_6A = 0;
    vars->unk_98 = 0;
    vars->unk_84 = 0.0f;
    vars->unk_220 = 0;
    vars->unk_28 = 0;
    vars->unk_30 = 0.0f;
    qcopy(vars->unk_1E0, moby->position);
    vars->unk_240 = 0.0f;
    vars->unk_24C = math_random_float_range(0.0f, 1.0f);
    vars->unk_26C = math_random_float_range(-3.1415927f, 3.1415927f);
    vars->unk_270 = math_random_float_range(-3.1415927f, 3.1415927f);
    vars->unk_274 = math_random_float_range(-3.1415927f, 3.1415927f);
    vars->unk_260 = math_random_float_range(-3.1415927f, 3.1415927f) * 0.0002908882452175021f;
    vars->unk_264 = math_random_float_range(-3.1415927f, 3.1415927f) * 0.0002908882452175021f;
    vars->unk_268 = math_random_float_range(-3.1415927f, 3.1415927f) * 0.0002908882452175021f;
    vars->unk_190 = g_str_firefly_default;
    vars->unk_1C0 = moby->pclass->scale;
    vars->unk_1B0 = vars->unk_30;
    vars->unk_202 = -1;
    vars->unk_204 = 0.0f;
    vars->unk_290 = 0;
    moby->flags = moby->flags | (func_001163B0() & -0x8000);
    vars->unk_22C = 0.0f;
    vars->unk_CC = vars->unk_214;
    vars->unk_29C = vars->unk_294;
    switch (vars->unk_208) {
    case 0:
        moby->position[2] = vars->unk_224 - 1.7f;
        qcopy(vars->unk_1D0, moby->position);
        qzero_nc(vars->unk_1F0);
        moby->flags &= ~MOBY_IS_TARGET;
        if (moby->next_seq != 1) anim_start_blended(moby, 1, 0, 3);
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        moby->position[2] = vars->unk_224;
        moby->position[2] += vars->unk_24C + 1.7f;
        qcopy(vars->unk_1D0, moby->position);
        qzero_nc(vars->unk_1F0);
        moby->flags |= MOBY_IS_TARGET;
        if (moby->next_seq != 1) anim_start_blended(moby, 1, 0, 3);
        moby_set_state(moby, 6, 0);
        break;
    case 2:
        qcopy(vars->unk_1F0, vars->unk_D0);
        FastVecAdd(moby->position, moby->position, vars->unk_1F0);
        qcopy(vars->unk_1D0, moby->position);
        if (moby->next_seq != 5) anim_start_blended(moby, 5, 0, 3);
        moby->flags |= MOBY_IS_TARGET;
        moby_set_state(moby, 4, -1);
        break;
    }
}
