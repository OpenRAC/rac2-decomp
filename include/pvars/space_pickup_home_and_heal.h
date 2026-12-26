#ifndef PVARS_SPACE_PICKUP_HOME_AND_HEAL_H
#define PVARS_SPACE_PICKUP_HOME_AND_HEAL_H

#include "common.h"

/*
 * Class 2374.
 * Its update: space_pickup_home_and_heal.
 */
typedef struct SpacePickupHomeAndHealVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ u8 pad_20[0xC];
    /* 0x2C */ s32 fade_timer;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ f32 velocity[4];
} SpacePickupHomeAndHealVars;

typedef char SpacePickupHomeAndHealVarsSizeCheck[(sizeof(SpacePickupHomeAndHealVars) == 0x50) ? 1 : -1];

#endif /* PVARS_SPACE_PICKUP_HOME_AND_HEAL_H */
