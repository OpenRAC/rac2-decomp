#ifndef PVARS_SPIN_SHRINK_H
#define PVARS_SPIN_SHRINK_H

#include "common.h"

/*
 * Class 3643.
 * Its update: spin_shrink_update.
 */
typedef struct SpinShrinkVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 direction[4];
    /* 0x20 */ u32 owner;
    /* 0x24 */ u8 pad_24[0x6];
    /* 0x2A */ s16 staggered;
    /* 0x2C */ u8 pad_2C[0x18];
    /* 0x44 */ f32 dist;
} SpinShrinkVars;

#endif /* PVARS_SPIN_SHRINK_H */
