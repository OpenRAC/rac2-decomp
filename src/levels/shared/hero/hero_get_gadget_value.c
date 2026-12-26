#include "common.h"
#include "structs/weapon_row.h"
#include "structs/hero.h"

extern WeaponRow g_weapon_l03_table[];
extern int hero_slot_item_id(int);

/* hero_get_weapon_or_form_id without the 0x1492 fallback: 0x51 or 0. */
/* Looks up a number tied to the hero's current gadget, or gives 0x51 in one special mode and 0 otherwise. */
int hero_get_gadget_value(char *object)
{
    Hero *hero = &g_hero;

    if (hero->vehicle_mode == HERO_AS_CLANK)
        return 0;
    if (object != 0 && hero->item_anim_held != 0 && hero->item_near_wall == 0) {
        int idx = hero_slot_item_id(0);
        return (&g_weapon_l03_table[g_item_slot_to_record[idx]])->fire_anim;
    }
    {
        Hero *heroBlock = &g_hero;
        if (heroBlock->health.hp != 1)
            return 0;
    }
    return 0x51;
}
