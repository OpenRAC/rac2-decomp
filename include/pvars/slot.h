#ifndef PVARS_SLOT_H
#define PVARS_SLOT_H

#include "structs/moby_blocks.h"

/*
 * Class 2716 (MOBY_CLASS_SLOT_MACHINE).
 * Its update: UpdateSlotMachine.
 */
typedef struct SlotVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ TargetInfo info;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 sound;
    /* 0x58 */ s32 group;
    /* 0x5C */ s32 mode_5C;
    /* 0x60 */ f32 pos[3];
    /* 0x6C */ s32 unk_6C[3];
    /* 0x78 */ s32 unk_78[3];
    /* 0x84 */ f32 rates[3];
    /* 0x90 */ s32 first_reel;
    /* 0x94 */ s32 second_reel;
    /* 0x98 */ s32 mode_98;
    /* 0x9C */ u8 pad_9C[0x8];
    /* 0xA4 */ s32 has_started;
    /* 0xA8 */ u8 pad_A8[0x8];
} SlotVars;

typedef char SlotVarsSizeCheck[(sizeof(SlotVars) == 0xB0) ? 1 : -1];

#endif /* PVARS_SLOT_H */
