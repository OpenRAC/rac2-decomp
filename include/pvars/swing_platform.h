#ifndef PVARS_SWING_PLATFORM_H
#define PVARS_SWING_PLATFORM_H

#include "common.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct SwingPlatformVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 pad_08[0x4];
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 pad_1C[0x4];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 pad_24[0x4];
    /* 0x28 */ void *unk_28;
    /* 0x2C */ s32 sound;
    /* 0x30 */ f32 unk_30[4];
    /* 0x40 */ f32 unk_40[4];
} SwingPlatformVars;

#endif /* PVARS_SWING_PLATFORM_H */
