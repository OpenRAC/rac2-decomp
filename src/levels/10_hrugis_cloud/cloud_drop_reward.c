#include "common.h"
#include "pvars/cloud_object.h"
#include "structs/moby.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "vector_math.h"

typedef struct { char pad[16]; int limit, value; char tail[16]; } RewardSlot;
extern RewardSlot g_reward_slot_table[];
extern int g_mission_state[];
extern int g_current_map_index __attribute__((sda));
extern int g_map_play_counts[];
extern void moby_spawn_and_count(char *);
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
            slot = table_find_last_used_entry(6);
            if (slot < 0 || g_reward_slot_table[slot].value == g_reward_slot_table[slot].limit)
                goto ordinary;
            space_pickup_spawn(object);
            g_mission_state[24]++;
            g_mission_state[28]++;
            break;
        case 5:
            slot = table_find_last_used_entry(2);
            if (slot < 0 || g_reward_slot_table[slot].value == g_reward_slot_table[slot].limit)
                goto fallback;
            moby_spawn_class_a(object);
            g_mission_state[26]++;
            g_mission_state[28]++;
            break;
        case 6:
            slot = table_find_last_used_entry(3);
            if (slot < 0 || g_reward_slot_table[slot].value == g_reward_slot_table[slot].limit)
                goto fallback;
            moby_spawn_class_b(object);
            g_mission_state[22]++;
            g_mission_state[28]++;
            break;
        case 7:
            slot = table_find_last_used_entry(4);
            if (slot < 0 || g_reward_slot_table[slot].value == g_reward_slot_table[slot].limit) {
        case 4:
        fallback:
                moby_spawn_and_count(object);
                break;
            }
            moby_spawn_class_c(object);
            g_mission_state[27]++;
            g_mission_state[28]++;
            break;
        default:
        ordinary:
            pickup_spawn_homing(object);
            g_mission_state[23]++;
            g_mission_state[28]++;
            break;
        }
    }
    if (bonus) {
        chance = g_map_play_counts[g_current_map_index] * 2;
        if (chance > 11)
            chance = 11;
        if (chance >= math_random_int_below(100)) {
            space_pickup_spawn(object);
            g_mission_state[24]++;
            g_mission_state[28]++;
        }
    }
}
