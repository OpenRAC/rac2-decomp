#include "common.h"
#include "structs/arena.h"
#include "enums/text_id_kr.h"
#include "hud_scale.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "enums/item_id.h"
#include "game/text.h"
#include "game/gameplay.h"
#include "game/moby.h"

extern void text_draw_window_small_3_kr(void *layout, u64 style, void *text, int length);

/* func_KR_L11_004497C8: the Joba copy of arena_draw_menu_panel_kr, with this level's data, its selection at 0x1E8 and its
 * list of 13 challenges. The hints are moved the same way as in that copy. */
extern void joba_menu_draw_help_prompts(char *,int);
extern int arena_get_challenge_title_text_id(int), arena_get_challenge_flag_index(int);
extern int sprintf(char *,char *,...);
extern int language_at_least_two_kr(void);
extern unsigned char g_language MACRO_ADDR;
extern float g_hud_scale_l11;
extern int g_selection_panel_y;
extern int g_selection_panel_window_arg_a;
extern int g_selection_panel_window_arg_b;
extern char g_str_count_line_format[], g_str_challenge_label_format[];
extern unsigned char g_game_flag_table[], g_item_slot_to_record[];
extern JobaChallenge *g_arena_challenge_table_2_l11[] SDATA(D_L11_001B14F8);
extern WeaponRow g_weapon_table_l11[];
extern int g_selection_panel_header_color __attribute__((sda));
extern int g_selection_panel_window_arg_d __attribute__((sda));
extern int g_selection_panel_height __attribute__((sda));
extern int g_selection_panel_x __attribute__((sda));
extern int g_selection_panel_window_arg_c __attribute__((sda));
extern int g_selection_panel_value_x __attribute__((sda));
extern int g_selection_panel_value_y __attribute__((sda));
extern int g_selection_panel_value_color __attribute__((sda));
extern int g_selection_panel_prev_hint_x __attribute__((sda));
extern int g_selection_panel_prev_hint_y __attribute__((sda));
extern int g_selection_panel_prev_hint_color __attribute__((sda));
extern int g_selection_panel_next_hint_x[] SDATA(D_L11_001B1698);
extern int g_selection_panel_next_hint_y __attribute__((sda));
extern int g_selection_panel_next_hint_color __attribute__((sda));
extern int g_selection_panel_count_x __attribute__((sda));
extern int g_selection_panel_count_y __attribute__((sda));
extern int g_selection_panel_count_color __attribute__((sda));
extern int g_selection_panel_hint_a_x __attribute__((sda));
extern int g_selection_panel_hint_a_y __attribute__((sda));
extern int g_selection_panel_hint_a_color __attribute__((sda));
extern int g_selection_panel_hint_c_x[] SDATA(D_L11_001B16C8);
extern int g_selection_panel_hint_c_y __attribute__((sda));
extern int g_selection_panel_hint_c_color __attribute__((sda));
extern int g_selection_panel_hint_b_x[] SDATA(D_L11_001B16D8);
extern int g_selection_panel_hint_b_y __attribute__((sda));
extern int g_selection_panel_hint_b_color __attribute__((sda));
extern int g_hud_coord_mode;
#define SEL (*(short *)(state+0x1e8))
HUD_SCALE_Y(g_hud_scale_l11, g_hud_coord_mode)
HUD_LABEL_Y(g_hud_scale_l11, g_hud_coord_mode)

/* The next hint's y: hud_scale_y with its display-mode test only. The result does not depend on the test. */
static __inline__ int next_hint_y(float value)
{
    int mode = g_hud_coord_mode;
    float scaled = value * g_hud_scale_l11 + 0.5f;
    int result = (int)scaled;

    if (mode == 1)
        scaled = 1.0f;
    return result;
}

/* Draws the Joba menu's selection panel: the challenge title, its best score and count, and the previous and next
 * hints. (Korea) */
