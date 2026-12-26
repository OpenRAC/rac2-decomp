#include "names.h"
/* func_PAL_L11_0044B820, the PAL copy of func_L11_00445DF8: the same C, where scale ref_L11_00445DF8_04 + func_002A77E0(ref_L11_00445DF8_04). */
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

/* Picks one of the boss's voice lines that has not been played yet and queues it once the
   accumulated counters pass their limits (PAL copy of joba_boss_start_random_action). */
void joba_boss_start_random_action_pal(Moby *object, s32 count_delta, float amount_delta, float level) {
    JobaArenaVars *state = object->pvars;
    MusicStreamState *music = &g_music_state;
    Hero *hero;
    Hero *hero2;
    s32 id23;
    s32 id24;
    s32 off;
    s32 list[12];
    s32 *lp;
    s32 n;
    s32 j;
    s32 k;
    s32 count;
    float acc;

    if (music->secondary.handle != 0)
        return;
    if (music->queued_secondary_track != -1)
        return;
    if (state->action_delay != 0)
        return;
    n = 0;
    acc = state->turn_total + amount_delta;
    count = state->counter + count_delta;
    state->counter = count;
    state->turn_total = acc;
    if (g_joba_boss_group_damage_trigger < acc || g_joba_boss_group_losses_trigger < count) {
        lp = list;
        for (j = 0; j < 4; j++) {
            s32 id;

            id = j + 0x14;
            if (*(s16 *)((char *)state + 0x2A0 + id * 2) == 0)
                lp[n++] = id;
        }
        state->counter = 0;
        state->turn_total = 0;
    }
    if (fast_dec_word_timer(&state->timer_1B0) != 0) {
        state->counter = 0;
        state->timer_1B0 = 250;
        state->turn_total = 0;
    }
    if (g_joba_boss_hero_damage_trigger < level) {
        lp = list;
        for (k = 0; k < 2; k++) {
            s32 id = k + 0x12;

            if (*(s16 *)((char *)state + 0x2A0 + id * 2) == 0)
                lp[n++] = id;
        }
    }
    hero = &g_hero;
    if ((float)hero->health.hp < (float)g_player_stats * g_joba_boss_low_health_fraction) {
        id23 = 0x18;
        if (state->unk_2D0 == 0)
            list[n++] = id23;
    }
    hero2 = &g_hero;
    if (hero2->health.hp <= 0) {
        id24 = math_random_int_below(2) + 0x19;
        off = id24 * 2;
        if (*(s16 *)((char *)state + off + 0x2A0) == 0)
            list[n++] = id24;
    }
    if (n != 0) {
        arena_queue_voice_line(object, list[math_random_int_below(n)]);
        state->action_delay = (((int)(g_joba_boss_action_cooldown + math_random_int_below(g_joba_boss_action_cooldown)) * 5 + 2) / 6);
    }
}
