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
    ViewParams *context = &g_view_params;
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
    context->fov = scale;
    context->half_width = IntToFloat(width) * 0.5f;
    half_height_f = IntToFloat(height) * 0.5f;
    context->half_height = half_height_f;
    context->center_x4 = context->half_width * 4.0f;
    context->center_y4 = half_height_f * 4.0f;
    context->fog_near = limit_a;
    context->fog_far = limit_b;
    context->fog_near_value = limit_c;
    context->fog_far_value = limit_d;
    UpdateViewContext();
}

/* gfx_init_view_context_us2, the v2.00 copy of gfx_init_view_context: the unk_A0 and unk_A4 stores go, and a call replaces the last four. */
/* Sets the default screen size and view limits from the display adjust offsets, then applies the display config. */
void gfx_init_view_context_us2(void)
{
    ScreenAdjustOffsets *dimensions = &g_screen_adjust_offsets;
    ViewParams *view = &g_view_params;
    short width = dimensions->width;
    short height = dimensions->height;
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

    view->fov = 0.62f;
    view->half_width = IntToFloat(width) * 0.5f;
    half_height_f = IntToFloat(dimensions->height) * 0.5f;
    view->half_height = half_height_f;
    view->center_x4 = view->half_width * 4.0f;
    view->center_y4 = half_height_f * 4.0f;
    gfx_update_fog();
}
