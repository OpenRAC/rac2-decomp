#include "common.h"
#include "structs/gs.h"
#include "structs/gs_packet.h"
#include "game/math.h"
/* gfx_build_screen_sprite_packet (680 bytes, 28 places): builds a textured sprite packet from the draw state
 * table g_screen_adjust_offsets. -G8 sibling of put_draw_buffer_small.c.
 * Own unit: -O2 -G8 -ffunction-sections -frac2-sched-defer-const (config/cflags.txt). 0xE and
 * 0x8000 share $a2 in retail because the constant 0x8000 is born a cycle after t[1]'s store
 * ends its single-use pseudo; the switch defers a constant load issued right beside such a
 * store (docs/build/compiler-notes.md). Landed under the owner's standard of 12 November 2026
 * (any generally worded opt-in rule that makes a function match); forced on for every USA
 * v1.01 unit it changes 163 functions.
 */

typedef struct { unsigned long lo : 9; unsigned long hi : 55; } TexBits;
extern DisplayBuffers g_screen_adjust_offsets[];
extern s32 g_dma_packet_cursor[] MACRO_ADDR;
extern long g_quad_texture;
extern int sceGsSetDefDrawEnv(void *, short, short, short, short, short);

/* Builds the drawing packet for a picture used as a screen-sized sprite. It records the picture size and where it lives in video memory. */
void gfx_build_screen_sprite_packet(s32 width_log2, s32 height_log2, s32 vram_address, s32 mode) {
    DisplayBuffers *draw_state = g_screen_adjust_offsets;
    s32 tbw;
    long tex;
    u8 *env_start;
    long *packet;
    long register_list;
    long prim_value;

    tbw = width_log2 - 6;
    if (tbw <= 0) tbw = 1;
    draw_state->target_page = vram_address >> 13;
    draw_state->target_width = 1 << width_log2;
    draw_state->target_height = 1 << height_log2;
    tex = (vram_address >> 8) | ((long)(1 << tbw) << 14);
    tex |= (long)width_log2 << 26;
    tex |= (long)height_log2 << 30;
    tex |= 0x8000UL << 19;
    g_quad_texture = tex;
    FastMemZero16(g_dma_packet_cursor[0], 0xF0);
    *(u32 *)(g_dma_packet_cursor[0]) = DMA_CNT(14);
    DMA_WORD_ADDR(g_dma_packet_cursor[0]) = 0;
    DMA_WORD_VIF0(g_dma_packet_cursor[0]) = 0;
    DMA_WORD_VIF1(g_dma_packet_cursor[0]) = VIF_DIRECT(14);
    register_list = 0x4410;
    prim_value = 0x106;
    {
        long *t = (long *)(g_dma_packet_cursor[0] + 0x10);
        g_dma_packet_cursor[0] = (s32)t;
        t[0] = 0x1000000000000008UL;
        t[1] = 0xE;
    }
    env_start = (u8 *)g_dma_packet_cursor[0];
    packet = (long *)(env_start + 0x10);
    g_dma_packet_cursor[0] = (s32)packet;
    sceGsSetDefDrawEnv(packet, draw_state->target_pixels, draw_state->target_width, draw_state->target_height, 3, 0);
    ((TexBits *)(env_start + 0x10))->lo = draw_state->target_page;
    if (mode == 0) {
        packet[2] = draw_state->depth_page | ((long)(draw_state->depth_pixels & 0xF) << 24);
    } else {
        s32 size_log2 = width_log2 + height_log2;
        if (size_log2 > 16) size_log2 = 16;
        packet[2] = ((vram_address - (4 << size_log2)) >> 13) | ((long)(draw_state->depth_pixels & 0xF) << 24);
    }
    {
        long *t = (long *)(g_dma_packet_cursor[0] + 0x80);
        DisplayBuffers *screen_state = g_screen_adjust_offsets;
        g_dma_packet_cursor[0] = (s32)t;
        t[0] = 0x1000000000000001UL;
        t[1] = 0xE;
        t[2] = 0x30003;
        t[3] = 0x47;
        t[4] = 0x4400000000008001UL;
        t[5] = register_list;
        t[6] = prim_value;
        t[7] = 0;
        t[8] = (0x8000 - screen_state->target_width * 8) | ((long)(0x8000 - screen_state->target_height * 8) << 16);
        t[9] = (screen_state->target_width * 8 + 0x8000) | ((long)(screen_state->target_height * 8 + 0x7FF0) << 16);
    }
    g_dma_packet_cursor[0] += 0x50;
}
