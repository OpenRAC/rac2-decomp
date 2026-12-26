#include "common.h"
#include "structs/gs_packet.h"
#include "game/render.h"
#include "globals/screen_adjust_offsets.h"
#include "structs/screen_tint.h"
#include "structs/gs.h"


#define GS_BLEND_BITS 0xFF000000FFL /* all that ALPHA has */
#define HAS_ALPHA(color) ((color) & 0xFF000000)
extern int g_vram_zbuffer_address MACRO_ADDR;
extern DisplayBuffers g_screen_adjust_offsets;

/* The argument is a structure: a word at +4 and a double word at +8. */
/* Draws a screen-sized fade or tint step using the values stored in the given packet. */
/* rac1-decomp src/game/render/draw.c: draw_fogged_fullscreen_sprite() */
void gfx_draw_screen_tint_step(char *tint_data) {
    ScreenTint *tint = (ScreenTint *)tint_data;
    long blend = tint->blend;

    if (blend != 0) {
        VU1_addGSregister(GS_REG_ALPHA, blend & GS_BLEND_BITS);
    }
    if (HAS_ALPHA(tint->color.rgba) != 0) {
        VU1_addGSregister(GS_REG_ZBUF, (g_vram_zbuffer_address >> 13) | GS_DEPTH_24_BITS | GS_DEPTH_NOT_WRITTEN);
        gfx_draw_colored_rectangle(0, g_screen_adjust_offsets.display_height, 0, g_screen_adjust_offsets.display_width, tint->color.rgba);
        VU1_addGSregister(GS_REG_ZBUF, GS_ZBUF_24(g_vram_zbuffer_address));
    }
    if (tint->blend != 0) {
        VU1_addGSregister(GS_REG_ALPHA, GS_BLEND_MIX | GS_BLEND_FIXED(128));
    }
}

extern char *g_clear_color_dma_cursor;

extern char g_gfx_clear_packet_a[];

/* Packs a colour into the GS register 1 and writes the matching packet. */
/* Sets the screen clear color and adds a matching draw packet. */
void gfx_set_clear_color_packet(int red, int green, int blue, int alpha)
{
    unsigned long rgbaq;

    rgbaq = (unsigned long)red | ((unsigned long)green << 8);
    rgbaq |= ((unsigned long)blue << 16);
    rgbaq |= ((unsigned long)alpha << 24);
    VU1_addGSregister(GS_REG_RGBAQ, rgbaq);
    *(int *)g_clear_color_dma_cursor = DMA_REF(20);
    *(char **)(g_clear_color_dma_cursor + 4) = g_gfx_clear_packet_a;
    *(int *)(g_clear_color_dma_cursor + 8) = 0;
    *(int *)(g_clear_color_dma_cursor + 0xC) = VIF_DIRECT(20);
    g_clear_color_dma_cursor = g_clear_color_dma_cursor + 16;
}

extern int *g_dma_packet_cursor __attribute__((section(".sdata")));
extern int *g_clear_color_packet __attribute__((section(".sdata")));
extern int g_vram_cursor __attribute__((section(".sdata")));
extern int g_vram_frame_base __attribute__((section(".sdata")));
extern int g_vram_display_address __attribute__((section(".sdata")));
extern int g_palette_upload_count __attribute__((section(".sdata")));
extern int g_gfx_entry_count __attribute__((section(".sdata")));
extern long g_clear_color_word_a __attribute__((sda));
extern long g_clear_color_word_b __attribute__((sda));
extern int g_clear_color_word_c __attribute__((section(".sdata")));
extern long g_texture_upload_params[];
extern char g_hud_state[] __attribute__((sda));

/* SetupGifPaging, after RAC1 draw.c (GPL-3.0): marks the packet cursor in
   D_001B15F4 and reserves 0x10 bytes, restarts the texture allocation cursor,
   clears the upload count and the first dword of the paging slots, then, when
   arg0 is 0, clears the +4 half of the arena's 8-byte list entries: the list
   at +0x24 (count at +0x44 of the record at +0x18) where it is at least
   g_vram_display_address >> 8, and all of the list at +0x28 (count at +0x24).  The arena
   read at an offset is a two-word load, which keeps the second list's load out
   of the loop branch's delay slot. */
void SetupGifPaging(int keepEntries) {
    int *cursor = g_dma_packet_cursor;
    int i;

    g_clear_color_packet = cursor;
    cursor += 4;
    g_dma_packet_cursor = cursor;
    g_vram_cursor = g_vram_frame_base;
    g_palette_upload_count = 0;
    {
        int k;

        for (k = 0; k < g_gfx_entry_count; k++) {
            g_texture_upload_params[k * 2] = 0;
        }
    }
    g_clear_color_word_a = 0;
    g_clear_color_word_b = 0;
    g_clear_color_word_c = 0;
    if (keepEntries == 0) {
        for (i = 0; i < *(int *)(*(char **)(g_hud_state + 0x18) + 0x44); i++) {
            unsigned short *el = (unsigned short *)(i * 8 + *(int *)(g_hud_state + 0x24) + 4);

            if (*el >= (g_vram_display_address >> 8)) {
                *el = 0;
            }
        }
        {
            int j;

            for (j = 0; j < *(int *)(*(char **)(g_hud_state + 0x18) + 0x24); j++) {
                *(short *)(*(char **)(g_hud_state + 0x28) + j * 8 + 4) = 0;
            }
        }
    }
}
