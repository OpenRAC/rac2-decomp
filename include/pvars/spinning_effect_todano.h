#ifndef PVARS_SPINNING_EFFECT_TODANO_H
#define PVARS_SPINNING_EFFECT_TODANO_H

#include "common.h"

/*
 * Class 2175.
 * Its update: spinning_effect_update_todano.
 */
typedef struct SpinningEffectTodanoVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 pad_04[0xC];
} SpinningEffectTodanoVars;

typedef char SpinningEffectTodanoVarsSizeCheck[(sizeof(SpinningEffectTodanoVars) == 0x10) ? 1 : -1];

#endif /* PVARS_SPINNING_EFFECT_TODANO_H */
