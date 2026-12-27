#ifndef PVARS_RIBBON_EFFECT_H
#define PVARS_RIBBON_EFFECT_H

#include "common.h"

/*
 * Its update: ribbon_effect_update.
 */
typedef struct RibbonEffectVars {
    /* 0x00 */ f32 radius;
    /* 0x04 */ s32 count;
    /* 0x08 */ f32 step;
    /* 0x0C */ s32 valid;
    /* 0x10 */ u8 order[0x20];
    /* 0x30 */ s32 effect;
    /* 0x34 */ s32 timer;
} RibbonEffectVars;

#endif /* PVARS_RIBBON_EFFECT_H */
