#include "common.h"
#include "game/render.h"
extern unsigned int g_screen_overlay_color;

void draw_play_frame_us2(void) {
 g_screen_overlay_color = 0x100FF;
 RenderFrame();
}


void draw_puzzle_frame_us2(void) {
 clear_large_picture(0);
 gfx_set_clear_color_packet(0, 0, 0, 0x80);
 g_screen_overlay_color = 0xF0;
 RenderFrame();
}
