#include "common.h"
#include "enums/item_id.h"
#include "structs/weapon_row.h"
#include "game/ui.h"

/* weapon_upgrade: the switch only sets a flag (retail's jump table lands on one shared a1 = 1), and the two
 * calls are cross-jumped into retail's single one. */

extern int g_weapon_experience[];


/* Brings a weapon to its last level: one step up for five of the weapons from the first game, two for the others. Clears its
 * experience when that worked. Returns whether it did. */
int weapon_upgrade(int item)
{
    WeaponRow *record = (WeaponRow *)&g_weapon_table[g_item_slot_to_record[item]].is_weapon;
    int result = 0;

    if (record->is_weapon != 0) {
        int isSmall = 0;

        switch (item) {
        case ITEM_BOMB_GLOVE: case ITEM_VISIBOMB: case ITEM_DECOY_GLOVE: case ITEM_TESLA_CLAW: case ITEM_WALLOPER:
            isSmall = 1;
            break;
        }
        if (isSmall)
            result = weapon_set_level(item, 1);
        else
            result = weapon_set_level(item, 2);
        if (result != 0)
            g_weapon_experience[item] = 0;
    }
    return result;
}
