#include "common.h"
#include "structs/arena.h"
#include "enums/text_id_pal.h"
#include "enums/progress_flag.h"
#include "globals/player_stats.h"
#include "structs/pad.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/maktar_nebula_arena.h"
#include "enums/item_id.h"
#include "game/text.h"
#include "game/moby.h"
#include "game/render.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/math.h"

extern void arena_draw_menu_help_prompts(char *, int);
extern void FontPrintScaled(float, float, long long, char *, float, int, long long, char *);
extern int sprintf(char *, char *, ...);
extern int arena_get_challenge_save_index(int);
extern unsigned char g_game_flag_table[0x100];
extern unsigned char g_pal_region_mode;
extern int g_text_x_by_mode_l02[2] __attribute__((sda));
extern float g_text_print_scale_l02 __attribute__((sda));
extern int g_text_print_color_l02 __attribute__((sda));
extern int g_text_window_coord_a_l02 __attribute__((sda));
extern int g_text_window_large_param_l02 __attribute__((sda));
extern int g_font_window_flags_a_l02 __attribute__((sda));
extern int g_text_window_coord_b_l02 __attribute__((sda));
extern int g_text_window_small_param_l02 __attribute__((sda));
extern int g_font_window_flags_b_l02 __attribute__((sda));
extern int g_text_window_coord_c_l02 __attribute__((sda));
extern int g_text_window_coord_d_l02 __attribute__((sda));
extern int g_font_window_param_c_l02 __attribute__((sda));
extern int g_text_window_coord_e_l02;
extern int g_font_window_param_a_l02;
extern int g_font_window_param_b_l02;
extern float g_text_layout_scale_l02;
extern int g_text_layout_mode_l02;
extern char g_str_level_debug_format[];
extern char g_str_effect_texture_l02[];

static __inline__ int scaled_coord(int value, float scale, float half, int active)
{
    int mode = g_text_layout_mode_l02;
    float scaled = (float)value * scale + half;
    int result = (int)scaled;

    if (result != 0 && mode == active)
        scaled = 1.0f;
    return result;
}

/* arena_draw_info_panel_pal, the PAL copy of arena_draw_info_panel (src/levels/02_maktar_nebula/
   arena_draw_info_panel.c) with this release's data and text ids; the first x is taken per language
   from g_text_x_by_mode_l02. Its data is named D_PAL_L02_<PAL address>: several D_L02_ spellings
   of these addresses already name other data in functions linked into this level. */
void arena_draw_info_panel_pal(Moby *actor) {
    char rect[0x20];
    char lineBuf[0x70];
    MaktarNebulaArenaVars *state;
    char *text;
    char *msg;
    float x, scale, half;
    int titleY, boxX, boxY, boxHeight, one;

    arena_draw_menu_help_prompts(actor, 0);
    half = 0.5f;
    state = actor->pvars;
    text = (char *)GetLocalizedString(TEXT_CONGRATULATIONS);
    one = 1;
    scale = g_text_layout_scale_l02;
    x = (float)g_text_x_by_mode_l02[g_pal_region_mode];
    titleY = scaled_coord(g_text_window_coord_a_l02, scale, half, one);
    FontPrintScaled(x, (float)titleY, g_text_print_color_l02, text, g_text_print_scale_l02, -1,
                  GetEffectTextureDescriptor(1), g_str_effect_texture_l02);
    scale = g_text_layout_scale_l02;
    boxX = scaled_coord(g_text_window_coord_d_l02, scale, half, one);
    boxY = scaled_coord(g_text_window_coord_e_l02, scale, half, one);
    boxHeight = scaled_coord(g_text_window_coord_b_l02, scale, half, one);
    FontSetWindow(rect, boxX, boxY, g_font_window_param_a_l02, g_font_window_param_b_l02, g_font_window_flags_a_l02, boxHeight,
                  g_font_window_param_c_l02, 3);
    if (state->selected_challenge == MAKTAR_CHALLENGE_ELECTROLYZER && g_game_flag_table[arena_get_challenge_save_index(MAKTAR_CHALLENGE_ELECTROLYZER)] < 2) {
        text = (char *)GetLocalizedString(TEXT_YOU_HAVE_EARNED_AN_ELECTROLYZER);
        text_draw_window_large(rect, g_text_window_large_param_l02, text, strlen(text));
    } else {
        text = (char *)GetLocalizedString(TEXT_YOU_HAVE_WON);
        msg = (char *)GetLocalizedString(TEXT_BOLTS);
        sprintf(lineBuf, g_str_level_debug_format, text, state->score, msg);
        text_draw_window_large(rect, g_text_window_large_param_l02, lineBuf, strlen(lineBuf));
    }
    text = (char *)GetLocalizedString(TEXT_EXIT_THE_ARENA_OR_CONTINUE_FIGHTING_TO_EARN);
    {
        float half = 0.5f;
        int one = 1;

        scale = g_text_layout_scale_l02;
        boxX = scaled_coord(g_text_window_coord_d_l02, scale, half, one);
        boxY = scaled_coord(g_text_window_coord_e_l02, scale, half, one);
        boxHeight = scaled_coord(g_text_window_coord_c_l02, scale, half, one);
        FontSetWindow(rect, boxX, boxY, g_font_window_param_a_l02, g_font_window_param_b_l02, g_font_window_flags_b_l02, boxHeight,
                      g_font_window_param_c_l02, 3);
    }
    text_draw_window_small(rect, g_text_window_small_param_l02, text, strlen(text));
}

