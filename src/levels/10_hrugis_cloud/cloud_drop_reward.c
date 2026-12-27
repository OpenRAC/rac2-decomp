#include "common.h"
#include "structs/space_mission.h"
#include "structs/ship_item.h"
#include "pvars/cloud_object.h"
#include "structs/moby.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "vector_math.h"

extern ShipItem g_ship_items_l10[];
extern SpaceMissionState g_space_mission_state_l10;
extern int g_current_map_index __attribute__((sda));
extern int g_deaths_by_level[];
extern int g_cloud_reward_dropped __attribute__((sda));

/* Select an available reward kind, update the per-kind and total spawn counts,
 * and optionally roll an additional reward using the current level chance. */
void cloud_drop_reward(Moby *object, int bonus)
{
    int slot;
    int chance;

    if (math_random_int_below(((CloudObjectVars *)object->pvars)->drop_chance) == 0 || !g_cloud_reward_dropped) {
        slot = math_random_int_below(48);
        g_cloud_reward_dropped = 1;
        switch (slot) {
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
                moby_spawn_and_count(object);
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
