#include "common.h"
#include "game/render.h"
extern unsigned int g_screen_overlay_color;

void gfx_set_draw_mode_and_render_us2(void) {
 g_screen_overlay_color = 0x100FF;
 RenderFrame();
}


void gfx_clear_screen_and_render_us2(void) {
 gfx_append_draw_list_buffer_tag(0);
 gfx_set_clear_color_packet(0, 0, 0, 0x80);
 g_screen_overlay_color = 0xF0;
 RenderFrame();
}
