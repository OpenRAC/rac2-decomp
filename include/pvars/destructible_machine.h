#ifndef PVARS_DESTRUCTIBLE_MACHINE_H
#define PVARS_DESTRUCTIBLE_MACHINE_H

#include "structs/moby_blocks.h"

/*
 * Class 4034.
 * Its update: destructible_machine_update.
 */
typedef struct DestructibleMachineVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ u8 pad_050[0x10];
    /* 0x060 */ s32 first_group;
    /* 0x064 */ s32 second_group;
    /* 0x068 */ s32 third_group;
    /* 0x06C */ s32 fourth_group;
    /* 0x070 */ u8 pad_070[0x10];
    /* 0x080 */ s32 effects[8];
    /* 0x0A0 */ f32 directions[8][4];
    /* 0x120 */ f32 unk_120[4];
    /* 0x130 */ s32 timer;
    /* 0x134 */ u8 pad_134[0xC];
} DestructibleMachineVars;

typedef char DestructibleMachineVarsSizeCheck[(sizeof(DestructibleMachineVars) == 0x140) ? 1 : -1];

#endif /* PVARS_DESTRUCTIBLE_MACHINE_H */
