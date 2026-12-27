#ifndef PVARS_PLATFORM_RIDER_H
#define PVARS_PLATFORM_RIDER_H

#include "common.h"

/*
 * Class 2783.
 * Its update: platform_rider_update.
 */
typedef struct PlatformRiderVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ u8 unk_20[0x3C];
    /* 0x5C */ s32 flags;
    /* 0x60 */ s32 index;
    /* 0x64 */ f32 t;
    /* 0x68 */ f32 angle;
    /* 0x6C */ u8 pad_6C[0x8];
    /* 0x74 */ f32 lx;
    /* 0x78 */ f32 ly;
    /* 0x7C */ f32 lz;
    /* 0x80 */ s32 slot;
} PlatformRiderVars;

#endif /* PVARS_PLATFORM_RIDER_H */
