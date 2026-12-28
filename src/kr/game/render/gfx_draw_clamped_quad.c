#include "common.h"
#include "structs/gs_packet.h"
#include "vector_math.h"

extern int g_screen_offset_x[] MACRO_ADDR, g_screen_offset_y[] MACRO_ADDR;
typedef union { int *p; int address; } PacketCursor;
extern PacketCursor g_dma_packet_cursor_l05[] MACRO_ADDR;
extern char g_clamped_quad_template_kr[];

/* Draws one picture of a letter, kept inside its part of the texture. Nothing is drawn when it is off the screen. */
void gfx_draw_clamped_quad_kr(float x, float y, float w, float h, int u, int v, int uw, int vh,
                              unsigned long rgba, unsigned long tex)
{
    int left = FloatToInt(x * 16.0f) + g_screen_offset_x[0] - 8;
    int right = FloatToInt((x + w) * 16.0f) + g_screen_offset_x[0] - 8;
    int top = FloatToInt(y * 16.0f) + g_screen_offset_y[0] - 8;
    int bottom = FloatToInt((y + h) * 16.0f) + g_screen_offset_y[0] - 8;
    int u_right, u_left, u_right16, v_bottom;
    long *gif_data;
    long max_u, min_u, min_v, clamp, wide_u;
    int *packet;

    if (left > 0x9000 || right < 0x7000 || top > 0x9000 || bottom < 0x7000)
        return;
    u_right = u + uw;
    v_bottom = v + vh;
    u_left = u * 16;
    u_right16 = u_right * 16;
    g_dma_packet_cursor_l05[0].p[0] = DMA_CNT(8);
    g_dma_packet_cursor_l05[0].p[1] = 0;
    g_dma_packet_cursor_l05[0].p[2] = 0;
    g_dma_packet_cursor_l05[0].p[3] = VIF_DIRECT(8);
    packet = g_dma_packet_cursor_l05[0].p;
    g_dma_packet_cursor_l05[0].p = packet + 4;
    qcopy(packet + 4, g_clamped_quad_template_kr);
    wide_u = u;
    max_u = ((long)u_right << 14) | 0xA;
    min_u = (wide_u << 4) | max_u;
    min_v = min_u | ((long)v << 24);
    clamp = min_v | ((long)v_bottom << 34);
    gif_data = (long *)(packet + 8);
    g_dma_packet_cursor_l05[0].p = packet + 8;
    gif_data[0] = tex;
    gif_data[1] = 0x154;
    gif_data[2] = clamp;
    gif_data[3] = rgba;
    gif_data[4] = (v << 20) + u_left;
    gif_data[5] = left | ((long)top << 16) | ((long)0xFFFFF0 << 32);
    gif_data[6] = (v << 20) + u_right16;
    gif_data[7] = right | ((long)top << 16) | ((long)0xFFFFF0 << 32);
    gif_data[8] = (v_bottom << 20) + u_left;
    gif_data[9] = left | ((long)bottom << 16) | ((long)0xFFFFF0 << 32);
    gif_data[10] = (v_bottom << 20) + u_right16;
    gif_data[11] = right | ((long)bottom << 16) | ((long)0xFFFFF0 << 32);
    gif_data[12] = 5;
    gif_data[13] = 0;
    g_dma_packet_cursor_l05[0].p = (int *)((char *)g_dma_packet_cursor_l05[0].p + 0x70);
}
