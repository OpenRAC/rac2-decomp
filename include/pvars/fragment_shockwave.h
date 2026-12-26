#ifndef PVARS_FRAGMENT_SHOCKWAVE_H
#define PVARS_FRAGMENT_SHOCKWAVE_H

#include "common.h"

/*
 * Class 4798.
 * Its update: fragment_shockwave_update.
 */
typedef struct FragmentShockwaveVars {
    /* 0x00 */ f32 velocity[4];
    /* 0x10 */ f32 side[4];
    /* 0x20 */ s32 kind;
    /* 0x24 */ f32 speed;
    /* 0x28 */ f32 life;
    /* 0x2C */ f32 radius;
    /* 0x30 */ f32 alpha;
    /* 0x34 */ f32 scroll;
} FragmentShockwaveVars;

#endif /* PVARS_FRAGMENT_SHOCKWAVE_H */
