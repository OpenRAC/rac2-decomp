#include "include_asm.h"
#include "common.h"

/* Reward slots: a spawn kind is available while value has not reached limit. */
typedef struct { char pad[16]; int limit, value; char tail[16]; } RewardSlot;
extern RewardSlot g_spawn_entry_table[];
/* Spawn counters: [22..27] per kind, [28] the total. */
extern int g_feltzin_challenge_state[];
extern int g_current_map_index __attribute__((sda));
extern int g_map_play_counts[];
extern int math_random_int_below(int);
extern int table_find_last_used_entry(int);
/* The spawners return the new object, or 0. */
extern char *space_pickup_spawn(char *);
extern char *moby_spawn_class_a(char *);
extern char *moby_spawn_class_b(char *);
extern char *moby_spawn_class_c(char *);
extern void space_drop_available_reward(char *);
extern int g_burst_initialized_flag __attribute__((sda));
extern char *pickup_spawn_homing(char *);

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
            slot = table_find_last_used_entry(6);
            if (slot < 0 || g_spawn_entry_table[slot].value == g_spawn_entry_table[slot].limit)
                goto ordinary;
            space_pickup_spawn(object);
            g_feltzin_challenge_state[24]++;
            g_feltzin_challenge_state[28]++;
            break;
        case 5:
            slot = table_find_last_used_entry(2);
            if (slot < 0 || g_spawn_entry_table[slot].value == g_spawn_entry_table[slot].limit)
                goto fallback;
            moby_spawn_class_a(object);
            g_feltzin_challenge_state[26]++;
            g_feltzin_challenge_state[28]++;
            break;
        case 6:
            slot = table_find_last_used_entry(3);
            if (slot < 0 || g_spawn_entry_table[slot].value == g_spawn_entry_table[slot].limit)
                goto fallback;
            moby_spawn_class_b(object);
            g_feltzin_challenge_state[22]++;
            g_feltzin_challenge_state[28]++;
            break;
        case 7:
            slot = table_find_last_used_entry(4);
            if (slot < 0 || g_spawn_entry_table[slot].value == g_spawn_entry_table[slot].limit) {
        case 4:
        fallback:
                space_drop_available_reward(object);
                break;
            }
            moby_spawn_class_c(object);
            g_feltzin_challenge_state[27]++;
            g_feltzin_challenge_state[28]++;
            break;
        default:
        ordinary:
            pickup_spawn_homing(object);
            g_feltzin_challenge_state[23]++;
            g_feltzin_challenge_state[28]++;
            break;
        }
    }
    if (bonus) {
        chance = g_map_play_counts[g_current_map_index] * 2;
        if (chance > 11)
            chance = 11;
        if (chance >= math_random_int_below(100)) {
            space_pickup_spawn(object);
            g_feltzin_challenge_state[24]++;
            g_feltzin_challenge_state[28]++;
        }
    }
}
