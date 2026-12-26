#include "common.h"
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
extern int g_text_l02_x_by_mode[2] __attribute__((sda));
extern float g_text_l02_print_scale __attribute__((sda));
extern int g_text_l02_print_color __attribute__((sda));
extern int g_text_l02_window_coord_a __attribute__((sda));
extern int g_text_l02_window_large_param __attribute__((sda));
extern int g_font_l02_window_flags_a __attribute__((sda));
extern int g_text_l02_window_coord_b __attribute__((sda));
extern int g_text_l02_window_small_param __attribute__((sda));
extern int g_font_l02_window_flags_b __attribute__((sda));
extern int g_text_l02_window_coord_c __attribute__((sda));
extern int g_text_l02_window_coord_d __attribute__((sda));
extern int g_font_l02_window_param_c __attribute__((sda));
extern int g_text_l02_window_coord_e;
extern int g_font_l02_window_param_a;
extern int g_font_l02_window_param_b;
extern float g_text_l02_layout_scale;
extern int g_text_l02_layout_mode;
extern char g_str_level_debug_format[];
extern char g_str_l02_effect_texture[];

static __inline__ int scaled_coord(int value, float scale, float half, int active)
{
    int mode = g_text_l02_layout_mode;
    float scaled = (float)value * scale + half;
    int result = (int)scaled;

    if (result != 0 && mode == active)
        scaled = 1.0f;
    return result;
}

/* arena_draw_info_panel_pal, the PAL copy of arena_draw_info_panel (src/levels/02_maktar_nebula/
   arena_draw_info_panel.c) with this release's data and text ids; the first x is taken per language
   from g_text_l02_x_by_mode. Its data is named D_PAL_L02_<PAL address>: several D_L02_ spellings
   of these addresses already name other data in functions linked into this level. */
void arena_draw_info_panel_pal(Moby *moby) {
    char buf1[0x20];
    char buf2[0x70];
    MaktarNebulaArenaVars *state;
    char *text;
    char *msg;
    float x, s, half;
    int r0, r1, r2, r3, one;

    arena_draw_menu_help_prompts(moby, 0);
    half = 0.5f;
    state = moby->pvars;
    text = (char *)GetLocalizedString(0xE6A);
    one = 1;
    s = g_text_l02_layout_scale;
    x = (float)g_text_l02_x_by_mode[g_pal_region_mode];
    r0 = scaled_coord(g_text_l02_window_coord_a, s, half, one);
    FontPrintScaled(x, (float)r0, g_text_l02_print_color, text, g_text_l02_print_scale, -1,
                  GetEffectTextureDescriptor(1), g_str_l02_effect_texture);
    s = g_text_l02_layout_scale;
    r1 = scaled_coord(g_text_l02_window_coord_d, s, half, one);
    r2 = scaled_coord(g_text_l02_window_coord_e, s, half, one);
    r3 = scaled_coord(g_text_l02_window_coord_b, s, half, one);
    FontSetWindow(buf1, r1, r2, g_font_l02_window_param_a, g_font_l02_window_param_b, g_font_l02_window_flags_a, r3,
                  g_font_l02_window_param_c, 3);
    if (state->selected_challenge == 0 && g_game_flag_table[arena_get_challenge_save_index(0)] < 2) {
        text = (char *)GetLocalizedString(0xE6B);
        text_draw_window_large(buf1, g_text_l02_window_large_param, text, strlen(text));
    } else {
        text = (char *)GetLocalizedString(0xE87);
        msg = (char *)GetLocalizedString(0xE83);
        sprintf(buf2, g_str_level_debug_format, text, state->score, msg);
        text_draw_window_large(buf1, g_text_l02_window_large_param, buf2, strlen(buf2));
    }
    text = (char *)GetLocalizedString(0xE6C);
    {
        float half = 0.5f;
        int one = 1;

        s = g_text_l02_layout_scale;
        r1 = scaled_coord(g_text_l02_window_coord_d, s, half, one);
        r2 = scaled_coord(g_text_l02_window_coord_e, s, half, one);
        r3 = scaled_coord(g_text_l02_window_coord_c, s, half, one);
        FontSetWindow(buf1, r1, r2, g_font_l02_window_param_a, g_font_l02_window_param_b, g_font_l02_window_flags_b, r3,
                      g_font_l02_window_param_c, 3);
    }
    text_draw_window_small(buf1, g_text_l02_window_small_param, text, strlen(text));
}

