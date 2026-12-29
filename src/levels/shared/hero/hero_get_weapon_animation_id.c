/* Picks the hero's current weapon animation id. Own unit: -frac2-gcse-unsplit-edges lets PRE
   hoist the hero's high half above the first test, while each block forms its own low half. */
#include "common.h"
#include "structs/hero.h"
#include "structs/weapon_row.h"
#include "structs/usage_stat.h"


extern u8 g_item_slot_to_record[];
extern WeaponRow g_weapon_table_l04[];
extern int hero_slot_item_id(int);

/* Returns the animation id for the weapon the hero is holding. */
int hero_get_weapon_animation_id(char *weapon)
{
    if (weapon != 0 && g_hero.item_anim_held != 0 && g_hero.item_near_wall == 0) {
        int idx = hero_slot_item_id(0);
        return (g_weapon_table_l04 + g_item_slot_to_record[idx])->fire_anim;
    }
    if (g_hero.health.hp != 1)
        return g_hero.on_ice_ground ? 0x67 : 0;
    return 0x51;
}
