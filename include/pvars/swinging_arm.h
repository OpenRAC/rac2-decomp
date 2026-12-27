#ifndef PVARS_SWINGING_ARM_H
#define PVARS_SWINGING_ARM_H

#include "common.h"

struct Moby;

/*
 * Class 4584.
 * Its update: swinging_arm_update_l20.
 */
typedef struct SwingingArmVars {
    /* 0x00 */ s32 linked_index;
    /* 0x04 */ s32 velocity;
    /* 0x08 */ s32 tank_index;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ struct Moby *tank;
    /* 0x14 */ u8 pad_14[0xC];
} SwingingArmVars;

typedef char SwingingArmVarsSizeCheck[(sizeof(SwingingArmVars) == 0x20) ? 1 : -1];

#endif /* PVARS_SWINGING_ARM_H */
