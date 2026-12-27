#include "common.h"
#include "enums/text_id.h"
#include "structs/moby.h"
#include "game/text.h"
#include "game/render.h"

/* The private data of the object, as far as this file uses it. */
typedef struct JobaMenuDrawVars {
    /* 0x00 */ u8 pad_00[0x1E0];
    /* 0x1E0 */ s32 unk_1E0;
    /* 0x1E4 */ u8 pad_1E4[0x4];
    /* 0x1E8 */ s16 unk_1E8;
} JobaMenuDrawVars;

extern void joba_menu_draw_help_prompts(char *, int);
extern void FontPrintScaled(float, float, long long, char *, int, float, long long, char *);
extern int arena_get_challenge_flag_index(int);
extern int sprintf(char *, char *, ...);

extern float g_header_box_title_scale __attribute__((sda));
extern int g_header_box_title_color __attribute__((sda));
extern int g_header_box_title_x __attribute__((sda));
extern int g_header_box_title_y __attribute__((sda));
extern int g_header_box_large_window_color __attribute__((sda));
extern int g_header_box_a_window_arg __attribute__((sda));
extern int g_header_box_a_height __attribute__((sda));
extern int g_header_box_small_window_color __attribute__((sda));
extern int g_header_box_b_window_arg __attribute__((sda));
extern int g_header_box_b_height __attribute__((sda));
extern int g_header_box_x __attribute__((sda));
extern int g_header_box_y;
extern int g_header_box_window_left;
extern int g_header_box_window_right;
extern int g_header_box_window_last_arg __attribute__((sda));
extern float g_hud_scale_l11;
extern char g_str_count_line_format[];
extern char g_font_glyphs_small_l11[];
extern u8 g_game_flag_table[0x100];

extern int g_hud_coord_mode;

/* A coordinate scaled for the display and rounded to a whole pixel. The display-mode test has no
   effect on the result, but it is real: its load and compare go at flow2, after allocation. */
static __inline__ int scaled_coord(int value, float scale, float half, int active)
{
    int mode = g_hud_coord_mode;
    float scaled = (float)value * scale + half;
    int result = (int)scaled;

    if (result != 0 && mode == active)
        scaled = 1.0f;
    return result;
}

/* Draws the Joba menu header and the count box with its message. */
void joba_menu_draw_header_count_box(Moby *moby) {
    char boxBuf[0x20];
    char lineBuf[0x70];
    JobaMenuDrawVars *state;
    char *text;
    char *unitText;
    float titleX, scale, half;
    int titleY, boxX, boxY, boxH, one;

    joba_menu_draw_help_prompts(moby, 0);
    half = 0.5f;
    state = moby->pvars;
    text = (char *)GetLocalizedString(TEXT_CONGRATULATIONS);
    one = 1;
    scale = g_hud_scale_l11;
    titleX = (float)g_header_box_title_x;
    titleY = scaled_coord(g_header_box_title_y, scale, half, one);
    FontPrintScaled(titleX, (float)titleY, g_header_box_title_color, text, -1, g_header_box_title_scale, GetEffectTextureDescriptor(1), g_font_glyphs_small_l11);
    scale = g_hud_scale_l11;
    boxX = scaled_coord(g_header_box_x, scale, half, one);
    boxY = scaled_coord(g_header_box_y, scale, half, one);
    boxH = scaled_coord(g_header_box_a_height, scale, half, one);
    FontSetWindow(boxBuf, boxX, boxY, g_header_box_window_left, g_header_box_window_right, g_header_box_a_window_arg, boxH,
                  g_header_box_window_last_arg, 3);
    if (state->unk_1E8 == 0 && g_game_flag_table[arena_get_challenge_flag_index(0)] < 2) {
        text = (char *)GetLocalizedString(TEXT_YOU_HAVE_EARNED_THE_GRAVITY_BOOTS);
        text_draw_window_large(boxBuf, g_header_box_large_window_color, text, strlen(text));
    } else if (state->unk_1E8 == 1 && g_game_flag_table[arena_get_challenge_flag_index(1)] < 2) {
        text = (char *)GetLocalizedString(TEXT_YOU_HAVE_EARNED_THE_INFILTRATOR);
        text_draw_window_large(boxBuf, g_header_box_large_window_color, text, strlen(text));
    } else {
        text = (char *)GetLocalizedString(TEXT_YOU_HAVE_WON);
        unitText = (char *)GetLocalizedString(TEXT_BOLTS);
        sprintf(lineBuf, g_str_count_line_format, text, state->unk_1E0, unitText);
        text_draw_window_large(boxBuf, g_header_box_large_window_color, lineBuf, strlen(lineBuf));
    }
    text = (char *)GetLocalizedString(TEXT_EXIT_THE_ARENA_OR_CONTINUE_FIGHTING_TO_EARN);
    {
        float half = 0.5f;
        int one = 1;

        scale = g_hud_scale_l11;
        boxX = scaled_coord(g_header_box_x, scale, half, one);
        boxY = scaled_coord(g_header_box_y, scale, half, one);
        boxH = scaled_coord(g_header_box_b_height, scale, half, one);
        FontSetWindow(boxBuf, boxX, boxY, g_header_box_window_left, g_header_box_window_right, g_header_box_b_window_arg, boxH,
                      g_header_box_window_last_arg, 3);
    }
    text_draw_window_small(boxBuf, g_header_box_small_window_color, text, strlen(text));
}
