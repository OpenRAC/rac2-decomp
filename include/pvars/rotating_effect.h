#ifndef PVARS_ROTATING_EFFECT_H
#define PVARS_ROTATING_EFFECT_H

struct Moby;

#include "common.h"

/*
 * Class 2713.
 * Its update: rotating_effect_update.
 */
typedef struct RotatingEffectVars {
    /* 0x00 */ s32 frames;
    /* 0x04 */ struct Moby *first_child;
    /* 0x08 */ struct Moby *second_child;
    /* 0x0C */ struct Moby *third_child;
    /* 0x10 */ s32 trigger_index;
    /* 0x14 */ f32 phase_14[4];
    /* 0x24 */ f32 rate[4];
    /* 0x34 */ s32 alpha[4];
    /* 0x44 */ f32 size[4];
    /* 0x54 */ f32 phase;
    /* 0x58 */ f32 base_height;
    /* 0x5C */ u8 pad_5C[0x4];
} RotatingEffectVars;

typedef char RotatingEffectVarsSizeCheck[(sizeof(RotatingEffectVars) == 0x60) ? 1 : -1];

#endif /* PVARS_ROTATING_EFFECT_H */
