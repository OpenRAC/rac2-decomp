#include "common.h"
#include "structs/gs_packet.h"

/* A -G0 unit of its own, as gfx_append_vif_unpack_data.c: retail reads g_dma_packet_cursor, g_screen_width and g_screen_height
   absolutely (lui/lw) and only the last store, in the return's delay slot, through $gp. */
extern unsigned char *g_dma_packet_cursor __attribute__((sda));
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

    *(unsigned int *)(g_dma_packet_cursor + 0) = DMA_CNT(2);
    *(unsigned int *)(g_dma_packet_cursor + 4) = 0;
    *(unsigned int *)(g_dma_packet_cursor + 8) = 0;
    *(unsigned int *)(g_dma_packet_cursor + 0xC) = VIF_DIRECT(2);
    *(unsigned int *)(g_dma_packet_cursor + 0x10) = 0x8001;
    *(unsigned int *)(g_dma_packet_cursor + 0x14) = DMA_CNT(0);
    *(unsigned int *)(g_dma_packet_cursor + 0x18) = 0xE;
    *(unsigned int *)(g_dma_packet_cursor + 0x1C) = 0;
    *(unsigned long *)(g_dma_packet_cursor + 0x20) = scissor;
    *(unsigned int *)(g_dma_packet_cursor + 0x28) = 0x40;
    *(unsigned int *)(g_dma_packet_cursor + 0x2C) = 0;
    g_dma_packet_cursor += 0x30;
}
