#include "common.h"
#include "hud_scale.h"
#include "structs/ui.h"
#include "game/text.h"
#include "vector_math.h"
#include "game/render.h"
extern int g_global_object_data __attribute__((sda));
extern UiState *g_ui_alt[] __attribute__((sda));
extern float g_hud_scale_l00[] __attribute__((sda));
extern int g_global_object_timer[] __attribute__((sda));
extern char g_str_spider_bot_timer_format[];
extern int math_split_time_into_parts(int, int *, int *, int *);
extern int sprintf(char *, char *, ...);

/* The display mode word beside the HUD scale. */
extern int g_hud_mode_l00[] __attribute__((sda));

HUD_SCALE_Y(g_hud_scale_l00[0], g_hud_mode_l00[0])

/* Draws the HUD timer: two labels from the text table, then the time split into three
   fields, formatted and drawn centred, scaled by the HUD scale. */
/* Draws the Turret Spider Bot countdown timer on the screen. */
int spider_bot_draw_timer(void)
{
    char text[64];
    int minutes, seconds, hundredths;

    if (g_global_object_data == 0)
        return 1;
    gfx_draw_scaled_object_two_axes(image_table_find(((u8 *)g_ui_alt[0] + 0x8710), 0xC1), 0x60442D00, 454.0f, (float)hud_scale_y(380.0f), -0.5f, 1.0f, 0.0f);
    gfx_draw_scaled_object_two_axes(image_table_find(((u8 *)g_ui_alt[0] + 0x8710), 0xC2), 0x55F0C070, 454.0f, (float)hud_scale_y(380.0f), -0.5f, 1.0f, 0.0f);
    math_split_time_into_parts(g_global_object_timer[0], &minutes, &seconds, &hundredths);
    sprintf(text, g_str_spider_bot_timer_format, minutes, seconds, hundredths);
    text_draw_medium(FloatToInt(405.0f), hud_scale_y(372.0f),
                  0x80808080UL, text, 128);
    return 1;
}
