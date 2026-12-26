#include "names.h"
/* func_PAL_L11_0044B820, the PAL copy of func_L11_00445DF8: the same C, where scale ref_L11_00445DF8_04 + func_002A77E0(ref_L11_00445DF8_04). */
#include "common.h"
#include "structs/moby.h"

extern const float g_joba_boss_group_damage_trigger __attribute__((sda));
extern const s32 g_joba_boss_group_losses_trigger __attribute__((sda));
extern float g_joba_boss_hero_damage_trigger __attribute__((sda));
extern float g_joba_boss_low_health_fraction __attribute__((sda));
extern s32 g_joba_boss_action_cooldown __attribute__((sda));
extern s32 g_player_stats;
extern char g_music_state[];
extern char g_hero_state[];
extern s32 fast_dec_word_timer(void *);
extern s32 math_random_int_below(s32);
extern int arena_queue_voice_line(char *, int);

/* Picks one of the boss's voice lines that has not been played yet and queues it once the
   accumulated counters pass their limits (PAL copy of joba_boss_start_random_action). */
void joba_boss_start_random_action_pal(Moby *object, s32 count_delta, float amount_delta, float level) {
    char *state = object->pvars;
    Moby *music = g_music_state;
    char *hero;
    char *hero2;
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

    if ((s32)music->pvars != 0)
        return;
    if ((s32)music->pclass != -1)
        return;
    if (*(s32 *)(state + 0x190) != 0)
        return;
    n = 0;
    acc = *(float *)(state + 0x194) + amount_delta;
    count = *(s32 *)(state + 0x198) + count_delta;
    *(s32 *)(state + 0x198) = count;
    *(float *)(state + 0x194) = acc;
    if (g_joba_boss_group_damage_trigger < acc || g_joba_boss_group_losses_trigger < count) {
        lp = list;
        for (j = 0; j < 4; j++) {
            s32 id;

            id = j + 0x14;
            if (*(s16 *)(state + 0x2A0 + id * 2) == 0)
                lp[n++] = id;
        }
        *(s32 *)(state + 0x198) = 0;
        *(s32 *)(state + 0x194) = 0;
    }
    if (fast_dec_word_timer(state + 0x1B0) != 0) {
        *(s32 *)(state + 0x198) = 0;
        *(s32 *)(state + 0x1B0) = 250;
        *(s32 *)(state + 0x194) = 0;
    }
    if (g_joba_boss_hero_damage_trigger < level) {
        lp = list;
        for (k = 0; k < 2; k++) {
            s32 id = k + 0x12;

            if (*(s16 *)(state + 0x2A0 + id * 2) == 0)
                lp[n++] = id;
        }
    }
    hero = g_hero_state;
    if ((float)*(s32 *)(hero + 0x24CC) < (float)g_player_stats * g_joba_boss_low_health_fraction) {
        id23 = 0x18;
        if (*(s16 *)(state + 0x2D0) == 0)
            list[n++] = id23;
    }
    hero2 = g_hero_state;
    if (*(s32 *)(hero2 + 0x24CC) <= 0) {
        id24 = math_random_int_below(2) + 0x19;
        off = id24 * 2;
        if (*(s16 *)(state + off + 0x2A0) == 0)
            list[n++] = id24;
    }
    if (n != 0) {
        arena_queue_voice_line(object, list[math_random_int_below(n)]);
        *(s32 *)(state + 0x190) = (((int)(g_joba_boss_action_cooldown + math_random_int_below(g_joba_boss_action_cooldown)) * 5 + 2) / 6);
    }
}
