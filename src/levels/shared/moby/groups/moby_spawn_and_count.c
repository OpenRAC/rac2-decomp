#include "common.h"
#include "structs/ship_item.h"
#include "game/gameplay.h"
/* moby_spawn_and_count, in a unit of its own (default flags). Retail's allocation in the two
   counter blocks follows from the two callees returning a value (the unused $v0 at the call)
   and from each block taking the counter table in a pointer of its own. */

extern ShipItem g_ship_items_l05[];
extern int g_level_challenge_state_l05[] MACRO_ADDR;
extern char *pickup_spawn_homing_variant(char *);

/* Runs one of two spawners, depending on whether slot 1 is missing or its value still equals
   its limit, and counts the spawn in the game's counters (its own one and the total). */
void moby_spawn_and_count(char *object)
{
    int slot = ship_item_get_owned_level(SHIP_ITEM_MISSILE);

    if (slot < 0 || g_ship_items_l05[slot].ammo == g_ship_items_l05[slot].max_ammo) {
        int *counts;

        pickup_spawn_homing(object);
        counts = g_level_challenge_state_l05;
        counts[0x5C / 4]++;
        counts[0x70 / 4]++;
    } else {
        int *counts;

        pickup_spawn_homing_variant(object);
        counts = g_level_challenge_state_l05;
        counts[0x64 / 4]++;
        counts[0x70 / 4]++;
    }
}
