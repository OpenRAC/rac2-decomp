#include "common.h"

/* Separate from the SDK unit; -fno-strength-reduce preserves the two
 * eight-byte cursor advances for each sprite's corner pair. */
typedef struct {
    char pad[0x150];
    short x;
    short y;
} Screen;
extern Screen g_screen_adjust_offsets;
extern int *volatile g_dma_packet_cursor MACRO_ADDR;

/* Draws a strip of sprites across the screen in one colour, built straight into the graphics packet list. It resets the buffer used for shadows. */
void gfx_shadow_buffer_color_fill_draw(long color)
{
    int screen_width, screen_height, strip_count;
    long *words;
    int *packet;
    int i;
    int left_x;
    int right_x;
    int zero;
    int step;
    long *corners;

    screen_width = g_screen_adjust_offsets.x;
    screen_height = g_screen_adjust_offsets.y;
    strip_count = screen_width / 32;

    /* The packet cursor is reloaded between these header writes in retail. */
    *(int *)g_dma_packet_cursor = (strip_count + 5) | 0x10000000;
    *(int *)((char *)g_dma_packet_cursor + 4) = 0;
    *(int *)((char *)g_dma_packet_cursor + 8) = 0;
    *(int *)((char *)g_dma_packet_cursor + 0xC) = (strip_count + 5) | 0x50000000;
    packet = g_dma_packet_cursor;
    g_dma_packet_cursor = packet + 4;
    words = (long *)(packet + 4);
    zero = 0;
    words[zero] = 0x1000000000000001L;

    words[1] = 0xE;
    words[2] = 0x3D801;
    words[3] = 0x47;
    words[4] = 0x2400000000000001L;
    words[5] = 0x10;
    words[6] = 0x146;
    words[7] = color;
    words[8] = (long)(strip_count | 0x8000) | 0x2400000000000000L;
    words[9] = 0x44;
    i = zero;
    if (strip_count > zero) {
        long top_bits = (long)(0x8000 - screen_height * 8) << 16;
        long bottom_bits = (long)(screen_height * 8 + 0x7FF0) << 16;

        left_x = 0x8000 + -(screen_width * 8);
        right_x = 0x8200 + -(screen_width * 8);
        corners = (long *)((char *)packet + 0x60);
        do {
            step = 0x200;
            *corners++ = left_x | top_bits;
            *corners++ = right_x | bottom_bits;
            right_x += step;
            left_x += step;
            i++;
        } while (i < strip_count);
    }
    {
        int *end = (int *)((char *)g_dma_packet_cursor + (strip_count * 16 + 0x50));
        g_dma_packet_cursor = end;
        *end = 0x10000000;
    }
    *(int *)((char *)g_dma_packet_cursor + 4) = 0;
    *(int *)((char *)g_dma_packet_cursor + 8) = 0x13000000;
    *(int *)((char *)g_dma_packet_cursor + 0xC) = 0;
    g_dma_packet_cursor = g_dma_packet_cursor + 4;
}