extern char *g_arena_challenge_table_2[] __attribute__((sda));
extern char *g_arena_challenge_table_2[2] __attribute__((sda));
extern s32 g_group_max_index[] __attribute__((sda));
extern s32 moby_is_state_one_cleared_vars(char *);
extern s32 arena_is_entity_far_from_hero(char *);
extern unsigned char g_game_flag_table[0x100];
extern int arena_get_challenge_save_index(int);
extern int arena_start_announcer_message(char *, int);
extern s32 g_frame_l02_counter;
extern s32 arena_start_announcer_message(char *, s32);
extern u8 g_game_flag_table[];
extern WeaponRow g_weapon_l02_table[];
extern s32 hero_l00_set_move_state_pal(s32, s32);
extern s32 arena_get_challenge_save_index(s32);
extern void arena_cancel_challenge_menu_pal(char *);
extern void arena_draw_info_panel_pal(Moby *);
extern const s32 g_actor_idle_message_count_limit __attribute__((sda));
extern s32 g_actor_message_delay_base __attribute__((sda));
extern s32 g_player_stats;

/* Calls hero_l00_set_move_state_pal(0x6F, 1) unless *(s32 *)g_hero.state.current already is 0x6F.  When the input test
   PadPressedWithin(PAD_CROSS, 0x3C, 0) holds, the object changes state to 7 and its selection (state
   half-word 0x118) moves to the next entry of the table at g_arena_challenge_table_2 that is usable: the flag
   of g_game_flag_table at the index arena_get_challenge_save_index gives for the entry's word at +8 is set, entries from
   12 on also pass flag_is_byte_set, and entries 7 and 8 need the byte at +4 of the record of
   g_weapon_l02_table that g_item_slot_to_record[0x1E] (0x2A) names.  The pick is kept in the state and in
   g_game_flag_table[0x3C].  Otherwise, when PadPressedWithin(PAD_TRIANGLE, 0x3C, 0) holds, arena_cancel_challenge_menu_pal
   runs; if neither test holds the callback arena_draw_info_panel_pal is registered for the object. */
void menu_select_next_usable_pal(Moby *moby) {
    MaktarNebulaArenaVars *state = moby->pvars;
    s32 i;
    WeaponRow *r;

    if (g_hero.state.current != HERO_STATE_STAND_STILL)
        hero_l00_set_move_state_pal(HERO_STATE_STAND_STILL, 1);
    if (PadPressedWithin(PAD_CROSS, 0x32, 0) != 0) {
        moby_set_state(moby, 7, -1);
        for (i = state->selected_challenge + 1; i < 0xE; i++) {
            if (g_game_flag_table[arena_get_challenge_save_index(*(s32 *)(g_arena_challenge_table_2[i] + 8))] == 0)
                continue;
            if (i >= 0xC && flag_is_byte_set() == 0)
                continue;
            if (i == 7) {
                r = (WeaponRow *)&g_weapon_l02_table[g_item_slot_to_record[ITEM_LANCER]].is_weapon;
                if (r->level == 0)
                    continue;
            }
            if (i == 8) {
                r = (WeaponRow *)&g_weapon_l02_table[g_item_slot_to_record[ITEM_GRAVITY_BOMB]].is_weapon;
                if (r->level == 0)
                    continue;
            }
            state->selected_challenge = i;
            g_game_flag_table[0x3C] = state->selected_challenge;
            return;
        }
    } else if (PadPressedWithin(PAD_TRIANGLE, 0x32, 0) != 0) {
        arena_cancel_challenge_menu_pal(moby);
    } else {
        gfx_add_draw_callback_first(arena_draw_info_panel_pal, moby);
    }
}
