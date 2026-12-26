#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct EndakoBossPalVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 ratio;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ u8 pad_26[0x29E];
    /* 0x2C4 */ s32 unk_2C4;
    /* 0x2C8 */ u8 pad_2C8[0x148];
    /* 0x410 */ u16 unk_410;
} EndakoBossPalVars;

extern void endako_boss_start_voice_line_pal(u8 *, int);
extern int math_random_int_below(int);
extern float math_random_float_range(float, float);
extern void anim_start_blended_pal(int, int, int, int);
extern int snd_resume_music_stream(void);
extern int fast_dec_word_timer(void *);
typedef struct { u8 pad[0x6C]; short id; u8 pad2[4]; short mode; } Voice;
extern Voice g_music_state;
extern float g_endako_boss_health_ratio __attribute__((sda));

/* Picks which boss voice line to play from what the boss and the hero are doing and from the
   boss's health dropping past 80, 60, 40 and 20 percent. */
void endako_boss_play_voice_lines_pal(Moby *entity) {
    EndakoBossPalVars *state = entity->pvars;
    float ratio = state->ratio / (float)state->unk_24;
    if (entity->state == 2 && !((u8 *)state)[0x41D]) endako_boss_start_voice_line_pal(entity, 13);
    if (entity->state == 6 && !state->unk_410) {
        if (math_random_float_range(0, 1) > 0.3f) endako_boss_start_voice_line_pal(entity, 1);
        else endako_boss_start_voice_line_pal(entity, 0);
    }
    if (entity->state >= 6) {
        if (entity->state == 15 && !((u8 *)state)[0x413]) endako_boss_start_voice_line_pal(entity, 3);
        if (g_hero.state.current == HERO_STATE_DYING && !g_hero.state_timer) {
            int choice = math_random_int_below(3);
            if (choice == 0) endako_boss_start_voice_line_pal(entity, 8);
            else if (choice == 1) {
                endako_boss_start_voice_line_pal(entity, 9);
                g_hero.unk_21E = 0xC8;
            }
        }
        if (g_hero.state.control_mode == HERO_MODE_HURT && !g_hero.state_timer) {
            if (math_random_int_below(5) == 0 && !((u8 *)state)[0x41A]) endako_boss_start_voice_line_pal(entity, 10);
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
    if (g_music_state.mode == 3 && g_music_state.id < 6000) {
        anim_start_blended_pal(state->unk_2C4, 1, 0, 8);
        snd_resume_music_stream();
    }
    fast_dec_word_timer((u8 *)state + 0x408);
}
