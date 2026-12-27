#ifndef PVARS_TWO_ITEM_TRADER_NPC_H
#define PVARS_TWO_ITEM_TRADER_NPC_H

#include "common.h"

/* Moby.state */
enum TwoItemTraderNpcState {
    TRADER_WANTS_MORE_FOR_FIRST = 1,
    TRADER_OFFERS_FIRST = 2,
    TRADER_GIVES_FIRST = 3,
    TRADER_WANTS_MORE_FOR_SECOND = 4,
    TRADER_OFFERS_SECOND = 5,
    TRADER_GIVES_SECOND = 6,
    TRADER_WANTS_MOONSTONES = 7,
    TRADER_BUYS_MOONSTONES = 8,
    TRADER_HAS_PAID = 9
};

/*
 * Class 4883.
 * Its update: UpdateTwoItemTraderNpc.
 */
typedef struct TwoItemTraderNpcVars {
    /* 0x00 */ u8 pad_00[0x70];
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ u8 pad_74[0xC];
    /* 0x80 */ s32 linked_moby;
    /* 0x84 */ u8 pad_84[0xC];
} TwoItemTraderNpcVars;

typedef char TwoItemTraderNpcVarsSizeCheck[(sizeof(TwoItemTraderNpcVars) == 0x90) ? 1 : -1];

#endif /* PVARS_TWO_ITEM_TRADER_NPC_H */
