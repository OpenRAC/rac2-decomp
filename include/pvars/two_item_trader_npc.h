#ifndef PVARS_TWO_ITEM_TRADER_NPC_H
#define PVARS_TWO_ITEM_TRADER_NPC_H

#include "common.h"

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
