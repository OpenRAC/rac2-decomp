#include "common.h"
#include "structs/space_mission.h"
#include "structs/ship_item.h"
#include "game/gameplay.h"

extern ShipItem g_ship_items_l05[];
extern SpaceMissionState g_space_mission_state_l05;

/* Drops a reward, choosing a different kind if the first kind is already full, and counts it. */
void space_drop_available_reward(char *object)
{
    int slot=ship_item_get_owned_level(SHIP_ITEM_MISSILE);
    if(slot<0 || g_ship_items_l05[slot].ammo==g_ship_items_l05[slot].max_ammo) {
        pickup_spawn_homing(object);
        g_space_mission_state_l05.pickups.homing++;
        g_space_mission_state_l05.pickups.total++;
    } else {
        pickup_spawn_homing_variant(object);
        g_space_mission_state_l05.pickups.missiles++;
        g_space_mission_state_l05.pickups.total++;
    }
}
