#include "common.h"
#include "structs/gs_packet.h"

extern char *g_dma_packet_cursor __attribute__((sda));
extern char g_dma_strip_packet_first[];
extern char g_dma_strip_packet_second[];

/* Queues a draw list that runs the first set of screen strip packets. */
void gfx_queue_first_strip_packet(void)
{
    *(int *)(g_dma_packet_cursor) = DMA_REF(38);
    DMA_WORD_ADDR(g_dma_packet_cursor) = (int)g_dma_strip_packet_first;
    DMA_WORD_VIF0(g_dma_packet_cursor) = 0;
    DMA_WORD_VIF1(g_dma_packet_cursor) = VIF_DIRECT(38);
    g_dma_packet_cursor = g_dma_packet_cursor + 16;
}


/* Queues a draw list that runs the second set of screen strip packets. */
void gfx_queue_second_strip_packet(void)
{
    *(int *)(g_dma_packet_cursor) = DMA_REF(41);
    DMA_WORD_ADDR(g_dma_packet_cursor) = (int)g_dma_strip_packet_second;
    DMA_WORD_VIF0(g_dma_packet_cursor) = 0;
    DMA_WORD_VIF1(g_dma_packet_cursor) = VIF_DIRECT(41);
    g_dma_packet_cursor = g_dma_packet_cursor + 16;
}
