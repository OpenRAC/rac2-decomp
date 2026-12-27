#ifndef PVARS_ITEM_SELLER_H
#define PVARS_ITEM_SELLER_H

#include "structs/moby_blocks.h"

#include "common.h"

/*
 * Class 4339.
 * Its update: item_seller_update.
 */
typedef struct ItemSellerVars {
    /* 0x000 */ JointTurn head_turn;
    /* 0x080 */ JointTurn neck_turn;
    /* 0x100 */ f32 unk_100[4];
    /* 0x110 */ u8 pad_110[0x4];
    /* 0x114 */ s32 look_frames;
    /* 0x118 */ s32 look_delay;
    /* 0x11C */ s32 idle_delay;
    /* 0x120 */ s32 existing;
    /* 0x124 */ u8 pad_124[0xC];
} ItemSellerVars;

typedef char ItemSellerVarsSizeCheck[(sizeof(ItemSellerVars) == 0x130) ? 1 : -1];

#endif /* PVARS_ITEM_SELLER_H */
