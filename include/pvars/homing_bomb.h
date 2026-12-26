#ifndef PVARS_HOMING_BOMB_H
#define PVARS_HOMING_BOMB_H

#include "structs/moby_blocks.h"

/*
 * Class 3666.
 * Its update: homing_bomb_update.
 */
typedef struct HomingBombVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ TargetInfo info;
    /* 0x50 */ u8 pad_50[0x10];
    /* 0x60 */ f32 rest_yaw;
    /* 0x64 */ f32 turn_speed;
    /* 0x68 */ u8 pad_68[0x38];
} HomingBombVars;

typedef char HomingBombVarsSizeCheck[(sizeof(HomingBombVars) == 0xA0) ? 1 : -1];

#endif /* PVARS_HOMING_BOMB_H */
