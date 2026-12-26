#ifndef PVARS_PARTS_PURCHASE_NPC_H
#define PVARS_PARTS_PURCHASE_NPC_H

#include "structs/moby_blocks.h"

#include "common.h"

/*
 * Class 4754.
 * Its update: UpdatePartsPurchaseNpc.
 */
typedef struct PartsPurchaseNpcVars {
    /* 0x000 */ u8 pad_000[0x64];
    /* 0x064 */ f32 pitch;
    /* 0x068 */ f32 head_yaw;
    /* 0x06C */ u8 pad_06C[0x4];
    /* 0x070 */ f32 unk_070;
    /* 0x074 */ u8 pad_074[0xC];
    /* 0x080 */ JointTurn head_turn;
    /* 0x100 */ f32 label_position[4];
    /* 0x110 */ u8 pad_110[0x4];
    /* 0x114 */ s32 timer_114;
    /* 0x118 */ s32 timer_118;
    /* 0x11C */ u8 pad_11C[0x2];
    /* 0x11E */ u16 timer_11E;
    /* 0x120 */ s32 cuboid_index;
    /* 0x124 */ s32 linked_moby;
    /* 0x128 */ u8 pad_128[0x8];
} PartsPurchaseNpcVars;

typedef char PartsPurchaseNpcVarsSizeCheck[(sizeof(PartsPurchaseNpcVars) == 0x130) ? 1 : -1];

#endif /* PVARS_PARTS_PURCHASE_NPC_H */
