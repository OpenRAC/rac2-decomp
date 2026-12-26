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
    /* 0x50 */ u8 pad_50[0x7];
    /* 0x57 */ u8 unk_57;
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59;
    /* 0x5A */ u8 pad_5A[0xE];
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ f32 unk_70[4];
    /* 0x80 */ s32 unk_80;
    /* 0x84 */ u8 pad_84[0xC];
} BreakableMachineVars;

typedef char BreakableMachineVarsSizeCheck[(sizeof(BreakableMachineVars) == 0x90) ? 1 : -1];

#endif /* PVARS_BREAKABLE_MACHINE_H */
