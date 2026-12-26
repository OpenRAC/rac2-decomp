#include "common.h"
#include "structs/weapon_row.h"
#include "structs/hero.h"
/* Own unit: the hero block is declared in .data here, which the neighbours in
   L19_002A88C8.c do not share. */
extern u8 g_item_slot_to_record[];
extern WeaponRow g_item_l19_record_table[];
extern int hero_slot_item_id(int);

/* the hero's animation id for its current state: 13 in state 4, the 0xE0-byte table entry's
   value for the selected slot when enabled and idle, 81 in mode 1, else 0 */
/* Chooses which animation the hero should play right now. */
int hero_get_anim_id(int enabled)
{
    unsigned char *entry;

    if (g_hero.vehicle_mode == 4)
        return 13;
    if (enabled && g_hero.item_anim_held && g_hero.item_near_wall == 0) {
        entry = (unsigned char *)&g_item_l19_record_table[g_item_slot_to_record[hero_slot_item_id(0)]].is_weapon;
        return *(int *)(entry + 0x28);
    }
    if (g_hero.health.hp == 1)
        return 81;
    return 0;
}
