#include "common.h"
#include "structs/weapon_row.h"


extern unsigned char g_item_owned_flags[] MACRO_ADDR;

/* 32 slot bytes: the low six bits hold an item, 0x40 says that it is owned, 0xFF marks a free slot. */
extern unsigned char g_vendor_item_list[] MACRO_ADDR;

/* Puts an item that has a price into the vendor's list (32 slots). Returns 1 if it was stored. */
int vendor_list_add_item(int item)
{
    WeaponRow *record = (WeaponRow *)&g_weapon_table[g_item_slot_to_record[item]].is_weapon;
    int result;
    int i;

    result = 0;
    if (record->is_weapon != 0 && record->level == 0
        && (record->price != 0 || record->round_price != 0)) {
        for (i = 0; i < 32; i++) {
            if ((g_vendor_item_list[i] & 0x3F) == item || g_vendor_item_list[i] == 0xFF) {
                unsigned int mask = g_item_owned_flags[item] ? 0x40 : 0;
                result = 1;
                g_vendor_item_list[i] = item | mask;
                break;
            }
        }
    }
    return result;
}
