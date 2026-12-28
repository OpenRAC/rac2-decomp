#include "common.h"
#include "enums/text_id_jp.h"
#include "hud_scale.h"
#include "structs/ui_kr.h"
#include "game/text.h"
#include "vector_math.h"
#include "game/render.h"

extern int text_draw_centered_small_l00_jp(int, int y, u64 style, void *text, int length);
extern int text_print_wrapped_default_jp(int, int y, int width, int height, unsigned long long color, void *text,
    int count);
extern void text_draw_small_scaled_jp(float x, float y, u64 color, u8 *text, int length, float scale);

extern s32 g_screen_width MACRO_ADDR;
extern u8 g_challenge_mode_count MACRO_ADDR;
extern UiState *g_ui_l05 MACRO_ADDR;
extern f32 g_hud_scale_l05;
extern s32 g_label_mode MACRO_ADDR;
extern s32 g_feltzin_mission MACRO_ADDR;
extern s32 g_feltzin_selected_entry __attribute__((sda));
extern s32 g_feltzin_challenge_data[] SDATA(D_L05_001B1350);
extern s32 g_feltzin_reward_table[][3] SDATA(D_L05_001B13F8);

extern s32 sprintf(char *, char *, ...);

/* The shape of scaled_screen_coord in src/game/ui/menus/old_options_page_draw.c, with this level's display scale. */
static __inline__ s32 screen_coord(s32 mode, f32 value, f32 offset)
{
    f32 scaled = value * g_hud_scale_l05 + 0.5f;

    if (mode == 1)
        return (s32)(scaled + offset);
    return (s32)scaled;
}

HUD_SCALE_Y(g_hud_scale_l05, g_label_mode)

s32 hud_draw_reward_panel_l05_jp(void) {
    char line[128];
    f32 center_x = IntToFloat(g_screen_width) * 0.5f;
    char *text;
    s32 x, y, reward, tier;

    if ((unsigned char *)g_ui_l05 != 0) {
        gfx_draw_scaled_object(image_table_find(g_ui_l05->images, 0x45), center_x, (f32)hud_scale_y(200.0f), 0x60442D00, 1.0f, 0.0f);
        gfx_draw_scaled_object(image_table_find(g_ui_l05->images, 0x44), center_x, (f32)hud_scale_y(200.0f), 0x55F0C070, 1.0f, 0.0f);
        sprintf(line, GetLocalizedString(TEXT_CHALLENGE), g_feltzin_selected_entry + 1);
        text = GetLocalizedString(TEXT_CONGRATULATIONS_2F93);
        x = FloatToInt(center_x);
        y = screen_coord(g_label_mode, 46.0f, -2.0f);
        text_draw_centered_small_l00_jp(x, y, 0x80F0F0F0, text, strlen(text));
        text = GetLocalizedString(TEXT_CHOOSE_A_NEW_CHALLENGE);
        {
            s32 ty = hud_scale_y(131.0f);
            text_print_wrapped_default_jp(117, ty, 280, 400, 0x80F0F0F0, text, strlen(text));
        }
        tier = g_feltzin_challenge_data[g_feltzin_mission] - 1;
        if (tier >= 3)
            tier = 2;
        reward = g_feltzin_reward_table[g_feltzin_mission][tier];
        if (g_challenge_mode_count != 0)
            reward *= 10;
        text = line;
        if (reward == 0)
            sprintf(line, GetLocalizedString(TEXT_COORDINATES_FOR_NOTAK));
        else
            sprintf(line, GetLocalizedString(TEXT_YOU_WON_BOLTS), reward);
        {
            s32 ty = hud_scale_y(210.0f);
            text_print_wrapped_default_jp(117, ty, 280, 400, 0x80F0F0F0, text, strlen(text));
        }
        text_draw_small_scaled_jp(111.0f, (f32)screen_coord(g_label_mode, 295.0f, 3.0f), 0x80F0F0F0, GetLocalizedString(TEXT_NEW_CHALLENGE), -1, 0.9f);
        text_draw_small_scaled_jp(268.0f, (f32)screen_coord(g_label_mode, 295.0f, 3.0f), 0x80F0F0F0, GetLocalizedString(TEXT_GALACTIC_MAP_31CD), -1, 0.9f);
    }
    return 1;
}
