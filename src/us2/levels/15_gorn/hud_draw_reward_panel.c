#include "common.h"
#include "enums/text_id_us2.h"
#include "hud_scale.h"
#include "structs/ui_us2.h"
#include "game/text.h"
#include "vector_math.h"
#include "game/render.h"

/* hud_draw_reward_panel_l15_us2, the v2.00 copy of hud_draw_reward_panel_l15: draws a Gorn HUD panel: two sprites,
   the counter line, a wrapped text box, the count line (its own text when the count is zero) and two option
   labels. The same C as hud_draw_reward_panel_l10_us2, with this level's data: v2.00's text ids (0x2E08, 0x2E29,
   0x3061, 0x2E5C, 0x3062, 0x3063, 0x11FF when the count is zero), and the second option label's x depends on
   the language byte g_language (260 for 5, 268 for 4, 256 for 2, 274 otherwise), each arm drawing the label
   itself.

   The box text goes to text_print_wrapped_default, which returns the height used. */

extern s32 g_screen_width MACRO_ADDR;
extern u8 g_challenge_mode_count MACRO_ADDR;
extern u8 g_language MACRO_ADDR;
extern UiState *g_ui_l15 MACRO_ADDR;
extern f32 g_hud_scale_l15;
extern s32 g_hud_mode_l15 MACRO_ADDR;
extern s32 g_gorn_finished_stage_num MACRO_ADDR;
extern s32 g_feltzin_selected_entry_l15 __attribute__((sda));
extern s32 g_feltzin_challenge_data_l15[] SDATA(D_L15_001B1520);
extern s32 g_gorn_reward_table[][3] SDATA(D_L15_001B15D8);

extern s32 sprintf(char *, char *, ...);

/* The shape of scaled_screen_coord in src/game/ui/menus/old_options_page_draw.c, with this level's display scale. */
static __inline__ s32 screen_coord(s32 mode, f32 value, f32 offset)
{
    f32 scaled = value * g_hud_scale_l15 + 0.5f;

    if (mode == 1)
        return (s32)(scaled + offset);
    return (s32)scaled;
}

HUD_SCALE_Y(g_hud_scale_l15, g_hud_mode_l15)

/* Draws the Gorn reward panel after a stage (USA v2.00): the title, text box and the bolts won
   (or the no-reward text). Always returns 1. */
s32 hud_draw_reward_panel_l15_us2(void) {
    char buf[128];
    f32 center = IntToFloat(g_screen_width) * 0.5f;
    char *text;
    s32 x, y, count, index;

    if ((unsigned char *)g_ui_l15 != 0) {
        gfx_draw_scaled_object(image_table_find(g_ui_l15->images, 0x45), center, (f32)hud_scale_y(200.0f), 0x60442D00, 1.0f, 0.0f);
        gfx_draw_scaled_object(image_table_find(g_ui_l15->images, 0x44), center, (f32)hud_scale_y(200.0f), 0x55F0C070, 1.0f, 0.0f);
        sprintf(buf, GetLocalizedString(TEXT_CHALLENGE), g_feltzin_selected_entry_l15 + 1);
        text = GetLocalizedString(TEXT_CONGRATULATIONS_2F93);
        x = FloatToInt(center);
        y = screen_coord(g_hud_mode_l15, 46.0f, -2.0f);
        text_draw_centered_medium(x, y, 0x80F0F0F0, text, strlen(text));
        text = GetLocalizedString(TEXT_CHOOSE_A_NEW_CHALLENGE);
        {
            s32 ty = hud_scale_y(131.0f);
            text_print_wrapped_default(117, ty, 280, 400, 0x80F0F0F0, text, strlen(text));
        }
        index = g_feltzin_challenge_data_l15[g_gorn_finished_stage_num] - 1;
        if (index >= 3)
            index = 2;
        count = g_gorn_reward_table[g_gorn_finished_stage_num][index];
        if (g_challenge_mode_count != 0)
            count *= 10;
        text = buf;
        if (count == 0)
            sprintf(buf, GetLocalizedString(TEXT_COORDINATES_FOR_SNIVELAK));
        else
            sprintf(buf, GetLocalizedString(TEXT_YOU_WON_BOLTS), count);
        {
            s32 ty = hud_scale_y(210.0f);
            text_print_wrapped_default(117, ty, 280, 400, 0x80F0F0F0, text, strlen(text));
        }
        y = screen_coord(g_hud_mode_l15, 294.0f, 3.0f);
        text_draw_medium(117, y, 0x80F0F0F0, GetLocalizedString(TEXT_NEW_CHALLENGE), -1);
        if (g_language == 5) {
            y = screen_coord(g_hud_mode_l15, 294.0f, 3.0f);
            text_draw_medium(260, y, 0x80F0F0F0, GetLocalizedString(TEXT_GALACTIC_MAP_31CD), -1);
        } else if (g_language == 4) {
            y = screen_coord(g_hud_mode_l15, 294.0f, 3.0f);
            text_draw_medium(268, y, 0x80F0F0F0, GetLocalizedString(TEXT_GALACTIC_MAP_31CD), -1);
        } else if (g_language == 2) {
            y = screen_coord(g_hud_mode_l15, 294.0f, 3.0f);
            text_draw_medium(256, y, 0x80F0F0F0, GetLocalizedString(TEXT_GALACTIC_MAP_31CD), -1);
        } else {
            y = screen_coord(g_hud_mode_l15, 294.0f, 3.0f);
            text_draw_medium(274, y, 0x80F0F0F0, GetLocalizedString(TEXT_GALACTIC_MAP_31CD), -1);
        }
    }
    return 1;
}
