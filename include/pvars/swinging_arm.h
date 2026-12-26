#ifndef PVARS_SWINGING_ARM_H
#define PVARS_SWINGING_ARM_H

#include "common.h"

/*
 * Class 4584.
 * Its update: swinging_l20_arm_update.
 */
typedef struct SwingingArmVars {
    /* 0x00 */ s32 linked_index;
    /* 0x04 */ s32 velocity;
    /* 0x08 */ s32 tank_index;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ void *tank;
    /* 0x14 */ u8 pad_14[0xC];
} SwingingArmVars;

typedef char SwingingArmVarsSizeCheck[(sizeof(SwingingArmVars) == 0x20) ? 1 : -1];

#endif /* PVARS_SWINGING_ARM_H */
