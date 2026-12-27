#include "common.h"
#include "structs/arena.h"
#include "enums/text_id_us2.h"
#include "structs/moby.h"
#include "pvars/maktar_nebula_arena.h"
#include "game/text.h"
#include "game/render.h"

extern void arena_draw_menu_help_prompts(char *, int);
extern void FontPrintScaled(float, float, long long, char *, float, int, long long, char *);
extern int sprintf(char *, char *, ...);
extern int arena_get_challenge_save_index(int);
extern unsigned char g_game_flag_table[0x100];
extern unsigned char g_display_mode_index;
extern int g_text_x_by_mode_2_l02[2] __attribute__((sda));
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
extern char g_str_effect_texture_2_l02[];

static __inline__ int scaled_coord(int value, float scale, float half, int active)
{
    int mode = g_text_layout_mode_2_l02;
    float scaled = (float)value * scale + half;
    int result = (int)scaled;

    if (result != 0 && mode == active)
        scaled = 1.0f;
    return result;
}

/* arena_draw_info_panel_us2, the v2.00 copy of arena_draw_info_panel_pal (src/pal/levels/02_maktar_nebula/
   arena_draw_info_panel.c), itself the PAL copy of arena_draw_info_panel: the same C with this release's data
   and text ids 0x2DDB, 0x2DDC, 0x2DF8, 0x2DF4 and 0x2DDD. The first x is taken per language from
   g_text_x_by_mode_2_l02, as in PAL. Its data is named D_US2_L02_<v2.00 address>. */
void arena_draw_info_panel_us2(Moby *actor) {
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
    scale = g_text_layout_scale_2_l02;
    x = (float)g_text_x_by_mode_2_l02[g_display_mode_index];
    titleY = scaled_coord(g_text_window_coord_a_2_l02, scale, half, one);
    FontPrintScaled(x, (float)titleY, g_text_print_color_2_l02, text, g_text_print_scale_2_l02, -1,
                  GetEffectTextureDescriptor(1), g_str_effect_texture_2_l02);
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
