#include "common.h"
#include "structs/arena.h"
#include "enums/text_id.h"
#include "structs/moby.h"
#include "pvars/maktar_nebula_arena.h"
#include "game/text.h"
#include "game/render.h"


extern void arena_draw_menu_help_prompts(char *, int);
extern void FontPrintScaled(float, float, long long, char *, int, float, long long, char *);
extern int arena_get_challenge_save_index(int);
extern int sprintf(char *, char *, ...);

extern float g_arena_info_title_scale __attribute__((sda));
extern int g_arena_info_title_x __attribute__((sda));
extern int g_arena_info_text_x __attribute__((sda));
extern int g_arena_info_title_y __attribute__((sda));
extern int g_arena_info_large_window_id __attribute__((sda));
extern int g_arena_info_large_window_height __attribute__((sda));
extern int g_arena_info_large_box_height __attribute__((sda));
extern int g_arena_info_small_window_id __attribute__((sda));
extern int g_arena_info_small_window_height __attribute__((sda));
extern int g_arena_info_small_box_height __attribute__((sda));
extern int g_arena_info_box_x __attribute__((sda));
extern int g_arena_info_box_y;
extern int g_arena_info_window_left;
extern int g_arena_info_window_right;
extern int g_arena_info_text_color __attribute__((sda));
extern float g_hud_scale_l02;
extern char g_str_arena_panel_format[];
extern char g_font_glyphs_small_l02[];
extern u8 g_game_flag_table[0x100];

extern int g_hud_mode_l02;

/* A coordinate scaled for the display and rounded to a whole pixel. The display-mode test has no
   effect on the result, but it is real: its load and compare go at flow2, after allocation. */
static __inline__ int scaled_coord(int value, float scale, float half, int active)
{
    int mode = g_hud_mode_l02;
    float scaled = (float)value * scale + half;
    int result = (int)scaled;

    if (result != 0 && mode == active)
        scaled = 1.0f;
    return result;
}

/* Level 2 copy of joba_menu_draw_header_count_box (src/levels/11_joba/joba_menu_draw_header_count_box.c), transcribed
   with this level's data. */
/* Draws the info panel for the selected challenge: a title, a box and a line with the best result so far. */
void arena_draw_info_panel(Moby *actor) {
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
    scale = g_hud_scale_l02;
    x = (float)g_arena_info_text_x;
    titleY = scaled_coord(g_arena_info_title_y, scale, half, one);
    FontPrintScaled(x, (float)titleY, g_arena_info_title_x, text, -1, g_arena_info_title_scale, GetEffectTextureDescriptor(1), g_font_glyphs_small_l02);
    scale = g_hud_scale_l02;
    boxX = scaled_coord(g_arena_info_box_x, scale, half, one);
    boxY = scaled_coord(g_arena_info_box_y, scale, half, one);
    boxHeight = scaled_coord(g_arena_info_large_box_height, scale, half, one);
    FontSetWindow(rect, boxX, boxY, g_arena_info_window_left, g_arena_info_window_right, g_arena_info_large_window_height, boxHeight,
                  g_arena_info_text_color, 3);
    if (state->selected_challenge == MAKTAR_CHALLENGE_ELECTROLYZER && g_game_flag_table[arena_get_challenge_save_index(MAKTAR_CHALLENGE_ELECTROLYZER)] < 2) {
        text = (char *)GetLocalizedString(TEXT_YOU_HAVE_EARNED_AN_ELECTROLYZER);
        text_draw_window_large(rect, g_arena_info_large_window_id, text, strlen(text));
    } else {
        text = (char *)GetLocalizedString(TEXT_YOU_HAVE_WON);
        msg = (char *)GetLocalizedString(TEXT_BOLTS);
        sprintf(lineBuf, g_str_arena_panel_format, text, state->score, msg);
        text_draw_window_large(rect, g_arena_info_large_window_id, lineBuf, strlen(lineBuf));
    }
    text = (char *)GetLocalizedString(TEXT_EXIT_THE_ARENA_OR_CONTINUE_FIGHTING_TO_EARN);
    {
        float half = 0.5f;
        int one = 1;

        scale = g_hud_scale_l02;
        boxX = scaled_coord(g_arena_info_box_x, scale, half, one);
        boxY = scaled_coord(g_arena_info_box_y, scale, half, one);
        boxHeight = scaled_coord(g_arena_info_small_box_height, scale, half, one);
        FontSetWindow(rect, boxX, boxY, g_arena_info_window_left, g_arena_info_window_right, g_arena_info_small_window_height, boxHeight,
                      g_arena_info_text_color, 3);
    }
    text_draw_window_small(rect, g_arena_info_small_window_id, text, strlen(text));
}
