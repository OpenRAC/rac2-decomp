#ifndef PVARS_THREE_EFFECT_H
#define PVARS_THREE_EFFECT_H

#include "common.h"

/*
 * Class 4760.
 * Its update: three_state_effect_update.
 */
typedef struct ThreeEffectVars {
    /* 0x00 */ s32 is_stopped;
    /* 0x04 */ u8 pad_04[0xC];
} ThreeEffectVars;

typedef char ThreeEffectVarsSizeCheck[(sizeof(ThreeEffectVars) == 0x10) ? 1 : -1];

#endif /* PVARS_THREE_EFFECT_H */
