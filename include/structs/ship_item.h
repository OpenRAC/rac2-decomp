#ifndef STRUCTS_SHIP_ITEM_H
#define STRUCTS_SHIP_ITEM_H
#include "common.h"

/* The ship's weapons, shields and engines. Each upgrade is a row of its own, and next_level leads
 * from a row to its upgrade. */
enum {
    SHIP_ITEM_LASER,         /* Fusion Laser Cannons */
    SHIP_ITEM_MISSILE,       /* Standard Missile Launcher */
    SHIP_ITEM_TORPEDO,       /* Torpedo Launcher */
    SHIP_ITEM_MINE,          /* Electro Mine Launcher */
    SHIP_ITEM_NUKE,          /* Nuclear Detonation Device */
    SHIP_ITEM_HYPERSPACE,    /* Hyperspace Warp System */
    SHIP_ITEM_SHIELD,        /* Basic Shielding System */
    SHIP_ITEM_BOOST,         /* Double Boost Acceleration Engine */
    SHIP_ITEM_LASER_2,
    SHIP_ITEM_MISSILE_2,     /* Fast-lock Missile Launcher */
    SHIP_ITEM_TORPEDO_2,     /* Multi-Torpedo Launcher */
    SHIP_ITEM_MINE_2,        /* Mega-Mine Launcher */
    SHIP_ITEM_SHIELD_2,      /* Advanced Shielding System */
    SHIP_ITEM_BOOST_2,       /* Triple Boost Acceleration Engine */
    SHIP_ITEM_SHIELD_3,      /* Ultra-Charge Shielding System */
    SHIP_ITEM_COUNT
};

/* Row of g_ship_items (0x28 bytes). */
typedef struct ShipItem {
    /* 0x00 */ s32 is_active;     /* the row in use of its chain */
    /* 0x04 */ s32 next_level;    /* row of the upgrade, -1 for none */
    /* 0x08 */ s32 price;         /* raritanium */
    /* 0x0C */ s32 start_ammo;    /* ammo, shield or boost at the start; -1 is without limit */
    /* 0x10 */ s32 max_ammo;
    /* 0x14 */ s32 ammo;
    /* 0x18 */ s32 is_owned;
    /* 0x1C */ s16 icon;
    /* 0x1E */ s16 is_selectable; /* has a place on the weapon wheel */
    /* 0x20 */ s32 name_text;
    /* 0x24 */ s32 level;         /* 0 for the first row of a chain */
} ShipItem;

#endif