void joba_menu_draw_selection_panel_kr(Moby *moby)
{
    unsigned char box[32];
    char buffer[64];
    unsigned char *state;
    char *text, *unit, *str;
    int *next_hint_x;
    int select_x, exit_x, vendor_x;
    int i, value, value_y, count_y, prev_hint_y, hint_y, select_y, exit_y, vendor_y;
    int window_x, window_y, window_height;
    u64 header_color, value_color, count_color, prev_hint_color, select_color, exit_color, vendor_color;

    joba_menu_draw_help_prompts(moby, 1);
    state = moby->pvars;
    text = (char *)GetLocalizedString(arena_get_challenge_title_text_id(SEL));
    window_x = hud_scale_y((float)g_selection_panel_x);
    window_y = hud_scale_y((float)g_selection_panel_y);
    window_height = hud_scale_y((float)g_selection_panel_height);
    FontSetWindow(box, window_x, window_y, g_selection_panel_window_arg_a, g_selection_panel_window_arg_b,
                  g_selection_panel_window_arg_d, window_height, g_selection_panel_window_arg_c, 3);
    if (language_at_least_two_kr()) {
        header_color = g_selection_panel_header_color;
        text_draw_window_small(box, header_color, text, strlen(text));
    } else {
        header_color = g_selection_panel_header_color;
        text_draw_window_small_3_kr(box, header_color, text, strlen(text));
    }
    if (SEL != 0 || g_game_flag_table[arena_get_challenge_flag_index(JOBA_CHALLENGE_GRAVITY_BOOTS)]) {
        if (SEL != 1 || g_game_flag_table[arena_get_challenge_flag_index(JOBA_CHALLENGE_INFILTRATOR)]) {
            text = (char *)GetLocalizedString(TEXT_PRIZE);
            unit = (char *)GetLocalizedString(TEXT_BOLTS);
            value = arena_get_prize(SEL);
            if (value < 10000) {
                sprintf(buffer, g_str_count_line_format, text, (u64)value, unit);
                str = buffer;
            } else {
                sprintf(buffer, g_str_challenge_label_format, text, (u64)value);
                str = buffer;
            }
            value_y = hud_scale_y((float)g_selection_panel_value_y);
            value_color = g_selection_panel_value_color;
            text_draw_small_l00_kr(g_selection_panel_value_x, value_y, value_color, str, strlen(str));
        }
    }
    if (g_game_flag_table[arena_get_challenge_flag_index(SEL)]) {
        text = (char *)GetLocalizedString(TEXT_VICTORIES);
        sprintf(buffer, g_str_challenge_label_format, text, g_game_flag_table[arena_get_challenge_flag_index(SEL)]);
        str = buffer;
        count_y = (int)((float)g_selection_panel_count_y * g_hud_scale_l11 + 0.5f);
        /* FAKEMATCH: the one-pass group keeps the colour load behind the y */
        do {
            count_color = g_selection_panel_count_color;
        } while (0);
        text_draw_small_l00_kr(g_selection_panel_count_x, count_y, count_color, str, strlen(str));
    }
    if (SEL != 0) {
        text = (char *)GetLocalizedString(TEXT_PREV);
        prev_hint_y = hud_label_y(text, (float)(g_selection_panel_prev_hint_y + 2));
        prev_hint_color = g_selection_panel_prev_hint_color;
        text_draw_small(g_selection_panel_prev_hint_x, prev_hint_y, prev_hint_color, text, strlen(text));
    }
    for (i = SEL + 1; i < 13; i++) {
        if (!g_game_flag_table[arena_get_challenge_flag_index(g_arena_challenge_table_2_l11[i]->needs)])
            continue;
        if (i >= 11 && !is_challenge_mode())
            continue;
        if (i == 8 && !(&g_weapon_table_l11[g_item_slot_to_record[ITEM_LANCER]])->level)
            continue;
        text = (char *)GetLocalizedString(TEXT_NEXT);
        next_hint_x = &g_selection_panel_next_hint_x[g_language];
        hint_y = next_hint_y((float)(g_selection_panel_next_hint_y + 2));
        /* FAKEMATCH: the one-pass group keeps the colour load behind the y; it may be the authors' own macro */
        do {
            text_draw_small(*next_hint_x, hint_y, g_selection_panel_next_hint_color, text, strlen(text));
        } while (0);
        break;
    }
    text = (char *)GetLocalizedString(TEXT_SELECT_2F3F);
    select_x = g_selection_panel_hint_a_x + 4;
    select_y = hud_scale_y((float)(g_selection_panel_hint_a_y + 2));
    select_color = g_selection_panel_hint_a_color;
    text_draw_small(select_x, select_y, select_color, text, strlen(text));
    text = (char *)GetLocalizedString(TEXT_EXIT_2F42);
    exit_x = g_selection_panel_hint_b_x[0] + 52;
    exit_y = hud_scale_y((float)(g_selection_panel_hint_b_y + 2));
    exit_color = g_selection_panel_hint_b_color;
    text_draw_right_aligned_small(exit_x, exit_y, exit_color, text, strlen(text));
    text = (char *)GetLocalizedString(TEXT_VENDOR);
    vendor_x = g_selection_panel_hint_c_x[g_language] + 50;
    vendor_y = hud_scale_y((float)(g_selection_panel_hint_c_y + 2));
    vendor_color = g_selection_panel_hint_c_color;
    text_draw_centered_small(vendor_x, vendor_y, vendor_color, text, strlen(text));
}
