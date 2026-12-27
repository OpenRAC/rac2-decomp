#include "common.h"
#include "enums/hero_anim.h"
#include "structs/weapon_row.h"
#include "structs/hero.h"

extern WeaponRow g_weapon_table_l03[];
extern int hero_slot_item_id(int);

/* hero_get_idle_anim without the one for ice. */
int hero_get_idle_anim_off_ice(char *object)
{

    if (g_hero.vehicle_mode == HERO_AS_CLANK)
        return 0;
    if (object != 0 && g_hero.item_anim_held != 0 && g_hero.item_near_wall == 0) {
        int idx = hero_slot_item_id(0);
        return (&g_weapon_table_l03[g_item_slot_to_record[idx]])->fire_anim;
    }
    if (g_hero.health.hp != 1)
        return 0;
    return HERO_ANIM_IDLE_HURT;
}
