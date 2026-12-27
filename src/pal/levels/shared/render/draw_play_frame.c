#include "common.h"
#include "game/render.h"
extern unsigned int g_draw_enable_mask_l00;

/* Sets the screen overlay color and renders a frame. */
void draw_play_frame_pal(void) {
 g_draw_enable_mask_l00 = 0x100FF;
 RenderFrame();
}


/* Clears the screen to a color and renders a frame. */
void draw_puzzle_frame_pal(void) {
 clear_large_picture(0);
 gfx_set_clear_color_packet(0, 0, 0, 0x80);
 g_draw_enable_mask_l00 = 0xF0;
 RenderFrame();
}
