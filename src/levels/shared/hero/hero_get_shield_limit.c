#include "common.h"
#include "structs/ship_item.h"
#include "game/save.h"
extern ShipItem g_ship_items_space[];
/* Returns the limit of the active slot of kind 6, or 0. */
int hero_get_shield_limit(void) {
    int slot = slot_find_active_in_chain(SHIP_ITEM_SHIELD);
    if (slot >= 0) {
        return g_ship_items_space[slot].max_ammo;
    }
return 0;
}
