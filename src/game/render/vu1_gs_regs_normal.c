#include "common.h"
#include "structs/gs_packet.h"

extern char *g_dma_packet_cursor __attribute__((sda));
extern char g_vu1_preset_b_packet[];

/* Queues a block of preset graphics data (table 2) for the vector unit. */
void VU1_gsRegsNormal(void)
{
    *(int *)(g_dma_packet_cursor) = DMA_REF(3);
    DMA_WORD_ADDR(g_dma_packet_cursor) = (int)g_vu1_preset_b_packet;
    DMA_WORD_VIF0(g_dma_packet_cursor) = 0;
    DMA_WORD_VIF1(g_dma_packet_cursor) = VIF_DIRECT(3);
    g_dma_packet_cursor = g_dma_packet_cursor + 16;
}
