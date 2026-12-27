#include "common.h"
#include "enums/text_id.h"
#include "hud_scale.h"
#include "structs/ui.h"
#include "game/text.h"
#include "vector_math.h"
#include "game/render.h"

/* hud_draw_reward_panel_l10: draws a Hrugis Cloud HUD panel: two sprites, the counter line, a wrapped text box,
   the count line (its own text when the count is zero) and two option labels. The same code as
   hud_draw_reward_panel_l05 and hud_draw_reward_panel_l15, with this level's data.

   The box text goes to text_print_wrapped_default, which returns the height used. */

extern s32 g_screen_width MACRO_ADDR;
extern u8 g_challenge_mode_count MACRO_ADDR;
extern UiState *g_ui_l10 MACRO_ADDR;
extern f32 g_hud_scale_l10;
extern s32 g_hud_mode_l10 MACRO_ADDR;
extern s32 g_reward_kind MACRO_ADDR;
extern s32 g_feltzin_selected_entry_l10 __attribute__((sda));
extern s32 g_feltzin_challenge_data_l10[] SDATA(D_L10_001B1390);
extern s32 g_reward_table_first[][3] SDATA(D_L10_001B1448);

extern s32 sprintf(char *, char *, ...);

/* The shape of scaled_screen_coord in src/game/ui/menus/old_options_page_draw.c, with this level's display scale. */
static __inline__ s32 screen_coord(s32 mode, f32 value, f32 offset)
{
    f32 scaled = value * g_hud_scale_l10 + 0.5f;

    if (mode == 1)
        return (s32)(scaled + offset);
    return (s32)scaled;
}

HUD_SCALE_Y(g_hud_scale_l10, g_hud_mode_l10)

/* Draws the reward panel shown after a mission, with the number of coins earned. */
s32 hud_draw_reward_panel_l10(void) {
    char buf[128];
    f32 center = IntToFloat(g_screen_width) * 0.5f;
    void *sprite;
    char *text;
    s32 x, y, count, index;

    if ((unsigned char *)g_ui_l10 != 0) {
        sprite = image_table_find(g_ui_l10->images, 0x45);
        gfx_draw_scaled_object(sprite, center, (f32)hud_scale_y(200.0f), 0x60442D00, 1.0f, 0.0f);
        sprite = image_table_find(g_ui_l10->images, 0x44);
        gfx_draw_scaled_object(sprite, center, (f32)hud_scale_y(200.0f), 0x55F0C070, 1.0f, 0.0f);
        sprintf(buf, GetLocalizedString(TEXT_CHALLENGE), g_feltzin_selected_entry_l10 + 1);
        text = GetLocalizedString(TEXT_CONGRATULATIONS_2F93);
        x = FloatToInt(center);
        y = screen_coord(g_hud_mode_l10, 46.0f, -2.0f);
        text_draw_centered_medium(x, y, 0x80F0F0F0, text, strlen(text));
        text = GetLocalizedString(TEXT_CHOOSE_A_NEW_CHALLENGE);
        {
            s32 ty = hud_scale_y(131.0f);
            text_print_wrapped_default(117, ty, 280, 400, 0x80F0F0F0, text, strlen(text));
        }
        index = g_feltzin_challenge_data_l10[g_reward_kind] - 1;
        if (index >= 3)
            index = 2;
        count = g_reward_table_first[g_reward_kind][index];
        if (g_challenge_mode_count != 0)
            count *= 10;
        text = buf;
        if (count == 0)
            sprintf(buf, GetLocalizedString(TEXT_COORDINATES_FOR_TODANO));
        else
            sprintf(buf, GetLocalizedString(TEXT_YOU_WON_BOLTS), count);
        {
            s32 ty = hud_scale_y(210.0f);
            text_print_wrapped_default(117, ty, 280, 400, 0x80F0F0F0, text, strlen(text));
        }
        y = screen_coord(g_hud_mode_l10, 294.0f, 3.0f);
        text_draw_medium(117, y, 0x80F0F0F0, GetLocalizedString(TEXT_NEW_CHALLENGE), -1);
        y = screen_coord(g_hud_mode_l10, 294.0f, 3.0f);
        text_draw_medium(274, y, 0x80F0F0F0, GetLocalizedString(TEXT_GALACTIC_MAP_31CD), -1);
    }
    return 1;
}
