#include "hud_scale.h"
#include "common.h"
#include "structs/arena.h"
#include "enums/text_id_kr.h"
#include "structs/moby.h"
#include "pvars/maktar_nebula_arena.h"
#include "game/text.h"
#include "game/render.h"

extern void arena_draw_menu_help_prompts(char *, int);
extern int sprintf(char *, char *, ...);
extern int arena_get_challenge_save_index(int);
extern unsigned char g_game_flag_table[0x100];
extern int g_arena_info_text_x __attribute__((sda));
extern float g_text_print_scale_2_l02 __attribute__((sda));
extern int g_text_print_color_2_l02 __attribute__((sda));
extern int g_text_window_coord_a_2_l02 __attribute__((sda));
extern int g_text_window_large_param_2_l02 __attribute__((sda));
extern int g_font_window_flags_a_2_l02 __attribute__((sda));
extern int g_text_window_coord_b_2_l02 __attribute__((sda));
extern int g_text_window_small_param_2_l02 __attribute__((sda));
extern int g_font_window_flags_b_2_l02 __attribute__((sda));
extern int g_text_window_coord_c_2_l02 __attribute__((sda));
extern int g_text_window_coord_d_2_l02 __attribute__((sda));
extern int g_font_window_param_c_2_l02 __attribute__((sda));
extern int g_text_window_coord_e_2_l02;
extern int g_font_window_param_a_2_l02;
extern int g_font_window_param_b_2_l02;
extern float g_text_layout_scale_2_l02;
extern int g_text_layout_mode_2_l02;
extern char g_str_text_format[];

HUD_SCALE_Y(g_text_layout_scale_2_l02, g_text_layout_mode_2_l02)

static __inline__ int scaled_coord(int value, float scale, float half, int active)
{
    int mode = g_text_layout_mode_2_l02;
    float scaled = (float)value * scale + half;
    int result = (int)scaled;

    if (result != 0 && mode == active)
        scaled = 1.0f;
    return result;
}

/* Draws the arena panel after a won fight: the title, what the player has won, and what can be done now. */
void arena_draw_info_panel_kr(Moby *actor)
{
    char rect[0x20];
    char lineBuf[0x70];
    MaktarNebulaArenaVars *state;
    char *text;
    char *msg;
    float scale, half;
    int titleX, boxX, boxY, boxHeight, one;

    arena_draw_menu_help_prompts(actor, 0);
    half = 0.5f;
    state = actor->pvars;
    text = (char *)GetLocalizedString(TEXT_CONGRATULATIONS);
    one = 1;
    titleX = g_arena_info_text_x + 82;
    DrawCenteredScaledText(titleX, hud_scale_y(g_text_window_coord_a_2_l02 + 4), g_text_print_color_2_l02, text, -1, g_text_print_scale_2_l02);
    scale = g_text_layout_scale_2_l02;
    boxX = scaled_coord(g_text_window_coord_d_2_l02, scale, half, one);
    boxY = scaled_coord(g_text_window_coord_e_2_l02, scale, half, one);
    boxHeight = scaled_coord(g_text_window_coord_b_2_l02, scale, half, one);
    FontSetWindow(rect, boxX, boxY, g_font_window_param_a_2_l02, g_font_window_param_b_2_l02, g_font_window_flags_a_2_l02, boxHeight,
                  g_font_window_param_c_2_l02, 3);
    if (state->selected_challenge == MAKTAR_CHALLENGE_ELECTROLYZER && g_game_flag_table[arena_get_challenge_save_index(MAKTAR_CHALLENGE_ELECTROLYZER)] < 2) {
        text = (char *)GetLocalizedString(TEXT_YOU_HAVE_EARNED_AN_ELECTROLYZER);
        text_draw_window_large(rect, g_text_window_large_param_2_l02, text, strlen(text));
    } else {
        text = (char *)GetLocalizedString(TEXT_YOU_HAVE_WON);
        msg = (char *)GetLocalizedString(TEXT_BOLTS);
        sprintf(lineBuf, g_str_text_format, text, state->score, msg);
        text_draw_window_large(rect, g_text_window_large_param_2_l02, lineBuf, strlen(lineBuf));
    }
    text = (char *)GetLocalizedString(TEXT_EXIT_THE_ARENA_OR_CONTINUE_FIGHTING_TO_EARN);
    {
        float half = 0.5f;
        int one = 1;

        scale = g_text_layout_scale_2_l02;
        boxX = scaled_coord(g_text_window_coord_d_2_l02, scale, half, one);
        boxY = scaled_coord(g_text_window_coord_e_2_l02, scale, half, one);
        boxHeight = scaled_coord(g_text_window_coord_c_2_l02, scale, half, one);
        FontSetWindow(rect, boxX, boxY, g_font_window_param_a_2_l02, g_font_window_param_b_2_l02, g_font_window_flags_b_2_l02, boxHeight,
                      g_font_window_param_c_2_l02, 3);
    }
    text_draw_window_small(rect, g_text_window_small_param_2_l02, text, strlen(text));
}
