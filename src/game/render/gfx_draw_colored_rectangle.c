#include "common.h"
#include "structs/gs_packet.h"

extern union PacketCursor g_dma_packet_cursor __attribute__((sda));
extern u64 g_rect_header_packet[2];
extern u64 g_rect_vertex_header_packet[2];
extern int g_screen_offset_y __attribute__((sda));
extern int g_screen_offset_x __attribute__((sda));

/* Draws a flat rectangle of one color between screen rows `top` and `bottom` and columns `left`
   and `right`, given in pixels, by appending a packet to the draw list. */
void gfx_draw_colored_rectangle(int top, int bottom, int left, int right, u64 color)
{
    unsigned char *current, *next;
    const u64 depth_bits = 0xFFFFF000000000ULL;
    g_dma_packet_cursor.tag->tag = DMA_CNT(5);
    g_dma_packet_cursor.tag->addr = 0;
    g_dma_packet_cursor.tag->vif0 = 0;
    g_dma_packet_cursor.tag->vif1 = VIF_DIRECT(5);
    {
        unsigned char *header_base = g_dma_packet_cursor.bytes;
        unsigned char *header = header_base + 0x10;
        g_dma_packet_cursor.bytes = header;
        qcopy(header, g_rect_header_packet);
        *(s16 *)(header_base + 0x10) = -32767;
    }
    {
        unsigned char *color_base = g_dma_packet_cursor.bytes;
        unsigned char *color_packet = color_base + 0x10;
        g_dma_packet_cursor.bytes = color_packet;
        *(u64 *)(color_base + 0x10) = 0x144;
        GS_VALUE(color_packet, 1) = color;
    }
    {
        unsigned char *vertex_base = g_dma_packet_cursor.bytes;
        unsigned char *vertex_header = vertex_base + 0x10;
        g_dma_packet_cursor.bytes = vertex_header;
        qcopy(vertex_header, g_rect_vertex_header_packet);
        *(s16 *)(vertex_base + 0x10) = -32764;
    }
    top <<= 4;
    bottom <<= 4;
    left <<= 4;
    right <<= 4;
    {
        int screen_y = top + g_screen_offset_y;
        int screen_x = left + g_screen_offset_x;
        current = g_dma_packet_cursor.bytes;
        next = current + 0x10;
        g_dma_packet_cursor.bytes = next;
        *(u64 *)(current + 0x10) = (u64)(screen_x - 8) |
                                  ((u64)(screen_y - 8) << 16) | depth_bits;
    }
    {
        int screen_y = top + g_screen_offset_y;
        int screen_x = right + g_screen_offset_x;
        *(u64 *)(next + 8) = (u64)(screen_x - 8) | ((u64)(screen_y - 8) << 16) | depth_bits;
    }
    {
        int screen_y = bottom + g_screen_offset_y;
        int screen_x = left + g_screen_offset_x;
        *(u64 *)(next + 0x10) = (u64)(screen_x - 8) | ((u64)(screen_y - 8) << 16) | depth_bits;
    }
    {
        int screen_y = bottom + g_screen_offset_y;
        int screen_x = right + g_screen_offset_x;
        *(u64 *)(next + 0x18) = (u64)(screen_x - 8) | ((u64)(screen_y - 8) << 16) | depth_bits;
    }
    g_dma_packet_cursor.addr += 0x20;
}
