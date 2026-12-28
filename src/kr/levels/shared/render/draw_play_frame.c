#include "common.h"
#include "game/render.h"

extern void RenderFrame_kr(void);

extern unsigned int g_draw_enable_mask_l00;

/* Sets a draw setting to a fixed value and renders the frame. */
void draw_play_frame_kr(void) {
 g_draw_enable_mask_l00 = 0x100FF;
 RenderFrame_kr();
}

/* Clears the screen to black, sets a draw setting and renders the frame. */
void draw_puzzle_frame_kr(void) {
 clear_large_picture(0);
 gfx_set_clear_color_packet(0, 0, 0, 0x80);
 g_draw_enable_mask_l00 = 0xF0;
 RenderFrame_kr();
}
