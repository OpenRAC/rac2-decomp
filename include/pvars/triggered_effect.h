#ifndef PVARS_TRIGGERED_EFFECT_H
#define PVARS_TRIGGERED_EFFECT_H

#include "common.h"

/*
 * Class 4755.
 * Its update: triggered_effect_update.
 */
typedef struct TriggeredEffectVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 pad_04[0xC];
} TriggeredEffectVars;

typedef char TriggeredEffectVarsSizeCheck[(sizeof(TriggeredEffectVars) == 0x10) ? 1 : -1];

#endif /* PVARS_TRIGGERED_EFFECT_H */
