#include "common.h"
#include "hud_scale.h"
#include "structs/ui.h"
#include "game/text.h"
#include "vector_math.h"
#include "game/render.h"
extern int g_hud_timer_a_state __attribute__((sda));
extern UiState *g_ui[] __attribute__((sda));
extern float g_hud_scale[] __attribute__((sda));
extern int g_hud_timer_a[] __attribute__((sda));
extern char g_str_hud_timer_a_format[];
extern int math_split_time_into_parts(int, int *, int *, int *);
extern int sprintf(char *, char *, ...);

/* The display mode word beside the HUD scale. */
extern int g_hud_mode[] __attribute__((sda));

HUD_SCALE_Y(g_hud_scale[0], g_hud_mode[0])

/* Draws the HUD timer: two labels from the text table, then the time split into three
   fields, formatted and drawn centred, scaled by the HUD scale. */
int hud_draw_timer_a(void)
{
    char text[64];
    int hours, minutes, seconds;

    if (g_hud_timer_a_state == 0)
        return 1;
    gfx_draw_scaled_object_two_axes(image_table_find((int)g_ui[0] + 0x8710, 0xC1), 0x60442D00, 454.0f, (float)hud_scale_y(380.0f), -0.5f, 1.0f, 0.0f);
    gfx_draw_scaled_object_two_axes(image_table_find((int)g_ui[0] + 0x8710, 0xC2), 0x55F0C070, 454.0f, (float)hud_scale_y(380.0f), -0.5f, 1.0f, 0.0f);
    math_split_time_into_parts(g_hud_timer_a[0], &hours, &minutes, &seconds);
    sprintf(text, g_str_hud_timer_a_format, hours, minutes, seconds);
    text_draw_medium(FloatToInt(405.0f), hud_scale_y(372.0f),
                  0x80808080UL, text, 128);
    return 1;
}
