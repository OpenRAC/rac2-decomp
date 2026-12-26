#include "common.h"
#include "structs/weapon_row.h"
#include "structs/hero.h"
extern u8 g_item_slot_to_record[];
extern WeaponRow g_weapon_l00_table[];
extern int hero_slot_item_id(int);

/* Returns an id number for the hero's current weapon or form, or 0 when none applies. */
int hero_get_weapon_or_form_id(Hero *useWeapon)
{
    Hero *hero = &g_hero;

    if (hero->vehicle_mode == HERO_AS_CLANK)
        return 0;
    if (useWeapon != 0 && hero->item_anim_held != 0 && hero->item_near_wall == 0) {
        int weaponSlot = hero_slot_item_id(0);
        return (&g_weapon_l00_table[g_item_slot_to_record[weaponSlot]])->fire_anim;
    }
    useWeapon = &g_hero;
    if (useWeapon->health.hp != 1)
        return useWeapon->on_ice_ground ? 0x67 : 0;
    return 0x51;
}
