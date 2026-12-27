#include "common.h"
#include "structs/music.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/endako_boss.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/math.h"
#include "game/animation.h"

extern void endako_boss_start_voice_line(u8 *, int);
extern float g_endako_boss_health_ratio __attribute__((sda));
/* Picks boss voice lines to play based on its health, its state and what the hero is doing. */
void endako_boss_play_voice_lines(Moby *entity) {
    EndakoBossVars *state = entity->pvars;
    float ratio = state->info.health / (float)state->info.max_health;
    if (entity->state == ENDAKO_BOSS_FLIES_ALONG_PATH && !state->voice_13_done) endako_boss_start_voice_line(entity, 13);
    if (entity->state == ENDAKO_BOSS_STANDS && !state->voice_3_done) {
        if (math_random_float_range(0, 1) > 0.3f) endako_boss_start_voice_line(entity, 1);
        else endako_boss_start_voice_line(entity, 0);
    }
    if (entity->state >= ENDAKO_BOSS_STANDS) {
        if (entity->state == ENDAKO_BOSS_DIES && !state->voice_3_done_2) endako_boss_start_voice_line(entity, 3);
        if (g_hero.state.current == HERO_STATE_DYING && !g_hero.state_timer) {
            int choice = math_random_int_below(3);
            if (choice == 0) endako_boss_start_voice_line(entity, 8);
            else if (choice == 1) {
                endako_boss_start_voice_line(entity, 9);
                g_hero.death_hold_timer = 0xF0;
            }
        }
        if (g_hero.state.control_mode == HERO_MODE_HURT && !g_hero.state_timer) {
            if (math_random_int_below(5) == 0 && !state->voice_10_done) endako_boss_start_voice_line(entity, 10);
        }
        if (ratio < 0.8f && g_endako_boss_health_ratio >= 0.8f && !math_random_int_below(2)) {
            endako_boss_start_voice_line(entity, 2);
        } else if (ratio < 0.6f && g_endako_boss_health_ratio >= 0.6f && !math_random_int_below(2)) {
            endako_boss_start_voice_line(entity, 5);
        } else if (ratio < 0.4f && g_endako_boss_health_ratio >= 0.4f && !math_random_int_below(2)) {
            endako_boss_start_voice_line(entity, 6);
        } else if (ratio < 0.2f && g_endako_boss_health_ratio >= 0.2f && !math_random_int_below(2)) {
            endako_boss_start_voice_line(entity, 4);
        }
        g_endako_boss_health_ratio = ratio;
    }
    if (g_music_state.secondary.state == STREAM_READY && g_music_state.secondary.track < 6000) {
        anim_start_blended(state->eased_child, 1, 0, 10);
        snd_resume_music_stream();
    }
    fast_dec_word_timer(&state->voice_delay);
}
