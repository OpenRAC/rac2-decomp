#include "common.h"
#include "enums/hero_anim.h"
#include "structs/weapon_row.h"
#include "structs/hero.h"

extern int hero_slot_item_id(int);

/* Returns the animation for standing still: that of the item in the hand, on ice, with one health left, or 0. */
int hero_get_idle_anim(Hero *useWeapon)
{

    if (g_hero.vehicle_mode == HERO_AS_CLANK)
        return 0;
    if (useWeapon != 0 && g_hero.item_anim_held != 0 && g_hero.item_near_wall == 0) {
        int weaponSlot = hero_slot_item_id(0);
        return (&g_weapon_table_l00[g_item_slot_to_record[weaponSlot]])->fire_anim;
    }
    useWeapon = &g_hero;
    if (useWeapon->health.hp != 1)
        return useWeapon->on_ice_ground ? HERO_ANIM_IDLE_ICE : 0;
    return HERO_ANIM_IDLE_HURT;
}
