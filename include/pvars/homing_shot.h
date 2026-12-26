#ifndef PVARS_HOMING_SHOT_H
#define PVARS_HOMING_SHOT_H

#include "common.h"

struct Moby;

/*
 * Class 3259.
 * Its update: homing_l00_shot_update_2.
 */
typedef struct HomingShotVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ u8 pad_10[0xC];
    /* 0x1C */ struct Moby *target;
    /* 0x20 */ f32 unk_20[4];
    /* 0x30 */ f32 speed;
    /* 0x34 */ u8 pad_34[0x4];
    /* 0x38 */ s32 timer;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ f32 unk_4C;
} HomingShotVars;

#endif /* PVARS_HOMING_SHOT_H */
