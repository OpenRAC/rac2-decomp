#include "common.h"
#include "structs/hero.h"

/* Built with -frac2-keep-block-order: the two mode cases stay separate
   switch arms, so cse does not carry the dispatch's base address into
   the default arm and each block re-adds %lo(g_hero), as in retail. */

extern unsigned char g_item_slot_to_record[];
extern char g_weapon_l22_table[];
extern int hero_slot_item_id(int index);


typedef struct {
    char pad_0[0x28];
    int value;
    char pad_2C[0xE0 - 0x2C];
} Entry;


/* Picks the shop entry the level's table names for the current progress state. */
int shop_get_entry_for_state(int check)
{
    switch (g_hero.vehicle_mode) {
    case HERO_AS_CLANK:
        return 0;
    case HERO_AS_GIANT_CLANK:
        return 0;
    default:
        if (check && g_hero.item_anim_held && !g_hero.item_near_wall) {
            int index = hero_slot_item_id(0);

            return ((Entry *)g_weapon_l22_table)[g_item_slot_to_record[index]].value;
        }
        if (g_hero.health.hp != 1) {
            return g_hero.on_ice_ground ? 0x67 : 0;
        }
        return 0x51;
    }
}

