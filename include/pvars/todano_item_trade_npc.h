#ifndef PVARS_TODANO_ITEM_TRADE_NPC_H
#define PVARS_TODANO_ITEM_TRADE_NPC_H

#include "common.h"

/*
 * Class 2001.
 * Its update: UpdateTodanoItemTradeNpc.
 */
typedef struct TodanoItemTradeNpcVars {
    /* 0x000 */ u8 pad_000[0x100];
    /* 0x100 */ f32 direction[4];
    /* 0x110 */ u8 pad_110[0x4];
    /* 0x114 */ s32 timer114;
    /* 0x118 */ s32 timer118;
    /* 0x11C */ s32 timer11_c;
    /* 0x120 */ u8 *partner;
} TodanoItemTradeNpcVars;

#endif /* PVARS_TODANO_ITEM_TRADE_NPC_H */
