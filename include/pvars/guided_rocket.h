#ifndef PVARS_GUIDED_ROCKET_H
#define PVARS_GUIDED_ROCKET_H

#include "common.h"

/*
 * Class 2170.
 * Its update: guided_rocket_update.
 */
typedef struct GuidedRocketVars {
    /* 0x00 */ f32 unk_00[4];
    /* 0x10 */ u8 pad_10[0x2];
    /* 0x12 */ s16 unk_12;
    /* 0x14 */ void *info;
    /* 0x18 */ s16 timer_18;
    /* 0x1A */ s16 unk_1A;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 fraction;
    /* 0x24 */ u8 pad_24[0x4];
    /* 0x28 */ f32 angle_28;
    /* 0x2C */ s16 unk_2C;
    /* 0x2E */ u8 pad_2E[0x2];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s16 unk_34;
    /* 0x36 */ s16 unk_36;
    /* 0x38 */ s32 sound;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ f32 target[4];
    /* 0x50 */ s32 key;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ f32 angle_58;
    /* 0x5C */ u8 pad_5C[0x4];
    /* 0x60 */ s32 timer_60;
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ void *unk_68;
    /* 0x6C */ s32 unk_6C;
} GuidedRocketVars;

#endif /* PVARS_GUIDED_ROCKET_H */
