#include "common.h"
#include "structs/gs_packet.h"
#include "structs/moby.h"
#include "game/render.h"
#include "vector_math.h"
extern short g_screen_adjust_offsets[];

/* Draws a gray flash over the whole screen that fades out as time passes. */
void gfx_draw_screen_flash_fade(Moby *arg)
{
    int *vars = arg->pvars;
    short *display;
    int gray;
    int rgba;

    gray = 128 - FloatToInt((float)(vars[2] * 2));
    rgba = gray << 24;
    rgba |= gray << 16;
    rgba |= gray << 8;
    rgba |= gray;
    VU1_addGSregister(GS_REG_ALPHA, GS_BLEND_ADD);
    display = g_screen_adjust_offsets;
    gfx_draw_colored_rectangle(0, display[0xA9], 0, display[0xA8], rgba);
    gfx_draw_colored_rectangle(0, display[0xA9], 0, display[0xA8], rgba);
    gfx_draw_colored_rectangle(0, display[0xA9], 0, display[0xA8], rgba);
    gfx_draw_colored_rectangle(0, display[0xA9], 0, display[0xA8], rgba);
}
