#ifndef PVARS_EFFECT_H
#define PVARS_EFFECT_H

#include "common.h"

/*
 * Class 4689.
 * Its update: effect_controller_update.
 */
typedef struct EffectVars {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 pad_0C[0x4];
} EffectVars;

typedef char EffectVarsSizeCheck[(sizeof(EffectVars) == 0x10) ? 1 : -1];

#endif /* PVARS_EFFECT_H */
