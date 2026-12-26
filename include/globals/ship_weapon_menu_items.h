#ifndef GLOBALS_SHIP_WEAPON_MENU_ITEMS_H
#define GLOBALS_SHIP_WEAPON_MENU_ITEMS_H
#include "common.h"

/* One entry of g_ship_weapon_menu_items: the four entries of the ship's weapon wheel. */
typedef struct ShipWeaponMenuItems {
    /* 0x000 */ s32 first;
    /* 0x004 */ s32 second;
    /* 0x008 */ s32 color;
    /* 0x00C */ f32 angle;
    /* 0x010 */ s16 name_text;
    /* 0x012 */ s16 unk_012;
    /* 0x014 */ s32 text;
} ShipWeaponMenuItems;

#endif
