#include "common.h"
#include "structs/weapon_row.h"
#include "structs/hero.h"
#include "game/hero.h"
/* Own unit: the hero block is declared in .data here, which the neighbours in
   hero_update_speed_targets.c do not share. */
extern WeaponRow g_weapon_table_l19[];

/* the hero's animation id for its current state: 13 in state 4, the 0xE0-byte table entry's
   value for the selected slot when enabled and idle, 81 in mode 1, else 0 */
/* Chooses which animation the hero should play right now. */
int hero_get_anim_id(int enabled)
{
    unsigned char *entry;

    if (g_hero.vehicle_mode == HERO_AS_RECEIVER_BOT)
        return 13;
    if (enabled && g_hero.item_anim_held && g_hero.item_near_wall == 0) {
        entry = (unsigned char *)&g_weapon_table_l19[g_item_slot_to_record[hero_slot_item_id(0)]].is_weapon;
        return *(int *)(entry + 0x28);
    }
    if (g_hero.health.hp == 1)
        return 81;
    return 0;
}
