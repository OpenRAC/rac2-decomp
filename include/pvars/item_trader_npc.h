#ifndef PVARS_ITEM_TRADER_NPC_H
#define PVARS_ITEM_TRADER_NPC_H

#include "structs/moby_blocks.h"

#include "common.h"

/* Moby.state */
enum ItemTraderNpcState {
    MYSTIC_WAITS_TO_MEET = 1,
    MYSTIC_FIRST_SCENE = 2,
    MYSTIC_WANTS_MORE_CRYSTALS = 3,
    MYSTIC_OFFERS_TRADE = 4,
    MYSTIC_TRADE_SCENE = 5,
    MYSTIC_WANTS_CRYSTALS = 6, /* to buy more of them */
    MYSTIC_BUYS_CRYSTALS = 7,
    MYSTIC_HAS_PAID = 8
};

/*
 * Class 3646 (MOBY_CLASS_THE_MYSTIC).
 * Its update: UpdateItemTraderNpc.
 */
typedef struct ItemTraderNpcVars {
    /* 0x000 */ JointTurn head_turn;
    /* 0x080 */ JointTurn neck_turn;
    /* 0x100 */ f32 look_target[4];
    /* 0x110 */ u8 pad_110[0x4];
    /* 0x114 */ s32 timer_114;
    /* 0x118 */ s32 timer_118;
    /* 0x11C */ u8 pad_11C[0x2];
    /* 0x11E */ u16 timer_11E;
    /* 0x120 */ s32 moby_to_switch_on;
    /* 0x124 */ s32 moby_to_delete;
    /* 0x128 */ u8 pad_128[0x8];
} ItemTraderNpcVars;

typedef char ItemTraderNpcVarsSizeCheck[(sizeof(ItemTraderNpcVars) == 0x130) ? 1 : -1];

#endif /* PVARS_ITEM_TRADER_NPC_H */
