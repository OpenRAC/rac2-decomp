#ifndef PVARS_COUNTER_EFFECT_H
#define PVARS_COUNTER_EFFECT_H

#include "common.h"

/*
 * Class 4690.
 * Its update: counter_effect_update.
 */
typedef struct CounterEffectVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 pad_08[0x78];
} CounterEffectVars;

typedef char CounterEffectVarsSizeCheck[(sizeof(CounterEffectVars) == 0x80) ? 1 : -1];

#endif /* PVARS_COUNTER_EFFECT_H */
