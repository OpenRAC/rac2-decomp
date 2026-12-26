#include "common.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/render.h"
#include "globals/view_params.h"
#include "globals/screen_adjust_offsets.h"
#include "globals/screen_width.h"

/* gfx_configure_projection_us2, the v2.00 copy of gfx_configure_projection: the same C without the unk_A0 and unk_A4 stores. */

extern ViewParams g_view_params;

extern ScreenWidth g_screen_width __attribute__((sda));
extern ScreenAdjustOffsets g_screen_adjust_offsets;

/* Sets up the screen size and view limits from the given values, then applies them (USA v2.00). */
void gfx_configure_projection_us2(int width, int height, float scale, float limit_a, float limit_b, float limit_c, float limit_d)
{
    int half_w = width >> 1;
    int half_h = height >> 1;
    float half_height_f;
    g_screen_width.width = width;
    g_screen_width.height = height;
    g_screen_width.half_width = half_w;
    g_screen_width.half_height = half_h;
    g_screen_width.left = (2048 - half_w) << 4;
    g_screen_width.top = (2048 - half_h) << 4;
    g_screen_width.right = (half_w + 2048) << 4;
    g_screen_width.bottom = (half_h + 2048) << 4;
    g_view_params.fov = scale;
    g_view_params.half_width = IntToFloat(width) * 0.5f;
    half_height_f = IntToFloat(height) * 0.5f;
    g_view_params.half_height = half_height_f;
    g_view_params.center_x4 = g_view_params.half_width * 4.0f;
    g_view_params.center_y4 = half_height_f * 4.0f;
    g_view_params.fog_near = limit_a;
    g_view_params.fog_far = limit_b;
    g_view_params.fog_near_value = limit_c;
    g_view_params.fog_far_value = limit_d;
    UpdateViewContext();
}

/* gfx_init_view_context_us2, the v2.00 copy of gfx_init_view_context: the unk_A0 and unk_A4 stores go, and a call replaces the last four. */
/* Sets the default screen size and view limits from the display adjust offsets, then applies the display config. */
void gfx_init_view_context_us2(void)
{
    short width = g_screen_adjust_offsets.width;
    short height = g_screen_adjust_offsets.height;
    int half_width = width >> 1;
    int half_height = height >> 1;
    float half_height_f;

    g_screen_width.width = width;
    g_screen_width.height = height;
    g_screen_width.half_width = half_width;
    g_screen_width.half_height = half_height;
    g_screen_width.left = (2048 - half_width) << 4;
    g_screen_width.top = (2048 - half_height) << 4;
    g_screen_width.right = (half_width + 2048) << 4;
    g_screen_width.bottom = (half_height + 2048) << 4;

    g_view_params.fov = 0.62f;
    g_view_params.half_width = IntToFloat(width) * 0.5f;
    half_height_f = IntToFloat(g_screen_adjust_offsets.height) * 0.5f;
    g_view_params.half_height = half_height_f;
    g_view_params.center_x4 = g_view_params.half_width * 4.0f;
    g_view_params.center_y4 = half_height_f * 4.0f;
    UpdateFog();
}
