#ifndef PVARS_SPINNING_EFFECT2_H
#define PVARS_SPINNING_EFFECT2_H

#include "common.h"

/*
 * Class 3645.
 * Its update: spinning_effect_update_alt.
 */
typedef struct SpinningEffect2Vars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 direction[4];
    /* 0x20 */ u32 owner;
    /* 0x24 */ u8 pad_24[0x6];
    /* 0x2A */ s16 staggered;
    /* 0x2C */ u8 pad_2C[0x18];
    /* 0x44 */ f32 player_distance;
} SpinningEffect2Vars;

#endif /* PVARS_SPINNING_EFFECT2_H */
