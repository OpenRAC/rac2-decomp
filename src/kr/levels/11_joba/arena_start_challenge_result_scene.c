#include "common.h"
#include "structs/arena.h"
#include "enums/item_id.h"
#include "enums/text_id_kr.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/joba_arena.h"
#include "game/moby.h"
#include "game/ui.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "game/save.h"

extern void ui_show_meter_l00_kr(int argument);
extern void msg_box_show_short_text_id_kr(int first, int second);

extern unsigned char g_game_flag_table[0x100];

extern int g_challenge_score_words[2];

extern int g_player_bolts;

extern unsigned char g_skill_points __attribute__((sda));

extern int g_scene_trigger_flag_alt;

extern int arena_get_challenge_flag_index(int);

extern int arena_queue_voice_line(char *, int);

/* Starts the scene that follows a finished challenge and records that the challenge was done. */
void arena_start_challenge_result_scene_kr(Moby *obj, int challengeIndex) {
    JobaArenaVars *state = (JobaArenaVars *)obj->pvars;
    int saved;
    int score;

    if (challengeIndex == JOBA_CHALLENGE_GRAVITY_BOOTS && g_game_flag_table[arena_get_challenge_flag_index(JOBA_CHALLENGE_GRAVITY_BOOTS)] == 0) {
        saved = g_hero.pending_item[0];
        arena_queue_voice_line(obj, 1);
        give_item(ITEM_GRAVITY_BOOTS);
        hero_equip_item(ITEM_GRAVITY_BOOTS);
        g_hero.pending_item[0] = saved;
    } else if (challengeIndex == JOBA_CHALLENGE_INFILTRATOR && g_game_flag_table[arena_get_challenge_flag_index(JOBA_CHALLENGE_INFILTRATOR)] == 0) {
        saved = g_hero.pending_item[0];
        arena_queue_voice_line(obj, 3);
        give_item(ITEM_INFILTRATOR);
        g_hero.pending_item[0] = saved;
    } else {
        arena_queue_voice_line(obj, math_random_int_below(2) + 0x1E);
        g_challenge_score_words[1] = g_challenge_score_words[1] + arena_get_prize_experience(challengeIndex);
        score = arena_get_prize(challengeIndex);
        *(int *)&state->score = score;
        g_player_bolts = g_player_bolts + score;
        ui_show_meter_l00_kr(0x168);
    }
    if (challengeIndex == JOBA_CHALLENGE_IMPOSSIBLE && g_skill_points == 0) {
        g_skill_points = 1;
        snd_play_from_global_bank(1, 0, 0);
        msg_box_show_short_text_id_kr(TEXT_YOU_GOT_A_SKILL_POINT, -1);
        g_scene_trigger_flag_alt = 1;
    }
    g_game_flag_table[arena_get_challenge_flag_index(challengeIndex)] += 1;
    MemcardSave(0, -1);
}
