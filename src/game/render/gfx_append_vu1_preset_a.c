#include "common.h"
#include "structs/gs_packet.h"

extern char *g_dma_packet_cursor __attribute__((sda));
extern char g_vu1_preset_a_packet[];

/* Queues a block of preset graphics data (table 1) for the vector unit. */
void gfx_append_vu1_preset_a(void)
{
    *(int *)(*(char * volatile *)&g_dma_packet_cursor + 0) = DMA_REF(3);
    *(char **)(*(char * volatile *)&g_dma_packet_cursor + 4) = g_vu1_preset_a_packet;
    *(int *)(*(char * volatile *)&g_dma_packet_cursor + 8) = 0;
    *(int *)(*(char * volatile *)&g_dma_packet_cursor + 12) = VIF_DIRECT(3);
    g_dma_packet_cursor = *(char * volatile *)&g_dma_packet_cursor + 16;
}
