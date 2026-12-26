#include "common.h"
#include "structs/moby.h"
#include "include_asm.h"

/* The private data of the object, as far as this file uses it. */
typedef struct JobaMenuDrawVars {
    /* 0x00 */ u8 pad_00[0x1E0];
    /* 0x1E0 */ s32 unk_1E0;
    /* 0x1E4 */ u8 pad_1E4[0x4];
    /* 0x1E8 */ s16 unk_1E8;
} JobaMenuDrawVars;

/* func_PAL_L11_0044B0B0, the PAL copy of func_L11_004456A0: the same C, where the text ids and
 * func_0027F640 change and the x coordinate D_L11_001B1810 becomes a table of six ints indexed by
 * the byte D_PAL_001A7C3C. The table is reached through $gp, so this unit's threshold has to cover
 * its true 24 bytes: -G32 rather than the template's -G8. */

extern void joba_menu_draw_help_prompts(char *, int);
extern char *GetLocalizedString(int);
extern long long GetEffectTextureDescriptor(int);
extern void FontPrintScaled_pal(float, float, long long, char *, float, int, long long, char *);
extern void FontSetWindow(char *, int, int, int, int, int, int, int, int);
extern int arena_get_challenge_flag_index(int);
extern unsigned int func_001157AC(char *);
extern void text_draw_window_large(char *, long long, char *, int);
extern void text_draw_window_small(char *, long long, char *, int);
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
extern float g_hud_label_y_param;
extern char g_str_count_line_format[];
extern char g_str_header_count_box[];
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
void joba_menu_draw_header_count_box_pal(Moby *object) {
    char buf1[0x20];
    char buf2[0x70];
    JobaMenuDrawVars *state;
    char *text;
    char *msg;
    float x, s, half;
    int r0, r1, r2, r3, one;

    joba_menu_draw_help_prompts(object, 0);
    half = 0.5f;
    state = object->pvars;
    text = (char *)GetLocalizedString(0xe6a);
    one = 1;
    s = g_hud_label_y_param;
    x = (float)g_header_box_title_x[g_pal_region_mode];
    r0 = scaled_coord(g_header_box_title_y, s, half, one);
    FontPrintScaled_pal(x, (float)r0, g_header_box_title_color, text, g_header_box_title_scale, -1,
                  GetEffectTextureDescriptor(1), g_str_header_count_box);
    s = g_hud_label_y_param;
    r1 = scaled_coord(g_header_box_x, s, half, one);
    r2 = scaled_coord(g_header_box_y, s, half, one);
    r3 = scaled_coord(g_header_box_a_height, s, half, one);
    FontSetWindow(buf1, r1, r2, g_header_box_window_left, g_header_box_window_right, g_header_box_a_window_arg, r3,
                  g_header_box_window_last_arg, 3);
    if (state->unk_1E8 == 0 && g_game_flag_table[arena_get_challenge_flag_index(0)] < 2) {
        text = (char *)GetLocalizedString(0xebb);
        text_draw_window_large(buf1, g_header_box_large_window_color, text, func_001157AC(text));
    } else if (state->unk_1E8 == 1 && g_game_flag_table[arena_get_challenge_flag_index(1)] < 2) {
        text = (char *)GetLocalizedString(0xebc);
        text_draw_window_large(buf1, g_header_box_large_window_color, text, func_001157AC(text));
    } else {
        text = (char *)GetLocalizedString(0xe87);
        msg = (char *)GetLocalizedString(0xe83);
        sprintf(buf2, g_str_count_line_format, text, state->unk_1E0, msg);
        text_draw_window_large(buf1, g_header_box_large_window_color, buf2, func_001157AC(buf2));
    }
    text = (char *)GetLocalizedString(0xe6c);
    {
        float half = 0.5f;
        int one = 1;

        s = g_hud_label_y_param;
        r1 = scaled_coord(g_header_box_x, s, half, one);
        r2 = scaled_coord(g_header_box_y, s, half, one);
        r3 = scaled_coord(g_header_box_b_height, s, half, one);
        FontSetWindow(buf1, r1, r2, g_header_box_window_left, g_header_box_window_right, g_header_box_b_window_arg, r3,
                      g_header_box_window_last_arg, 3);
    }
    text_draw_window_small(buf1, g_header_box_small_window_color, text, func_001157AC(text));
}
