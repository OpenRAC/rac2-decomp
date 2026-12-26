#ifndef PVARS_VAPORIZER_BOLT_H
#define PVARS_VAPORIZER_BOLT_H

#include "common.h"

/*
 * Class 3319.
 * Its update: vaporizer_bolt_update.
 */
typedef struct VaporizerBoltVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 timer;
    /* 0x14 */ u8 pad_14[0x4];
    /* 0x18 */ s16 point_index;
    /* 0x1A */ s16 weapon_slot;
    /* 0x1C */ u8 pad_1C[0x4];
    /* 0x20 */ s16 length;
    /* 0x22 */ s16 timer_22;
    /* 0x24 */ u8 pad_24[0x4];
    /* 0x28 */ s32 mode;
    /* 0x2C */ u8 pad_2C[0x4];
    /* 0x30 */ f32 velocity[4];
    /* 0x40 */ f32 last_position[4];
} VaporizerBoltVars;

#endif /* PVARS_VAPORIZER_BOLT_H */
