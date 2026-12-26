#ifndef PVARS_HOMING_SHOT2_H
#define PVARS_HOMING_SHOT2_H

#include "common.h"

struct Moby;

/*
 * Class 1498.
 * Its update: homing_l00_shot_update.
 */
typedef struct HomingShot2Vars {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ void *unk_0C;
    /* 0x10 */ struct Moby *target;
    /* 0x14 */ u8 pad_14[0x4];
    /* 0x18 */ f32 trail_length;
    /* 0x1C */ u8 pad_1C[0x8];
    /* 0x24 */ s16 timer;
    /* 0x26 */ u8 unk_26;
    /* 0x27 */ u8 unk_27;
    /* 0x28 */ u8 pad_28[0x4];
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ f32 unk_30[4];
    /* 0x40 */ f32 unk_40[4];
    /* 0x50 */ s32 unk_50;
} HomingShot2Vars;

#endif /* PVARS_HOMING_SHOT2_H */
