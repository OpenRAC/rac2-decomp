typedef unsigned char u8;
typedef unsigned int u32;
#include "names.h"


/* Measured partial layouts; original type and game roles are unknown. */


extern u32 g_tag_a_dma_packet_cursor;

extern u8 g_tag_a_gs_packet_data[];

/* Measured partial layouts; original type and game roles are unknown. */


extern u32 g_tag_b_dma_packet_cursor;

extern u8 g_tag_b_gs_packet_data[];

extern int ref_L00_002F0DA8_00;

/* Adds a small command to the graphics packet list. */
void gfx_append_gs_packet_tag_a(void)
{
    *(u32 *)(g_tag_a_dma_packet_cursor + 0) = 0x30000026u;
    *(u32 *)(g_tag_a_dma_packet_cursor + 4) = (u32)g_tag_a_gs_packet_data;
    *(u32 *)(g_tag_a_dma_packet_cursor + 8) = 0;
    *(u32 *)(g_tag_a_dma_packet_cursor + 0xC) = 0x50000026u;
    g_tag_a_dma_packet_cursor += 16;
}

/* Adds a small command to the graphics packet list. */
void gfx_append_gs_packet_tag_b(void)
{
    *(u32 *)(g_tag_b_dma_packet_cursor + 0) = 0x30000029u;
    *(u32 *)(g_tag_b_dma_packet_cursor + 4) = (u32)g_tag_b_gs_packet_data;
    *(u32 *)(g_tag_b_dma_packet_cursor + 8) = 0;
    *(u32 *)(g_tag_b_dma_packet_cursor + 0xC) = 0x50000029u;
    g_tag_b_dma_packet_cursor += 16;
}

/* Returns a stored global value. */
int level_get_stored_global(void)
{
    return ref_L00_002F0DA8_00;
}
