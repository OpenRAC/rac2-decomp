#include "common.h"
#include "moby_classes.h"
#include "pal_frames.h"
#include "structs/moby.h"
#include "structs/moby_blocks.h"
#include "structs/hero.h"
#include "pvars/maktar_nebula_arena.h"
#include "game/audio.h"
#include "game/math.h"

/* arena_update_enemy_tally_pal, the PAL copy of arena_update_enemy_tally: the same C, where the timer reload is
   read as a word and scaled for 50 Hz at the store, and the callee is actor_pick_idle_message_pal. */


extern Moby *g_moby_pool_start_l02[3] __attribute__((sda));

extern u32 g_moby_group_lists_l02[];


extern f32 g_arena_tally_sum_weight __attribute__((sda));

extern f32 g_arena_tally_count_weight __attribute__((sda));

extern f32 g_arena_tally_hero_weight __attribute__((sda));

extern s32 g_arena_tally_reload_time __attribute__((sda));

extern void actor_pick_idle_message_pal(char *, s32, f32, f32);


/* Counts the entities of the object's group (state word 0x40) whose state byte (+0x20) is not 0xFE,
   0xFD or 1 and that are of one of six kinds, and sums a float of their private data (+0x20; for
   the first four kinds only when it is positive, and then it also counts them). The count, the sum
   and the hero's value at +0x24CC are kept at +0x60, +0x64 and +0x68; the amount each of them
   dropped by since the last call is handed to actor_pick_idle_message_pal (a drop of the hero's value also
   starts effect 0x17) and added to the int, float and float fields of the record that the index
   at +0x11C names in the four 16-byte records at the start of the state. A weighted sum over the
   four records (1 for the current one down to 1/4 for the oldest, the three fields scaled by
   g_arena_tally_count_weight, 1218 and 1220) goes to +0x6C; when the timer at +0x11E has run out the index
   steps, the new record is cleared and the timer is reloaded from g_arena_tally_reload_time.

   The unit is built with -g (config/cflags.txt) for the single `nop` retail has in front of the
   weight division: the assembler pads a `div.s` that follows a -g line label by two nops when
   the division is a statement of its own, and by one when the statement shares its source line
   with the two before it, as written here. */
void arena_update_enemy_tally_pal(Moby *actor) {
    MaktarNebulaArenaVars *state = actor->pvars;
    u16 *group_ids;

    if (state->fighter_group != 0xFF) {
        group_ids = (u16 *)g_moby_group_lists_l02[state->fighter_group];
        if (group_ids != 0) {
            u16 *idCursor = group_ids;
            Moby *entity;
            s32 count = 0;
            s32 kind;
            f32 sum = 0.0f;
            f32 value;

            do {
                entity = (char *)g_moby_pool_start_l02[0] + ((*idCursor & 0x7FFF) << 8);
                if (entity != 0 && entity->state != MOBY_FREE && entity->state != MOBY_DELETED &&
                    entity->state != 1) {
                    kind = entity->oclass;
                    if (kind == MOBY_CLASS_MEGACORP_GLADIATOR || kind == MOBY_CLASS_MSR_CHAINSAW_MODEL || kind == MOBY_CLASS_MEGACORP_SECURITY_ROBOT_FLAMETHROWER || kind == MOBY_CLASS_PX6_BLADEBALL) {
                        value = ((EnemyVars *)entity->pvars)->info.health;
                        sum += value;
                        if (value > 0.0f)
                            count++;
                    } else if (kind == MOBY_CLASS_CHAINBLADE || kind == MOBY_CLASS_B2_BRAWLER_LEGS) {
                        count++;
                        sum += ((EnemyVars *)entity->pvars)->info.health;
                    }
                }
            } while ((s16)*idCursor++ >= 0);
            {
                s32 recency;
                s32 record_index;
                s32 slot_sum;
                f32 weight;
                f32 weightedCount;
                f32 weightedSum;
                f32 weightedHero;

                actor_pick_idle_message_pal(actor, state->alive_count - count, state->health_sum - sum,
                                  state->round_health - (f32) g_hero.health.hp);
                if (state->round_health - (f32) g_hero.health.hp > 0.0f)
                    snd_start_in_slot(0x17, 0, 0);
                if (count < state->alive_count)
                    *(s32 *)((char *)state + ((s16) state->unwrapped_index << 4)) +=
                        state->alive_count - count;
                if (sum < state->health_sum) {
                    char *health_lost_column = (char *)state + 4;
                    f32 *total = (f32 *)(health_lost_column + ((s16) state->unwrapped_index << 4));

                    *total += state->health_sum - sum;
                }
                if ((f32) g_hero.health.hp < state->round_health) {
                    char *hero_damage_column = (char *)state + 8;
                    f32 *total = (f32 *)(hero_damage_column + ((s16) state->unwrapped_index << 4));

                    *total += state->round_health - (f32) g_hero.health.hp;
                }
                state->health_sum = sum;
                state->alive_count = count;
                state->round_health = (f32) g_hero.health.hp;
                weightedCount = 0.0f;
                weightedSum = 0.0f;
                weightedHero = 0.0f;
                for (recency = 4; recency > 0; recency--) {
                    char *health_lost_column;
                    char *hero_damage_column;

                    slot_sum = state->unwrapped_index + recency; record_index = slot_sum - slot_sum / 4 * 4; weight = 1.0f / (5.0f - (f32)recency);
                    health_lost_column = (char *)state + 4;
                    hero_damage_column = (char *)state + 8;
                    weightedSum += weight * *(f32 *)(health_lost_column + (record_index << 4));
                    weightedCount += weight * (f32) * (s32 *)((char *)state + (record_index << 4));
                    weightedHero += weight * *(f32 *)(hero_damage_column + (record_index << 4));
                }
                state->score_now =
                    g_arena_tally_sum_weight * weightedSum + g_arena_tally_count_weight * weightedCount + g_arena_tally_hero_weight * weightedHero;
                {
                    char *timer = &state->reload_time;

                    if (FastDecTimer(timer)) {
                        char *health_lost_column = (char *)state + 4;
                        char *hero_damage_column = (char *)state + 8;
                        s32 reload = g_arena_tally_reload_time;
                        s32 next;
                        s32 next_index;

                        next = (s16)((u16)state->unwrapped_index + 1);
                        next_index = next - next / 4 * 4;
                        state->unwrapped_index = next_index;
                        *(s32 *)((char *)state + ((s16)next_index << 4)) = 0;
                        *(s32 *)(health_lost_column + ((s16) state->unwrapped_index << 4)) = 0;
                        *(s32 *)(hero_damage_column + ((s16) state->unwrapped_index << 4)) = 0;
                        state->reload_time = PAL_FRAMES(reload);
                    }
                }
            }
        }
    }
}
