#ifndef PVARS_QUAD_FLICKER_H
#define PVARS_QUAD_FLICKER_H

#include "common.h"

/*
 * Class 3217.
 * Its update: quad_flicker_update.
 */
typedef struct QuadFlickerVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ u8 pad_08[0x18];
} QuadFlickerVars;

typedef char QuadFlickerVarsSizeCheck[(sizeof(QuadFlickerVars) == 0x20) ? 1 : -1];

#endif /* PVARS_QUAD_FLICKER_H */
