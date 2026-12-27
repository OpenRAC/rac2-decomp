#include "common.h"
#include "structs/weapon_row.h"
#include "game/math.h"

extern int g_item_ammo_counts[];

/* Adds ammo to a weapon slot and caps it at the weapon limit. Returns how much did not fit. */
int weapon_add_ammo(int slot_index, int amount)
{
    int idx = math_return_argument_2_l00(slot_index);
    int *slot_ptr = &g_item_ammo_counts[idx];
    WeaponRow *entry;
    int new_total = *slot_ptr + amount;

    *slot_ptr = new_total;
    entry = (WeaponRow *)&g_weapon_table_l00[g_item_slot_to_record[idx]].is_weapon;
    if (entry->max_ammo != 0) {
        int overflow = new_total - entry->max_ammo;
        if (overflow <= 0) return 0;
        *slot_ptr = entry->max_ammo;
        return overflow;
    }
    return 0;
}
