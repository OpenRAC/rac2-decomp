#include "include_asm.h"
#include "moby_classes.h"
#include "names.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef short s16;
typedef int s32;
typedef float f32;

extern unsigned char *g_moby_l02_pool[3] __attribute__((sda));

extern u32 g_entity_group_lists[];

extern char g_hero_state[];

extern f32 g_arena_tally_sum_weight __attribute__((sda));

extern f32 g_arena_tally_count_weight __attribute__((sda));

extern f32 g_arena_tally_hero_weight __attribute__((sda));

extern u16 g_arena_tally_reload_time __attribute__((sda));

extern void actor_pick_idle_message(char *, s32, f32, f32);

extern int snd_start_in_slot(s32, s32, s32);

extern s32 FastDecTimer(char *);

#define GROUP(off) (*(s32 *)(state + (off)))

/* Counts the entities of the object's group (state word 0x40) whose state byte (+0x20) is not 0xFE,
   0xFD or 1 and that are of one of six kinds, and sums a float of their private data (+0x20; for
   the first four kinds only when it is positive, and then it also counts them). The count, the sum
   and the hero's value at +0x24CC are kept at +0x60, +0x64 and +0x68; the amount each of them
   dropped by since the last call is handed to func_L02_00400720 (a drop of the hero's value also
   starts effect 0x17) and added to the int, float and float fields of the record that the index
   at +0x11C names in the four 16-byte records at the start of the state. A weighted sum over the
   four records (1 for the current one down to 1/4 for the oldest, the three fields scaled by
   D_L02_001B121C, 1218 and 1220) goes to +0x6C; when the timer at +0x11E has run out the index
   steps, the new record is cleared and the timer is reloaded from D_L02_001B1214.

   The unit is built with -g (config/cflags.txt) for the single `nop` retail has in front of the
   weight division: the assembler pads a `div.s` that follows a -g line label by two nops when
   the division is a statement of its own, and by one when the statement shares its source line
   with the two before it, as written here. */
/* Keeps score of the arena's enemies and how much they and the hero have lost recently. */
void arena_update_enemy_tally(char *actor) {
    char *state = *(char **)(actor + 0x68);
    u16 *group_ids;

    if (GROUP(0x40) != 0xFF) {
        group_ids = (u16 *)g_entity_group_lists[GROUP(0x40)];
        if (group_ids != 0) {
            u16 *idCursor = group_ids;
            char *entity;
            s32 alive_count = 0;
            s32 kind;
            f32 health_sum = 0.0f;
            f32 health;

            do {
                entity = (char *)g_moby_l02_pool[0] + ((*idCursor & 0x7FFF) << 8);
                if (entity != 0 && *(u8 *)(entity + 0x20) != 0xFE && *(u8 *)(entity + 0x20) != 0xFD &&
                    *(u8 *)(entity + 0x20) != 1) {
                    kind = *(s16 *)(entity + 0xAA);
                    if (kind == 0x9CA /* moby class 2506 */ || kind == 0xB22 /* moby class 2850 */ || kind == MOBY_CLASS_MEGACORP_SECURITY_ROBOT_FLAMETHROWER || kind == MOBY_CLASS_PX6_BLADEBALL) {
                        health = *(f32 *)(*(char **)(entity + 0x68) + 0x20);
                        health_sum += health;
                        if (health > 0.0f)
                            alive_count++;
                    } else if (kind == MOBY_CLASS_CHAINBLADE || kind == MOBY_CLASS_B2_BRAWLER_LEGS) {
                        alive_count++;
                        health_sum += *(f32 *)(*(char **)(entity + 0x68) + 0x20);
                    }
                }
            } while ((s16)*idCursor++ >= 0);
            {
                char *hero = g_hero_state;
                s32 recency;
                s32 record_index;
                s32 unwrapped_index;
                f32 weight;
                f32 weightedCount;
                f32 weightedSum;
                f32 weightedHero;

                actor_pick_idle_message(actor, *(s32 *)(state + 0x60) - alive_count, *(f32 *)(state + 0x64) - health_sum,
                                  *(f32 *)(state + 0x68) - (f32) * (s32 *)(hero + 0x24CC));
                if (*(f32 *)(state + 0x68) - (f32) * (s32 *)(hero + 0x24CC) > 0.0f)
                    snd_start_in_slot(0x17, 0, 0);
                if (alive_count < *(s32 *)(state + 0x60))
                    *(s32 *)(state + ((s16) * (s16 *)(state + 0x11C) << 4)) +=
                        *(s32 *)(state + 0x60) - alive_count;
                if (health_sum < *(f32 *)(state + 0x64)) {
                    char *health_lost_column = state + 4;
                    f32 *total = (f32 *)(health_lost_column + ((s16) * (s16 *)(state + 0x11C) << 4));

                    *total += *(f32 *)(state + 0x64) - health_sum;
                }
                if ((f32) * (s32 *)(hero + 0x24CC) < *(f32 *)(state + 0x68)) {
                    char *hero_damage_column = state + 8;
                    f32 *total = (f32 *)(hero_damage_column + ((s16) * (s16 *)(state + 0x11C) << 4));

                    *total += *(f32 *)(state + 0x68) - (f32) * (s32 *)(hero + 0x24CC);
                }
                *(f32 *)(state + 0x64) = health_sum;
                *(s32 *)(state + 0x60) = alive_count;
                *(f32 *)(state + 0x68) = (f32) * (s32 *)(hero + 0x24CC);
                weightedCount = 0.0f;
                weightedSum = 0.0f;
                weightedHero = 0.0f;
                for (recency = 4; recency > 0; recency--) {
                    char *health_lost_column;
                    char *hero_damage_column;

                    unwrapped_index = *(s16 *)(state + 0x11C) + recency; record_index = unwrapped_index - unwrapped_index / 4 * 4; weight = 1.0f / (5.0f - (f32)recency);
                    health_lost_column = state + 4;
                    hero_damage_column = state + 8;
                    weightedSum += weight * *(f32 *)(health_lost_column + (record_index << 4));
                    weightedCount += weight * (f32) * (s32 *)(state + (record_index << 4));
                    weightedHero += weight * *(f32 *)(hero_damage_column + (record_index << 4));
                }
                *(f32 *)(state + 0x6C) =
                    g_arena_tally_sum_weight * weightedSum + g_arena_tally_count_weight * weightedCount + g_arena_tally_hero_weight * weightedHero;
                {
                    char *timer = state + 0x11E;

                    if (FastDecTimer(timer)) {
                        char *health_lost_column = state + 4;
                        char *hero_damage_column = state + 8;
                        u16 reload_time = g_arena_tally_reload_time;
                        s32 next;
                        s32 next_index;

                        next = (s16)(*(u16 *)(state + 0x11C) + 1);
                        next_index = next - next / 4 * 4;
                        *(s16 *)(state + 0x11C) = next_index;
                        *(s32 *)(state + ((s16)next_index << 4)) = 0;
                        *(s32 *)(health_lost_column + ((s16) * (s16 *)(state + 0x11C) << 4)) = 0;
                        *(s32 *)(hero_damage_column + ((s16) * (s16 *)(state + 0x11C) << 4)) = 0;
                        *(u16 *)(state + 0x11E) = reload_time;
                    }
                }
            }
        }
    }
}
