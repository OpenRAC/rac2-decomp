#include "common.h"
#include "game/render.h"

extern unsigned int g_draw_enable_mask_l00;

/* Sets a draw setting to a fixed value and renders the frame. */
void draw_play_frame(void) {
 g_draw_enable_mask_l00 = 0x100FF;
 RenderFrame();
}


/* Clears the screen to black, sets a draw setting and renders the frame. */
void draw_puzzle_frame(void) {
 clear_large_picture(0);
 gfx_set_clear_color_packet(0, 0, 0, 0x80);
 g_draw_enable_mask_l00 = 0xF0;
 RenderFrame();
}

extern int g_screen_flag_enabled_l00;

/* Turns a draw flag on. */
void gfx_enable_draw_flag(void) {
    g_screen_flag_enabled_l00 = 1;
}

/* Turns a draw flag off. */
void gfx_disable_draw_flag(void) {
    g_screen_flag_enabled_l00 = 0;
}

/* ---- 0x002E73E0: a counter bump around three measured callees. ---- */

extern int g_play_frame_count_l00;
extern int g_vram_display_address;
extern int g_screen_height;

extern void ref_L00_002E73E0_00(int);
extern int ref_L00_002E73E0_01(void);
extern void ref_L00_002E73E0_02(void *, int, int);

extern int sceGsSyncV(int);

/* Starts a draw pass, bumps a frame counter and draws the given item. */
void gfx_draw_item_with_pass(void *item) {
    ref_L00_002E73E0_00(1);
    sceGsSyncV(0);
    g_play_frame_count_l00 = g_play_frame_count_l00 + 1;
    ref_L00_002E73E0_01();
    ref_L00_002E73E0_02(item, g_vram_display_address, g_screen_height << 11);
}
