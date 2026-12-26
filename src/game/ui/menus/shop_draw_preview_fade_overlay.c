#include "common.h"
#include "vector_math.h"
#include "game/render.h"

/* State of the object preview (see gfx_copy_image_to_gs_blocks.c). */
typedef struct {
    short s00;
    short frames;
    float rate;
    char pad08[0x34 - 0x08];
    unsigned char phase;
    unsigned char spin;
} PreviewState;

extern PreviewState g_object_preview_state __attribute__((sda));
extern short g_screen_adjust_offsets[];

/* Draws a black overlay on the screen whose strength follows the preview timer, to fade the screen. */
void shop_draw_preview_fade_overlay(void)
{
    int v;
    VU1_addGSregister(0x42, 0x44);
    v = FloatToInt((1.0f - IntToFloat(g_object_preview_state.frames) * g_object_preview_state.rate) * 255.0f);
    gfx_draw_colored_rectangle(0, g_screen_adjust_offsets[0xA9], 0, g_screen_adjust_offsets[0xA8], (u64)(v << 24));
}
