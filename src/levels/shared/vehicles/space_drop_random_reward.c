#include "common.h"
#include "structs/space_mission.h"
#include "structs/ship_item.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/vehicles.h"

extern ShipItem g_ship_items_l05[];
/* Spawn counters: [22..27] per kind, [28] the total. */
extern SpaceMissionState g_space_mission_state_l05;
extern int g_current_map_index __attribute__((sda));
extern int g_map_play_counts[];
/* The spawners return the new object, or 0. */
extern int g_burst_initialized_flag __attribute__((sda));

/* Drops a reward after the four-way roll, or while the manager latch is clear.
   Unavailable kinds fall back to another drop. A nonzero bonus independently
   adds a second roll, with its per-level chance in 100 capped at 11.
   Known callers also pass a third argument, unused by this body. */
/* Randomly picks and drops a reward when something is destroyed, with an extra chance of a
   bonus drop. */
void space_drop_random_reward(char *object, int bonus, int unused)
{
    int slot;
    int chance;

    if (math_random_int_below(4) == 0 || g_burst_initialized_flag == 0) {
        int choice = math_random_int_below(48);
        g_burst_initialized_flag = 1;
        switch (choice) {
        case 0: case 1: case 2: case 3:
            slot = ship_item_get_owned_level(SHIP_ITEM_SHIELD);
            if (slot < 0 || g_ship_items_l05[slot].ammo == g_ship_items_l05[slot].max_ammo)
                goto ordinary;
            space_pickup_spawn(object);
            g_space_mission_state_l05.pickups.shields++;
            g_space_mission_state_l05.pickups.total++;
            break;
        case 5:
            slot = ship_item_get_owned_level(SHIP_ITEM_TORPEDO);
            if (slot < 0 || g_ship_items_l05[slot].ammo == g_ship_items_l05[slot].max_ammo)
                goto fallback;
            moby_spawn_class_a(object);
            g_space_mission_state_l05.pickups.torpedoes++;
            g_space_mission_state_l05.pickups.total++;
            break;
        case 6:
            slot = ship_item_get_owned_level(SHIP_ITEM_MINE);
            if (slot < 0 || g_ship_items_l05[slot].ammo == g_ship_items_l05[slot].max_ammo)
                goto fallback;
            moby_spawn_class_b(object);
            g_space_mission_state_l05.pickups.mines++;
            g_space_mission_state_l05.pickups.total++;
            break;
        case 7:
            slot = ship_item_get_owned_level(SHIP_ITEM_NUKE);
            if (slot < 0 || g_ship_items_l05[slot].ammo == g_ship_items_l05[slot].max_ammo) {
        case 4:
        fallback:
                space_drop_available_reward(object);
                break;
            }
            moby_spawn_class_c(object);
            g_space_mission_state_l05.pickups.class_c++;
            g_space_mission_state_l05.pickups.total++;
            break;
        default:
        ordinary:
            pickup_spawn_homing(object);
            g_space_mission_state_l05.pickups.homing++;
            g_space_mission_state_l05.pickups.total++;
            break;
        }
    }
    if (bonus) {
        chance = g_map_play_counts[g_current_map_index] * 2;
        if (chance > 11)
            chance = 11;
        if (chance >= math_random_int_below(100)) {
            space_pickup_spawn(object);
            g_space_mission_state_l05.pickups.shields++;
            g_space_mission_state_l05.pickups.total++;
        }
    }
}
