#include "common.h"
#include "structs/space_mission.h"
#include "structs/ship_item.h"
#include "vector_math.h"
#include "game/moby.h"

extern struct Moby *pickup_spawn_homing(struct Moby *caller);
extern struct Moby *space_pickup_spawn(struct Moby *object);
extern int ship_item_get_owned_level(int index);

extern ShipItem g_ship_items_l05[];
/* Spawn counters: [22..27] per kind, [28] the total. */
extern SpaceMissionState g_space_mission_state_l05;
extern int g_current_map_index __attribute__((sda));
extern int g_deaths_by_level[];
/* The spawners return the new object, or 0. */
extern void moby_spawn_and_count(char *);

/* Drops a reward at the object: one roll in four picks a kind (an unavailable
   kind falls back to another drop). A nonzero bonus adds a second roll whose
   chance in 100 comes from a per-level table, capped at 22. */
/* Drops a random reward where the object was, with a possible bonus drop. */
void space_drop_random_bonus_l05(char *object, int bonus)
{
    int slot;
    int chance;

    if (math_random_int_below(4) == 0) {
        switch (math_random_int_below(48)) {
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
                moby_spawn_and_count(object);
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
        chance = g_deaths_by_level[g_current_map_index] * 2;
        if (chance > 22)
            chance = 22;
        if (chance >= math_random_int_below(100)) {
            space_pickup_spawn(object);
            g_space_mission_state_l05.pickups.shields++;
            g_space_mission_state_l05.pickups.total++;
        }
    }
}
