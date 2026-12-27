#ifndef PVARS_BOLT_PURCHASE_H
#define PVARS_BOLT_PURCHASE_H

#include "structs/moby_blocks.h"

#include "common.h"

/*
 * Class 4518.
 * Its update: UpdateBoltPurchaseMoby.
 */
typedef struct BoltPurchaseVars {
    /* 0x000 */ JointTurn head_turn;
    /* 0x080 */ JointTurn neck_turn;
    /* 0x100 */ f32 unk_100[4];
    /* 0x110 */ u8 pad_110[0x4];
    /* 0x114 */ s32 look_frames;
    /* 0x118 */ s32 look_delay;
    /* 0x11C */ u8 pad_11C[0x2];
    /* 0x11E */ u16 idle_delay;
    /* 0x120 */ s32 cuboid_index;
    /* 0x124 */ s32 linked_moby;
    /* 0x128 */ u8 pad_128[0x8];
} BoltPurchaseVars;

typedef char BoltPurchaseVarsSizeCheck[(sizeof(BoltPurchaseVars) == 0x130) ? 1 : -1];

#endif /* PVARS_BOLT_PURCHASE_H */
