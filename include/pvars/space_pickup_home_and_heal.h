#ifndef PVARS_SPACE_PICKUP_HOME_AND_HEAL_H
#define PVARS_SPACE_PICKUP_HOME_AND_HEAL_H

#include "common.h"

/*
 * Class 2374.
 * Its update: space_pickup_home_and_heal.
 */
typedef struct SpacePickupHomeAndHealVars {
    /* 0x00 */ f32 phase[4];
    /* 0x10 */ f32 rate[4];
    /* 0x20 */ u8 pad_20[0xC];
    /* 0x2C */ s32 fade_timer;
    /* 0x30 */ f32 size[4];
    /* 0x40 */ f32 velocity[4];
} SpacePickupHomeAndHealVars;

typedef char SpacePickupHomeAndHealVarsSizeCheck[(sizeof(SpacePickupHomeAndHealVars) == 0x50) ? 1 : -1];

#endif /* PVARS_SPACE_PICKUP_HOME_AND_HEAL_H */
