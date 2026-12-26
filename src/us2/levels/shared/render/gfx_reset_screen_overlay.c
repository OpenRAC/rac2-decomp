#include "common.h"
#include "game/render.h"
extern unsigned int g_screen_overlay_color;
extern short g_screen_overlay_active;
extern void RenderFrame_us2(void);

/* Resets the screen overlay and sets its colour from the active flag. */
void gfx_reset_screen_overlay_us2(void)
{
    gfx_append_draw_list_buffer_tag(0);
    gfx_set_clear_color_packet(0, 0, 0, 0x80);
    if (g_screen_overlay_active != 0)
        g_screen_overlay_color = 0x100FF;
    else
        g_screen_overlay_color = 0x70;
    RenderFrame_us2();
}
