#ifndef PVARS_POP_TARGET_H
#define PVARS_POP_TARGET_H

#include "structs/moby_blocks.h"

/*
 * Class 4819.
 * Its update: pop_target_update.
 */
typedef struct PopTargetVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ TargetInfo info;
    /* 0x50 */ u8 pad_50[0x10];
    /* 0x60 */ f32 last_position[4];
    /* 0x70 */ u32 unk_70;
    /* 0x74 */ u8 pad_74[0x10];
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ f32 unk_88;
    /* 0x8C */ u8 pad_8C[0x14];
    /* 0xA0 */ s32 wall_path;
    /* 0xA4 */ void *target_moby;
    /* 0xA8 */ s32 unk_A8;
    /* 0xAC */ s32 has_popped;
    /* 0xB0 */ u8 pad_B0[0x10];
} PopTargetVars;

typedef char PopTargetVarsSizeCheck[(sizeof(PopTargetVars) == 0xC0) ? 1 : -1];

#endif /* PVARS_POP_TARGET_H */
