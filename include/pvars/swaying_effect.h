#ifndef PVARS_SWAYING_EFFECT_H
#define PVARS_SWAYING_EFFECT_H

#include "common.h"

/*
 * Class 4535.
 * Its update: swaying_effect_update.
 */
typedef struct SwayingEffectVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 z;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ f32 direction[4];
    /* 0x20 */ f32 velocity[4];
    /* 0x30 */ s32 timer;
    /* 0x34 */ f32 sway_speed;
    /* 0x38 */ f32 height;
    /* 0x3C */ f32 sway_time;
    /* 0x40 */ f32 tilt;
    /* 0x44 */ f32 fall_speed;
    /* 0x48 */ f32 floor_z;
    /* 0x4C */ u8 mode;
    /* 0x4D */ u8 is_wide;
    /* 0x4E */ u8 pictures;
    /* 0x4F */ u8 unk_4F;
    /* 0x50 */ f32 half_width;
    /* 0x54 */ f32 half_height;
    /* 0x58 */ u32 color;
} SwayingEffectVars;

#endif /* PVARS_SWAYING_EFFECT_H */
