#include "common.h"
#include "vector_math.h"
#include "game/moby.h"

extern struct Moby *pickup_spawn_homing(struct Moby *caller);
extern struct Moby *space_pickup_spawn(struct Moby *object);
extern int table_find_last_used_entry(int index);

/* Reward slots: a spawn kind is available while value has not reached limit. */
typedef struct { char pad[16]; int limit, value; char tail[16]; } RewardSlot;
extern RewardSlot g_spawn_entry_table[];
/* Spawn counters: [22..27] per kind, [28] the total. */
extern int g_feltzin_challenge_state[];
extern int g_current_map_index __attribute__((sda));
extern int g_map_play_counts[];
/* The spawners return the new object, or 0. */
extern void moby_spawn_and_count(char *);

/* Drops a reward at the object: one roll in four picks a kind (an unavailable
   kind falls back to another drop). A nonzero bonus adds a second roll whose
   chance in 100 comes from a per-level table, capped at 22. */
/* Drops a random reward where the object was, with a possible bonus drop. */
void space_drop_random_bonus(char *object, int bonus)
{
    int slot;
    int chance;

    if (math_random_int_below(4) == 0) {
        switch (math_random_int_below(48)) {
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
                moby_spawn_and_count(object);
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
        if (chance > 22)
            chance = 22;
        if (chance >= math_random_int_below(100)) {
            space_pickup_spawn(object);
            g_feltzin_challenge_state[24]++;
            g_feltzin_challenge_state[28]++;
        }
    }
}
