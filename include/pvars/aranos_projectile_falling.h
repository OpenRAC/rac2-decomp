#ifndef PVARS_ARANOS_PROJECTILE_FALLING_H
#define PVARS_ARANOS_PROJECTILE_FALLING_H

#include "common.h"

/*
 * Class 121.
 * Its update: turning_fading_moby_update.
 */
typedef struct AranosProjectileFallingVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 target_pitch;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ s32 timer_10;
    /* 0x14 */ s32 fade_frames;
    /* 0x18 */ s32 timer_18;
    /* 0x1C */ s32 effect;
} AranosProjectileFallingVars;

#endif /* PVARS_ARANOS_PROJECTILE_FALLING_H */
