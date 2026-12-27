#include "common.h"

/* Measured partial layouts; original type and game roles are unknown. */


extern u32 g_tag_a_dma_packet_cursor;

extern u8 g_tag_a_gs_packet_data[];

/* Measured partial layouts; original type and game roles are unknown. */


extern u32 g_tag_b_dma_packet_cursor;

extern u8 g_tag_b_gs_packet_data[];

extern int g_menu_mode;

/* Adds a small command to the graphics packet list. */
void gfx_append_gs_packet_tag_a(void)
{
    *(u32 *)g_tag_a_dma_packet_cursor = 0x30000026;
    *(u32 *)(g_tag_a_dma_packet_cursor + 4) = (u32)g_tag_a_gs_packet_data;
    *(u32 *)(g_tag_a_dma_packet_cursor + 8) = 0;
    *(u32 *)(g_tag_a_dma_packet_cursor + 0xC) = 0x50000026;
    g_tag_a_dma_packet_cursor += 16;
}

/* Adds a small command to the graphics packet list. */
void gfx_append_gs_packet_tag_b(void)
{
    *(u32 *)g_tag_b_dma_packet_cursor = 0x30000029;
    *(u32 *)(g_tag_b_dma_packet_cursor + 4) = (u32)g_tag_b_gs_packet_data;
    *(u32 *)(g_tag_b_dma_packet_cursor + 8) = 0;
    *(u32 *)(g_tag_b_dma_packet_cursor + 0xC) = 0x50000029;
    g_tag_b_dma_packet_cursor += 16;
}

/* Returns a stored global value. */
int level_get_stored_global(void)
{
    return g_menu_mode;
}
