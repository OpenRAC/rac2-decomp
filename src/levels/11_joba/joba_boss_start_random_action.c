#include "common.h"
#include "pvars/joba_arena.h"
#include "structs/music.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern const float g_joba_boss_group_damage_trigger __attribute__((sda));
extern const s32 g_joba_boss_group_losses_trigger __attribute__((sda));
extern float g_joba_boss_hero_damage_trigger __attribute__((sda));
extern float g_joba_boss_low_health_fraction __attribute__((sda));
extern s32 g_joba_boss_action_cooldown __attribute__((sda));
extern s32 g_player_stats;
extern MusicStreamState g_music_state;
extern s32 fast_dec_word_timer(void *);
extern s32 math_random_int_below(s32);
extern int arena_queue_voice_line(char *, int);

/* Collects the actions the Joba boss may use now and starts a random one after a random cooldown. */
void joba_boss_start_random_action(Moby *moby, s32 count_delta, float accum_delta, float level_value) {
    JobaArenaVars *state = moby->pvars;
    MusicStreamState *world = &g_music_state;
    Hero *hero;
    Hero *hero2;
    s32 id23;
    s32 id24;
    s32 off;
    s32 candidates[12];
    s32 *list_ptr;
    s32 num_candidates;
    s32 j;
    s32 k;
    s32 counter;
    float accum;

    if (world->secondary.handle != 0)
        return;
    if (world->queued_secondary_track != -1)
        return;
    if (state->action_delay != 0)
        return;
    num_candidates = 0;
    accum = state->turn_total + accum_delta;
    counter = state->counter + count_delta;
    state->counter = counter;
    state->turn_total = accum;
    if (g_joba_boss_group_damage_trigger < accum || g_joba_boss_group_losses_trigger < counter) {
        list_ptr = candidates;
        for (j = 0; j < 4; j++) {
            s32 id;

            id = j + 0x14;
            if (*(s16 *)((char *)state + 0x2A0 + id * 2) == 0)
                list_ptr[num_candidates++] = id;
        }
        state->counter = 0;
        state->turn_total = 0;
    }
    if (fast_dec_word_timer(&state->timer_1B0) != 0) {
        state->counter = 0;
        state->timer_1B0 = 300;
        state->turn_total = 0;
    }
    if (g_joba_boss_hero_damage_trigger < level_value) {
        list_ptr = candidates;
        for (k = 0; k < 2; k++) {
            s32 id = k + 0x12;

            if (*(s16 *)((char *)state + 0x2A0 + id * 2) == 0)
                list_ptr[num_candidates++] = id;
        }
    }
    hero = &g_hero;
    if ((float)hero->health.hp < (float)g_player_stats * g_joba_boss_low_health_fraction) {
        id23 = 0x18;
        if (state->unk_2D0 == 0)
            candidates[num_candidates++] = id23;
    }
    hero2 = &g_hero;
    if (hero2->health.hp <= 0) {
        id24 = math_random_int_below(2) + 0x19;
        off = id24 * 2;
        if (*(s16 *)((char *)state + off + 0x2A0) == 0)
            candidates[num_candidates++] = id24;
    }
    if (num_candidates != 0) {
        arena_queue_voice_line(moby, candidates[math_random_int_below(num_candidates)]);
        state->action_delay = g_joba_boss_action_cooldown + math_random_int_below(g_joba_boss_action_cooldown);
    }
}
