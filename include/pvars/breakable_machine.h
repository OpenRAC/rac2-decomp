#ifndef PVARS_BREAKABLE_MACHINE_H
#define PVARS_BREAKABLE_MACHINE_H

#include "structs/moby_blocks.h"

/*
 * Class 4804.
 * Its update: breakable_machine_update.
 */
typedef struct BreakableMachineVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ TargetInfo info;
    /* 0x50 */ ColorFade fade;
    /* 0x60 */ u8 pad_60[0x8];
    /* 0x68 */ f32 roll_speed;
    /* 0x6C */ f32 ground_z;
    /* 0x70 */ f32 velocity[4];
    /* 0x80 */ s32 is_broken;
    /* 0x84 */ u8 pad_84[0xC];
} BreakableMachineVars;

typedef char BreakableMachineVarsSizeCheck[(sizeof(BreakableMachineVars) == 0x90) ? 1 : -1];

#endif /* PVARS_BREAKABLE_MACHINE_H */
