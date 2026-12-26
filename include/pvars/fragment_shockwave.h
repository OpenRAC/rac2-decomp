#ifndef PVARS_FRAGMENT_SHOCKWAVE_H
#define PVARS_FRAGMENT_SHOCKWAVE_H

#include "common.h"

/*
 * Class 4798.
 * Its update: fragment_shockwave_update.
 */
typedef struct FragmentShockwaveVars {
    /* 0x00 */ f32 unk_00[4];
    /* 0x10 */ f32 unk_10[4];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ f32 speed;
    /* 0x28 */ f32 life;
    /* 0x2C */ f32 radius;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
} FragmentShockwaveVars;

#endif /* PVARS_FRAGMENT_SHOCKWAVE_H */
