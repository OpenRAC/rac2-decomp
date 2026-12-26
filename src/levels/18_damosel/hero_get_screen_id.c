#include "common.h"
#include "structs/hero.h"
#include "game/hero.h"
#include "structs/weapon_row.h"

extern u8 g_item_slot_to_record[];
extern char g_weapon_records[];

/* Screen-id lookup: a finished player mode wins, then a running screen whose two
   gates are clear returns the armed item's word, otherwise the health/state pair
   picks the fallback id. */
/* Looks up which id to use for the current screen from the hero state. */
int hero_get_screen_id(Hero *hero)
{

    if (g_hero.vehicle_mode == HERO_AS_RECEIVER_BOT)
        return 0xD;
    if (hero != 0 && g_hero.item_anim_held != 0 && g_hero.item_near_wall == 0) {
        int weaponIndex = hero_slot_item_id(0);
        return ((WeaponRow *)(g_weapon_records + g_item_slot_to_record[weaponIndex] * 224))->fire_anim;
    }
    hero = &g_hero;
    if (hero->health.hp != 1)
        return hero->on_ice_ground ? 0x67 : 0;
    return 0x51;
}
