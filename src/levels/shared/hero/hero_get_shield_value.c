#include "common.h"
#include "game/save.h"
typedef struct { char pad0[0x14]; int value; char pad18[0x10]; } HeroShieldValueEntry;
extern HeroShieldValueEntry g_chain_slot_records[];
/* Returns the charge of the shield item, or 0 without one. */
int hero_get_shield_charge(void) {
    int slot = ship_item_find_active_version(6);
    if (slot >= 0) {
        return g_chain_slot_records[slot].value;
    }
return 0;
}
