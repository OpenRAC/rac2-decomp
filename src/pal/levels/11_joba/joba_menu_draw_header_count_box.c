#include "common.h"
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

/* joba_menu_draw_header_count_box_pal, the PAL copy of joba_menu_draw_header_count_box: the same C, where the text ids and
 * FontPrintScaled change and the x coordinate g_header_box_title_x becomes a table of six ints indexed by
 * the byte g_pal_region_mode. The table is reached through $gp, so this unit's threshold has to cover
 * its true 24 bytes: -G32 rather than the template's -G8. */

extern void joba_menu_draw_help_prompts(char *, int);
extern void FontPrintScaled_pal(float, float, long long, char *, float, int, long long, char *);
extern int arena_get_challenge_flag_index(int);
extern int sprintf(char *, char *, ...);

extern float g_header_box_title_scale __attribute__((sda));
extern int g_header_box_title_color __attribute__((sda));
extern int g_header_box_title_x[6] __attribute__((sda));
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
extern unsigned char g_pal_region_mode MACRO_ADDR;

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

/* Draws the header box of the Joba menu: the title and the count line for the selected
   challenge (PAL copy of joba_menu_draw_header_count_box). */
void joba_menu_draw_header_count_box_pal(Moby *moby) {
    char boxBuf[0x20];
    char lineBuf[0x70];
    JobaMenuDrawVars *state;
    char *text;
    char *unitText;
    float x, scale, half;
    int titleY, boxX, boxY, boxH, one;

    joba_menu_draw_help_prompts(moby, 0);
    half = 0.5f;
    state = moby->pvars;
    text = (char *)GetLocalizedString(0xe6a);
    one = 1;
    scale = g_hud_scale_l11;
    x = (float)g_header_box_title_x[g_pal_region_mode];
    titleY = scaled_coord(g_header_box_title_y, scale, half, one);
    FontPrintScaled_pal(x, (float)titleY, g_header_box_title_color, text, g_header_box_title_scale, -1,
                  GetEffectTextureDescriptor(1), g_font_glyphs_small_l11);
    scale = g_hud_scale_l11;
    boxX = scaled_coord(g_header_box_x, scale, half, one);
    boxY = scaled_coord(g_header_box_y, scale, half, one);
    boxH = scaled_coord(g_header_box_a_height, scale, half, one);
    FontSetWindow(boxBuf, boxX, boxY, g_header_box_window_left, g_header_box_window_right, g_header_box_a_window_arg, boxH,
                  g_header_box_window_last_arg, 3);
    if (state->unk_1E8 == 0 && g_game_flag_table[arena_get_challenge_flag_index(0)] < 2) {
        text = (char *)GetLocalizedString(0xebb);
        text_draw_window_large(boxBuf, g_header_box_large_window_color, text, strlen(text));
    } else if (state->unk_1E8 == 1 && g_game_flag_table[arena_get_challenge_flag_index(1)] < 2) {
        text = (char *)GetLocalizedString(0xebc);
        text_draw_window_large(boxBuf, g_header_box_large_window_color, text, strlen(text));
    } else {
        text = (char *)GetLocalizedString(0xe87);
        unitText = (char *)GetLocalizedString(0xe83);
        sprintf(lineBuf, g_str_count_line_format, text, state->unk_1E0, unitText);
        text_draw_window_large(boxBuf, g_header_box_large_window_color, lineBuf, strlen(lineBuf));
    }
    text = (char *)GetLocalizedString(0xe6c);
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
