#ifndef PVARS_HOMING_MISSILE_H
#define PVARS_HOMING_MISSILE_H

#include "common.h"

struct Moby;

/*
 * Class 3070.
 * Its update: UpdateHomingMissile.
 */
typedef struct HomingMissileVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ u8 pad_10[0x4];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ struct Moby *target;
    /* 0x20 */ f32 unk_20[4];
    /* 0x30 */ u8 pad_30[0x4];
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 timer;
    /* 0x3C */ u8 pad_3C[0x8];
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ f32 unk_4C;
} HomingMissileVars;

#endif /* PVARS_HOMING_MISSILE_H */
