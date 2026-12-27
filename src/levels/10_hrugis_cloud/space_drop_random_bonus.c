#include "common.h"
#include "structs/space_mission.h"
#include "structs/ship_item.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/vehicles.h"

extern ShipItem g_ship_items_l10[];
/* Spawn counters: [22..27] per kind, [28] the total. */
extern SpaceMissionState g_space_mission_state_l10;
extern int g_current_map_index __attribute__((sda));
extern int g_deaths_by_level[];
/* The spawners return the new object, or 0. */

/* Drops a reward at the object: one roll in four picks a kind (an unavailable
   kind falls back to another drop). A nonzero bonus adds a second roll whose
   chance in 100 comes from a per-level table, capped at 11. */
void space_drop_random_bonus_l10(char *object, int bonus)
{
    int slot;
    int chance;

    if (math_random_int_below(4) == 0) {
        switch (math_random_int_below(48)) {
        case 0: case 1: case 2: case 3:
            slot = ship_item_get_owned_level(SHIP_ITEM_SHIELD);
            if (slot < 0 || g_ship_items_l10[slot].ammo == g_ship_items_l10[slot].max_ammo)
                goto ordinary;
            space_pickup_spawn(object);
            g_space_mission_state_l10.pickups.shields++;
            g_space_mission_state_l10.pickups.total++;
            break;
        case 5:
            slot = ship_item_get_owned_level(SHIP_ITEM_TORPEDO);
            if (slot < 0 || g_ship_items_l10[slot].ammo == g_ship_items_l10[slot].max_ammo)
                goto fallback;
            moby_spawn_class_a(object);
            g_space_mission_state_l10.pickups.torpedoes++;
            g_space_mission_state_l10.pickups.total++;
            break;
        case 6:
            slot = ship_item_get_owned_level(SHIP_ITEM_MINE);
            if (slot < 0 || g_ship_items_l10[slot].ammo == g_ship_items_l10[slot].max_ammo)
                goto fallback;
            moby_spawn_class_b(object);
            g_space_mission_state_l10.pickups.mines++;
            g_space_mission_state_l10.pickups.total++;
            break;
        case 7:
            slot = ship_item_get_owned_level(SHIP_ITEM_NUKE);
            if (slot < 0 || g_ship_items_l10[slot].ammo == g_ship_items_l10[slot].max_ammo) {
        case 4:
        fallback:
                space_drop_available_reward(object);
                break;
            }
            moby_spawn_class_c(object);
            g_space_mission_state_l10.pickups.class_c++;
            g_space_mission_state_l10.pickups.total++;
            break;
        default:
        ordinary:
            pickup_spawn_homing(object);
            g_space_mission_state_l10.pickups.homing++;
            g_space_mission_state_l10.pickups.total++;
            break;
        }
    }
    if (bonus) {
        chance = g_deaths_by_level[g_current_map_index] * 2;
        if (chance > 11)
            chance = 11;
        if (chance >= math_random_int_below(100)) {
            space_pickup_spawn(object);
            g_space_mission_state_l10.pickups.shields++;
            g_space_mission_state_l10.pickups.total++;
        }
    }
}
