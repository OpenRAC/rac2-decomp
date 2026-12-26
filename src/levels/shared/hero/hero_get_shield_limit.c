#include "names.h"
typedef struct { char pad0[0x10]; int limit; char pad14[0x14]; } E;
extern int slot_find_active_in_chain(int);
extern E g_slot_value_table[];
/* Returns the limit of the active slot of kind 6, or 0. */
int hero_get_shield_limit(void) {
    int slot = slot_find_active_in_chain(6);
    if (slot >= 0) {
        return g_slot_value_table[slot].limit;
    }
return 0;
}