extern MaktarChallenge *g_arena_challenge_table_2[] __attribute__((sda));
extern MaktarChallenge *g_arena_challenge_table_2[2] __attribute__((sda));
extern unsigned char g_game_flag_table[0x100];
extern int arena_get_challenge_save_index(int);
extern int arena_start_announcer_message(char *, int);
extern s32 arena_start_announcer_message(char *, s32);
extern u8 g_game_flag_table[];
extern WeaponRow g_weapon_table_l02[];
extern s32 hero_set_move_state_l00_pal(s32, s32);
extern s32 arena_get_challenge_save_index(s32);
extern void arena_cancel_challenge_menu_pal(char *);
extern void arena_draw_info_panel_pal(Moby *);

/* Calls hero_set_move_state_l00_pal(0x6F, 1) unless *(s32 *)g_hero.state.current already is 0x6F.  When the input test
   PadPressedWithin(PAD_CROSS, 0x3C, 0) holds, the object changes state to 7 and its selection (state
   half-word 0x118) moves to the next entry of the table at g_arena_challenge_table_2 that is usable: the flag
   of g_game_flag_table at the index arena_get_challenge_save_index gives for the entry's word at +8 is set, entries from
   12 on also pass is_challenge_mode, and entries 7 and 8 need the byte at +4 of the record of
   g_weapon_table_l02 that g_item_slot_to_record[0x1E] (0x2A) names.  The pick is kept in the state and in
   g_game_flag_table[PROGRESS_MAKTAR_ARENA_CHOICE].  Otherwise, when PadPressedWithin(PAD_TRIANGLE, 0x3C, 0) holds, arena_cancel_challenge_menu_pal
   runs; if neither test holds the callback arena_draw_info_panel_pal is registered for the object. */
void menu_select_next_usable_pal(Moby *moby) {
    MaktarNebulaArenaVars *state = moby->pvars;
    s32 i;
    WeaponRow *record;

    if (g_hero.state.current != HERO_STATE_STAND_STILL)
        hero_set_move_state_l00_pal(HERO_STATE_STAND_STILL, 1);
    if (PadPressedWithin(PAD_CROSS, 0x32, 0) != 0) {
        moby_set_state(moby, 7, -1);
        for (i = state->selected_challenge + 1; i < 0xE; i++) {
            if (g_game_flag_table[arena_get_challenge_save_index(g_arena_challenge_table_2[i]->needs)] == 0)
                continue;
            if (i >= 0xC && is_challenge_mode() == 0)
                continue;
            if (i == 7) {
                record = (WeaponRow *)&g_weapon_table_l02[g_item_slot_to_record[ITEM_LANCER]].is_weapon;
                if (record->level == 0)
                    continue;
            }
            if (i == 8) {
                record = (WeaponRow *)&g_weapon_table_l02[g_item_slot_to_record[ITEM_GRAVITY_BOMB]].is_weapon;
                if (record->level == 0)
                    continue;
            }
            state->selected_challenge = i;
            g_game_flag_table[PROGRESS_MAKTAR_ARENA_CHOICE] = state->selected_challenge;
            return;
        }
    } else if (PadPressedWithin(PAD_TRIANGLE, 0x32, 0) != 0) {
        arena_cancel_challenge_menu_pal(moby);
    } else {
        gfx_add_draw_callback_first(arena_draw_info_panel_pal, moby);
    }
}
