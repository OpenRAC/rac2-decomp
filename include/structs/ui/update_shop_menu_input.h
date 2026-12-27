#ifndef STRUCTS_UI_UPDATE_SHOP_MENU_INPUT_H
#define STRUCTS_UI_UPDATE_SHOP_MENU_INPUT_H

#include "common.h"
#include "structs/vector.h"

/* GetSelectedShopItemPrice: the copied records have the measured 0xE0-byte extent. */
typedef union {
    VecQuad raw[14];
    struct { char prefix[0x80]; int value; char tail[0x5C]; } fields;
} Record;

#endif
