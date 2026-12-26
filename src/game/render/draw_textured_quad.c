#include "common.h"
#include "structs/gs_packet.h"
#include "globals/screen_width.h"

typedef struct { unsigned int tag, addr, vif0, vif1; } QuadDmaTag;
union QuadCursor { QuadDmaTag *tag; int *words; unsigned char *bytes; int addr; };
extern union QuadCursor g_dma_packet_cursor __attribute__((sda));
extern ScreenWidth g_screen_width __attribute__((sda));
extern char g_dma_packet_template_a[];

/* DrawTexturedQuad, adapted from OpenRAC/rac1-decomp src/game/draw.c (GPL-3.0).
 * RAC2 reads the y extent first and adjusts y into variables of their own: sched1 ranks an
 * in-place `y0 -= 8` behind the v + vh sum, because it adds a live register. */
/* Draws a picture on the screen as a rectangle. */
void DrawTexturedQuad(int x, int y, int width, int height, int u, int v, int u_width, int v_height,
                   unsigned long rgba, unsigned long tex)
{
    int top_edge = y * 16 + g_screen_width.top;
    int bottom_edge = (y + height) * 16 + g_screen_width.top;
    int left_fixed = x * 16 + g_screen_width.left - 8;
    int right_fixed = (x + width) * 16 + g_screen_width.left - 8;
    int u_right = (u + u_width) * 16;
    int u_left = u * 16;
    int top_fixed = top_edge - 8;
    int bottom_fixed = bottom_edge - 8;
    int v_bottom = v + v_height;
    long *regs;
    int *packet;

    g_dma_packet_cursor.words[0] = DMA_CNT(7);
    g_dma_packet_cursor.words[1] = 0;
    g_dma_packet_cursor.words[2] = 0;
    g_dma_packet_cursor.words[3] = VIF_DIRECT(7);
    packet = g_dma_packet_cursor.words;
    g_dma_packet_cursor.words = packet + 4;
    qcopy(packet + 4, g_dma_packet_template_a);
    regs = (long *)(packet + 8);
    g_dma_packet_cursor.words = packet + 8;
    regs[0] = tex;
    regs[1] = 0x154;
    regs[2] = rgba;
    regs[3] = (v << 20) + u_left;
    regs[4] = left_fixed | ((long)top_fixed << 16) | ((long)0xFFFFF0 << 32);
    regs[5] = (v << 20) + u_right;
    regs[6] = right_fixed | ((long)top_fixed << 16) | ((long)0xFFFFF0 << 32);
    regs[7] = (v_bottom << 20) + u_left;
    regs[8] = left_fixed | ((long)bottom_fixed << 16) | ((long)0xFFFFF0 << 32);
    regs[9] = (v_bottom << 20) + u_right;
    regs[10] = right_fixed | ((long)bottom_fixed << 16) | ((long)0xFFFFF0 << 32);
    regs[11] = 0;
    g_dma_packet_cursor.words = (int *)((char *)g_dma_packet_cursor.words + 0x60);
}
