#include "common.h"
#include "structs/gs_packet.h"

/* A -G0 unit of its own, as gfx_append_vif_unpack_data.c: retail reads g_dma_packet_cursor, g_screen_width and g_screen_height
   absolutely (lui/lw) and only the last store, in the return's delay slot, through $gp. */
extern union PacketCursor g_dma_packet_cursor __attribute__((sda));
extern int g_screen_width __attribute__((sda));
extern int g_screen_height __attribute__((sda));

/* Clamps a rectangle to the g_screen_width x g_screen_height screen and appends the packet that writes
   it to GS register 0x40 (the packet VU1_addGSregister builds for any register). The value is
   built one field at a time: a single four-way | expression is regrouped by the compiler and
   computes the halves in another order. */
/* Limits a drawing rectangle to the screen size and queues it for the graphics chip. */
void VU1_setScissor(int x0, int x1, int y0, int y1)
{
    int max_x = g_screen_width - 1;
    int max_y = g_screen_height - 1;
    unsigned long scissor;

    if (x0 < 0) x0 = 0;
    if (x1 > max_x) x1 = max_x;
    if (y0 < 0) y0 = 0;
    if (y1 > max_y) y1 = max_y;
    scissor = x0;
    scissor |= (unsigned long)x1 << 16;
    scissor |= (unsigned long)y0 << 32;
    scissor |= (unsigned long)y1 << 48;

    g_dma_packet_cursor.tag->tag = DMA_CNT(2);
    g_dma_packet_cursor.tag->addr = 0;
    g_dma_packet_cursor.tag->vif0 = 0;
    g_dma_packet_cursor.tag->vif1 = VIF_DIRECT(2);
    g_dma_packet_cursor.tag[1].tag = 0x8001;
    g_dma_packet_cursor.tag[1].addr = DMA_CNT(0);
    g_dma_packet_cursor.tag[1].vif0 = 0xE;
    g_dma_packet_cursor.tag[1].vif1 = 0;
    *(unsigned long *)(g_dma_packet_cursor.bytes + 0x20) = scissor;
    g_dma_packet_cursor.tag[2].vif0 = 0x40;
    g_dma_packet_cursor.tag[2].vif1 = 0;
    g_dma_packet_cursor.addr += 0x30;
}
