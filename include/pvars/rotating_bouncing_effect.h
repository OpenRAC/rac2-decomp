#ifndef PVARS_ROTATING_BOUNCING_EFFECT_H
#define PVARS_ROTATING_BOUNCING_EFFECT_H

#include "common.h"

/*
 * Its update: rotating_bouncing_effect_update.
 */
typedef struct RotatingBouncingEffectVars {
    /* 0x00 */ f32 velocity[4];
    /* 0x10 */ f32 spin[4];
    /* 0x20 */ f32 pivot[3];
    /* 0x2C */ f32 radius;
    /* 0x30 */ s32 timer;
    /* 0x34 */ s32 flags;
    /* 0x38 */ f32 gravity;
} RotatingBouncingEffectVars;

#endif /* PVARS_ROTATING_BOUNCING_EFFECT_H */
