#ifndef PVARS_QUAD_FLICKER_H
#define PVARS_QUAD_FLICKER_H

#include "common.h"

/*
 * Class 3217.
 * Its update: quad_flicker_update.
 */
typedef struct QuadFlickerVars {
    /* 0x00 */ f32 unk_00[2];
    /* 0x08 */ f32 g[2];
    /* 0x10 */ u8 pad_10[0x10];
} QuadFlickerVars;

typedef char QuadFlickerVarsSizeCheck[(sizeof(QuadFlickerVars) == 0x20) ? 1 : -1];

#endif /* PVARS_QUAD_FLICKER_H */
