#include "common.h"
#include "structs/space_mission.h"
#include "structs/ship_item.h"
#include "game/gameplay.h"
/* moby_spawn_and_count, in a unit of its own (default flags). Retail's allocation in the two
   counter blocks follows from the two callees returning a value (the unused $v0 at the call)
   and from each block taking the counter table in a pointer of its own. */

extern ShipItem g_ship_items_l05[];
extern SpaceMissionState g_space_mission_state_l05 MACRO_ADDR;

/* Runs one of two spawners, depending on whether slot 1 is missing or its value still equals
   its limit, and counts the spawn in the game's counters (its own one and the total). */
void moby_spawn_and_count(char *object)
{
    int slot = ship_item_get_owned_level(SHIP_ITEM_MISSILE);

    if (slot < 0 || g_ship_items_l05[slot].ammo == g_ship_items_l05[slot].max_ammo) {
        SpaceMissionState *counts;

        pickup_spawn_homing(object);
        counts = &g_space_mission_state_l05;
        counts->pickups.homing++;
        counts->pickups.total++;
    } else {
        SpaceMissionState *counts;

        pickup_spawn_homing_variant(object);
        counts = &g_space_mission_state_l05;
        counts->pickups.missiles++;
        counts->pickups.total++;
    }
}
