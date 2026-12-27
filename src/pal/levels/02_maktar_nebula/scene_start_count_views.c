#include "common.h"
#include "enums/item_id.h"
#include "pvars/maktar_nebula_arena.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/ui.h"
#include "game/gameplay.h"
#include "game/save.h"

extern u8 g_game_flag_table[];
extern int g_challenge_score_words[2];
extern int g_player_bolts;
extern int arena_get_challenge_save_index(int);
extern int arena_start_announcer_message(char *, int);

/* With challenge == 0 and no count yet for arena_get_challenge_save_index(0), plays the hero's scene 7 with its
   word at +0x22C8 kept; otherwise picks the scene from challenge (6, 0xB or a random one), adds the
   two scores and starts ui_show_meter_l00(0x168). Then counts the entry. The unit is built with
   -frac2-gcse-unsplit-edges and -frac2-keep-block-order (config/cflags.txt): the high half of
   g_game_flag_table is computed in the entry block, and the switch keeps its `b default` with the
   default body last, as in retail. `+= 1` keeps the counter's address out of the call. */
void scene_start_count_views_pal(Moby *moby, int sceneKind) {
    MaktarNebulaArenaVars *state = (MaktarNebulaArenaVars *)moby->pvars;
    int savedWord;
    int score;

    if (sceneKind == 0 && g_game_flag_table[arena_get_challenge_save_index(0)] == 0) {
        savedWord = g_hero.pending_item[0];
        arena_start_announcer_message(moby, 7);
        give_item(ITEM_ELECTROLYZER);
        hero_equip_item(ITEM_ELECTROLYZER);
        g_hero.pending_item[0] = savedWord;
    } else {
        switch (sceneKind) {
        case 6:
            arena_start_announcer_message(moby, 8);
            break;
        case 0xB:
            arena_start_announcer_message(moby, 9);
            break;
        default:
            arena_start_announcer_message(moby, math_random_int_below(5) + 2);
            break;
        }
        g_challenge_score_words[1] = g_challenge_score_words[1] + moby_compute_scaled_entry_value_shifted(sceneKind);
        score = moby_compute_scaled_entry_value(sceneKind);
        *(int *)&state->score = score;
        g_player_bolts = g_player_bolts + score;
        ui_show_meter_l00(0x12C);
    }
    g_game_flag_table[arena_get_challenge_save_index(sceneKind)] += 1;
    MemcardSave(0, -1);
}
