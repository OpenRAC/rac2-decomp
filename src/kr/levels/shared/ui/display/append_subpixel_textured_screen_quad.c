#include "common.h"
#include "structs/gs_packet.h"
#include "vector_math.h"
extern int g_screen_offset_x[] __attribute__((sda)), g_screen_offset_y[] __attribute__((sda));
typedef union { int *p; int address; } PacketCursor;
extern PacketCursor g_dma_packet_cursor_l05[] __attribute__((sda));
extern char g_quad_copy_template[];
/* RAC1 counterpart: append_subpixel_textured_screen_quad (src/game/draw.c). */
void AppendSubpixelTexturedScreenQuad_kr(float x, float y, float w, float h, int u, int v, int uw, int vh,
                   unsigned long rgba, unsigned long tex) {
    int left = FloatToInt(x * 16.0f) + g_screen_offset_x[0] - 8;
    int right = FloatToInt((x + w) * 16.0f) + g_screen_offset_x[0] - 8;
    int top = FloatToInt(y * 16.0f) + g_screen_offset_y[0] - 8;
    int bottom = FloatToInt((y + h) * 16.0f) + g_screen_offset_y[0] - 8;
    int u_right = (u + uw) * 16;
    int u_left = u * 16;
    int v_bottom = v + vh;
    long *gif_data;
    int *packet;

    g_dma_packet_cursor_l05[0].p[0] = DMA_CNT(7);
    g_dma_packet_cursor_l05[0].p[1] = 0;
    g_dma_packet_cursor_l05[0].p[2] = 0;
    g_dma_packet_cursor_l05[0].p[3] = VIF_DIRECT(7);
    packet = g_dma_packet_cursor_l05[0].p;
    g_dma_packet_cursor_l05[0].p = packet + 4;
    qcopy(packet + 4, g_quad_copy_template);
    gif_data = (long *)(packet + 8);
    g_dma_packet_cursor_l05[0].p = packet + 8;
    gif_data[0] = tex;
    gif_data[1] = 0x154;
    gif_data[2] = rgba;
    gif_data[3] = (v << 20) + u_left;
    gif_data[4] = left | ((long)top << 16) | ((long)0xFFFFF0 << 32);
    gif_data[5] = (v << 20) + u_right;
    gif_data[6] = right | ((long)top << 16) | ((long)0xFFFFF0 << 32);
    gif_data[7] = (v_bottom << 20) + u_left;
    gif_data[8] = left | ((long)bottom << 16) | ((long)0xFFFFF0 << 32);
    gif_data[9] = (v_bottom << 20) + u_right;
    gif_data[10] = right | ((long)bottom << 16) | ((long)0xFFFFF0 << 32);
    gif_data[11] = 0;
    g_dma_packet_cursor_l05[0].p = (int *)((char *)g_dma_packet_cursor_l05[0].p + 0x60);
}
