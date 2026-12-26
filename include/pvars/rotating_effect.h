#ifndef PVARS_ROTATING_EFFECT_H
#define PVARS_ROTATING_EFFECT_H

#include "common.h"

/*
 * Class 2713.
 * Its update: rotating_effect_update.
 */
typedef struct RotatingEffectVars {
    /* 0x00 */ s32 frames;
    /* 0x04 */ void *first_child;
    /* 0x08 */ void *second_child;
    /* 0x0C */ void *third_child;
    /* 0x10 */ s32 trigger_index;
    /* 0x14 */ u8 pad_14[0x10];
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ u8 pad_34[0x10];
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ f32 unk_4C;
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 phase;
    /* 0x58 */ f32 base_height;
    /* 0x5C */ u8 pad_5C[0x4];
} RotatingEffectVars;

typedef char RotatingEffectVarsSizeCheck[(sizeof(RotatingEffectVars) == 0x60) ? 1 : -1];

#endif /* PVARS_ROTATING_EFFECT_H */
