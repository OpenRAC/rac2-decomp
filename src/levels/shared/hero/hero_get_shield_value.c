#include "common.h"
#include "game/save.h"
typedef struct { char pad0[0x14]; int value; char pad18[0x10]; } HeroShieldValueEntry;
extern HeroShieldValueEntry g_chain_slot_records[];
/* Returns the value of the active slot of kind 6, or 0. */
int hero_get_shield_value(void) {
    int slot = ship_item_find_active_version(6);
    if (slot >= 0) {
        return g_chain_slot_records[slot].value;
    }
return 0;
}
