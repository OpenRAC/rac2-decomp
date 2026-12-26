#ifndef GLOBALS_ITEM_PRICE_TABLE_H
#define GLOBALS_ITEM_PRICE_TABLE_H
#include "common.h"

/* The record of g_item_l14_price_table: lo and hi prices. */
typedef struct ItemPriceTable {
    /* 0x000 */ u8 pad_000[0x28];
    /* 0x028 */ s32 price;
    /* 0x02C */ s32 price_high;
} ItemPriceTable;

#endif
