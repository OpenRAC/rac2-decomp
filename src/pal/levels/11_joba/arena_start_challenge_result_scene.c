#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/ui.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/save.h"

extern unsigned char g_game_flag_table[0x100];
extern int g_challenge_score_words[2];
extern int g_player_bolts;
extern unsigned char g_item_enabled_flags __attribute__((sda));
extern int g_scene_trigger_flag_alt;
extern int arena_get_challenge_flag_index(int);
extern int arena_queue_voice_line(char *, int);
extern int moby_compute_scaled_entry_value_shifted(int);
extern void module_l00_call_handler_with_arg_4_pal(int);
extern void value_set_entry_by_index_pal(int, int);

/* Starts the next scene for a1 and counts the entry, as scene_start_count_views does in level 2. For
   a1 == 0 and a1 == 1 with no count yet it plays scene 1 or 3 and keeps the hero's word at
   +0x22C8; otherwise it takes scene math_random_int_below(2) + 0x1E, adds the two scores and starts
   module_l00_call_handler_with_arg_4_pal(0x168). For a1 == 10
   with the once-only byte clear it sets it, starts snd_play_from_global_bank and raises g_scene_trigger_flag_alt. */
void arena_start_challenge_result_scene_pal(Moby *arena, int challenge) {
    char *state = arena->pvars;
    int saved;
    int reward;

    if (challenge == 0 && g_game_flag_table[arena_get_challenge_flag_index(0)] == 0) {
        saved = g_hero.pending_item[0];
        arena_queue_voice_line(arena, 1);
        help_unlock_entry(0x13);
        moby_handle_request_slot_state(0x13);
        g_hero.pending_item[0] = saved;
    } else if (challenge == 1 && g_game_flag_table[arena_get_challenge_flag_index(1)] == 0) {
        saved = g_hero.pending_item[0];
        arena_queue_voice_line(arena, 3);
        help_unlock_entry(0x33);
        g_hero.pending_item[0] = saved;
    } else {
        arena_queue_voice_line(arena, math_random_int_below(2) + 0x1E);
        g_challenge_score_words[1] = g_challenge_score_words[1] + moby_compute_scaled_entry_value_shifted(challenge);
        reward = moby_compute_scaled_entry_value(challenge);
        *(int *)(state + 0x1E0) = reward;
        g_player_bolts = g_player_bolts + reward;
        module_l00_call_handler_with_arg_4_pal(0x12C);
    }
    if (challenge == 10 && g_item_enabled_flags == 0) {
        g_item_enabled_flags = 1;
        snd_play_from_global_bank(1, 0, 0);
        value_set_entry_by_index_pal(0x1233, -1);
        g_scene_trigger_flag_alt = 1;
    }
    g_game_flag_table[arena_get_challenge_flag_index(challenge)] += 1;
    MemcardSave(0, -1);
}
