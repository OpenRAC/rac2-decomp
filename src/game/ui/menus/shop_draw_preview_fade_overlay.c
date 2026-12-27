#include "common.h"
#include "structs/gs.h"
#include "structs/gs_packet.h"
#include "vector_math.h"
#include "game/render.h"
#include "globals/object_preview_state.h"

extern ObjectPreviewState g_object_preview_state __attribute__((sda));
extern DisplayBuffers g_screen_adjust_offsets;

/* Draws a black overlay on the screen whose strength follows the preview timer, to fade the screen. */
void shop_draw_preview_fade_overlay(void)
{
    int v;
    VU1_addGSregister(GS_REG_ALPHA, GS_BLEND_MIX);
    v = FloatToInt((1.0f - IntToFloat(g_object_preview_state.frames) * g_object_preview_state.rate) * 255.0f);
    gfx_draw_colored_rectangle(0, g_screen_adjust_offsets.display_height, 0, g_screen_adjust_offsets.display_width, (u64)(v << 24));
}
