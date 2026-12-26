#ifndef PVARS_SPRAY_EFFECT_H
#define PVARS_SPRAY_EFFECT_H

#include "common.h"

/*
 * Class 4332.
 * Its update: spray_effect_update.
 */
typedef struct SprayEffectVars {
    /* 0x00 */ s32 unbreakable;
    /* 0x04 */ u8 pad_04[0xC];
} SprayEffectVars;

typedef char SprayEffectVarsSizeCheck[(sizeof(SprayEffectVars) == 0x10) ? 1 : -1];

#endif /* PVARS_SPRAY_EFFECT_H */
