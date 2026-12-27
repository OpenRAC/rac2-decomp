#include "common.h"
#include "enums/item_id.h"
#include "structs/weapon_row.h"
#include "game/ui.h"
#include "game/gameplay.h"

/* give_item: g_item_owned_flags and g_item_unlocked_flags are sda arrays, which -G0 addresses with the la
 * macro (lui/addiu together) as retail does. weapon_set_level returns a value, which keeps the final
 * store's high half out of $v0. */

extern unsigned char g_item_owned_flags[] __attribute__((sda));

extern unsigned char g_item_unlocked_flags[] __attribute__((sda));

extern int g_item_ammo_counts[];

extern int g_sheepinator_experience;

/* Gives the player an item: marks it as owned, fills its first ammo and adds it to the vendor list and the
 * quick select. In the challenge mode the Sheepinator comes at its last level. */
void give_item(int item)
{
    WeaponRow *record;

    if (g_item_owned_flags[item] != 0)
        return;
    g_item_owned_flags[item] = 1;
    g_item_unlocked_flags[item] = 1;
    record = (WeaponRow *)&g_weapon_table[g_item_slot_to_record[item]].is_weapon;
    if (record->round_price != 0 && g_item_ammo_counts[item] == 0)
        g_item_ammo_counts[item] = record->start_ammo;
    vendor_list_add_item(item);
    quick_select_add_item(item);
    if (item == ITEM_SHEEPINATOR) {
        if (is_challenge_mode() != 0) {
            weapon_set_level(ITEM_SHEEPINATOR, 2);
            g_sheepinator_experience = 0;
        }
    }
}
