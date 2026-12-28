#include "common.h"
#include "enums/progress_flag.h"
#include "structs/pad.h"
#include "pvars/joba_arena.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "enums/item_id.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/hero.h"
#include "game/render.h"

extern int hero_set_move_state_l11_jp(int action, int animate);
extern u8 g_game_flag_table[];
extern char *g_joba_menu_challenge_table[2] __attribute__((sda));

extern WeaponRow g_weapon_table_l11[];

extern s32 arena_get_challenge_flag_index(s32);
extern void arena_reset_encounter(char *);
extern void joba_menu_draw_header_count_box_jp(char *);

/* Same shape as menu_select_next_usable: the selection moves to the next usable table entry (this
   table has 13 entries and only the record of entry 8 is checked). */
void joba_menu_select_next_jp(Moby *moby) {
    JobaArenaVars *state = moby->pvars;
    s32 i;
    WeaponRow *record;

    if (g_hero.state.current != HERO_STATE_STAND_STILL)
        hero_set_move_state_l11_jp(HERO_STATE_STAND_STILL, 1);
    if (PadPressedWithin((PAD_CROSS | PAD_CIRCLE), 0x3C, 0) != 0) {
        moby_set_state(moby, 7, -1);
        state->selected_challenge = state->challenge;
        g_game_flag_table[PROGRESS_JOBA_ARENA_CHOICE] = state->selected_challenge;
        for (i = state->selected_challenge + 1; i < 0xD; i++) {
            if (g_game_flag_table[arena_get_challenge_flag_index(*(s32 *)(g_joba_menu_challenge_table[i] + 8))] == 0)
                continue;
            if (i >= 0xB && is_challenge_mode() == 0)
                continue;
            if (i == 8) {
                record = (WeaponRow *)&g_weapon_table_l11[g_item_slot_to_record[ITEM_LANCER]].is_weapon;
                if (record->level == 0)
                    continue;
            }
            state->selected_challenge = i;
            g_game_flag_table[PROGRESS_JOBA_ARENA_CHOICE] = state->selected_challenge;
            return;
        }
    } else if (PadPressedWithin(PAD_TRIANGLE, 0x3C, 0) != 0) {
        arena_reset_encounter(moby);
    } else {
        gfx_add_draw_callback_first(joba_menu_draw_header_count_box_jp, moby);
    }
}
