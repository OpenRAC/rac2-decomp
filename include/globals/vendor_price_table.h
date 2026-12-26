#ifndef GLOBALS_VENDOR_PRICE_TABLE_H
#define GLOBALS_VENDOR_PRICE_TABLE_H
#include "common.h"

/* The record of g_vendor_l17_price_table: hi lo prices vs bolts. */
typedef struct VendorPriceTable {
    /* 0x000 */ u8 pad_000[0x30];
    /* 0x030 */ s32 price;
    /* 0x034 */ s32 price_high;
} VendorPriceTable;

#endif
