#include "common.h"
#include "pvars/endako_boss.h"
#include "structs/music.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern void endako_boss_start_voice_line_pal(u8 *, int);
extern int math_random_int_below(int);
extern float math_random_float_range(float, float);
extern void anim_start_blended_pal(int, int, int, int);
extern int snd_resume_music_stream(void);
extern int fast_dec_word_timer(void *);
extern MusicStreamState g_music_state;
extern float g_endako_boss_health_ratio __attribute__((sda));

/* Picks which boss voice line to play from what the boss and the hero are doing and from the
   boss's health dropping past 80, 60, 40 and 20 percent. */
void endako_boss_play_voice_lines_pal(Moby *entity) {
    EndakoBossVars *state = entity->pvars;
    float ratio = state->info.health / (float)state->info.max_health;
    if (entity->state == 2 && !state->voice_13_done) endako_boss_start_voice_line_pal(entity, 13);
    if (entity->state == 6 && !state->voice_3_done) {
        if (math_random_float_range(0, 1) > 0.3f) endako_boss_start_voice_line_pal(entity, 1);
        else endako_boss_start_voice_line_pal(entity, 0);
    }
    if (entity->state >= 6) {
        if (entity->state == 15 && !state->voice_3_done_2) endako_boss_start_voice_line_pal(entity, 3);
        if (g_hero.state.current == HERO_STATE_DYING && !g_hero.state_timer) {
            int choice = math_random_int_below(3);
            if (choice == 0) endako_boss_start_voice_line_pal(entity, 8);
            else if (choice == 1) {
                endako_boss_start_voice_line_pal(entity, 9);
                g_hero.death_hold_timer = 0xC8;
            }
        }
        if (g_hero.state.control_mode == HERO_MODE_HURT && !g_hero.state_timer) {
            if (math_random_int_below(5) == 0 && !state->voice_10_done) endako_boss_start_voice_line_pal(entity, 10);
        }
        if (ratio < 0.8f && g_endako_boss_health_ratio >= 0.8f && !math_random_int_below(2)) {
            endako_boss_start_voice_line_pal(entity, 2);
        } else if (ratio < 0.6f && g_endako_boss_health_ratio >= 0.6f && !math_random_int_below(2)) {
            endako_boss_start_voice_line_pal(entity, 5);
        } else if (ratio < 0.4f && g_endako_boss_health_ratio >= 0.4f && !math_random_int_below(2)) {
            endako_boss_start_voice_line_pal(entity, 6);
        } else if (ratio < 0.2f && g_endako_boss_health_ratio >= 0.2f && !math_random_int_below(2)) {
            endako_boss_start_voice_line_pal(entity, 4);
        }
        g_endako_boss_health_ratio = ratio;
    }
    if (g_music_state.secondary.state == STREAM_READY && g_music_state.secondary.track < 6000) {
        anim_start_blended_pal((s32)state->eased_child, 1, 0, 8);
        snd_resume_music_stream();
    }
    fast_dec_word_timer(&state->voice_delay);
}
