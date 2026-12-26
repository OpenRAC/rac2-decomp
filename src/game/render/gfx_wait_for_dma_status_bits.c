typedef unsigned char u8;
typedef unsigned long long u64;
typedef unsigned int u32;
#include "include_asm.h"
#include "names.h"

/* Measured partial C views; original types and object ownership are unknown. */

extern int g_dma_status_bits __attribute__((sda));

extern void ref_L00_0037B368_00(int ticks);

/* Measured partial layouts; original type and game roles are unknown. */

extern u32 g_data_ref_dma_cursor;

/* Measured partial layouts; original type and game roles are unknown. */

extern u32 g_vif_code_dma_cursor;

/* Measured partial layouts; original type and game roles are unknown. */


extern u32 g_gs_register_dma_cursor;

/* Measured partial layouts; original type and game roles are unknown. */


extern u32 g_fixed_block_dma_cursor;

extern u8 g_fixed_dma_block[];

/* Waits until none of the given status bits are set any more. */
void gfx_wait_for_dma_status_bits(u64 mask)
{
    while (g_dma_status_bits & mask)
        ref_L00_0037B368_00(0x400);
}

/* Adds one 16-byte entry to the packet list that points at a block of data. */
void VU1_addDataRef(u32 data_address, u32 tag_bits)
{
    *(u32 *)(g_data_ref_dma_cursor + 0) = tag_bits | 0x30000000u;
    *(u32 *)(g_data_ref_dma_cursor + 4) = data_address;
    *(u32 *)(g_data_ref_dma_cursor + 8) = 0;
    *(u32 *)(g_data_ref_dma_cursor + 0xC) = 0;
    g_data_ref_dma_cursor += 16;
}

/* func_002FC468 is matched in 002FC468.c (-G0: D_001B22A8 is loaded absolutely). */

/* Adds one 16-byte entry to the packet list that carries a single command word. */
void vu1_add_vif_code(u32 final_word)
{
    *(u32 *)(g_vif_code_dma_cursor + 0) = 0x10000000u;
    *(u32 *)(g_vif_code_dma_cursor + 4) = 0;
    *(u32 *)(g_vif_code_dma_cursor + 8) = 0;
    *(u32 *)(g_vif_code_dma_cursor + 0xC) = final_word;
    g_vif_code_dma_cursor += 16;
}

/* Adds a 48-byte entry to the packet list that writes one value to a graphics register. */
void VU1_addGSregister(u32 final_word, u64 value)
{
    *(u32 *)(g_gs_register_dma_cursor + 0) = 0x10000002u;
    *(u32 *)(g_gs_register_dma_cursor + 4) = 0;
    *(u32 *)(g_gs_register_dma_cursor + 8) = 0;
    *(u32 *)(g_gs_register_dma_cursor + 0xC) = 0x50000002u;
    *(u32 *)(g_gs_register_dma_cursor + 0x10) = 0x8001u;
    *(u32 *)(g_gs_register_dma_cursor + 0x14) = 0x10000000u;
    *(u32 *)(g_gs_register_dma_cursor + 0x18) = 0x0eu;
    *(u32 *)(g_gs_register_dma_cursor + 0x1C) = 0;
    *(u64 *)(g_gs_register_dma_cursor + 0x20) = value;
    *(u32 *)(g_gs_register_dma_cursor + 0x28) = final_word;
    *(u32 *)(g_gs_register_dma_cursor + 0x2C) = 0;
    g_gs_register_dma_cursor += 48;
}

/* func_002FC620 is matched in 002FC620.c (-G0: its globals are read absolutely). */





/* Adds two entries to the packet list that send a fixed block of eleven 16-byte pieces of data. */
void gfx_append_fixed_dma_block_tags(void)
{
    *(u32 *)(g_fixed_block_dma_cursor + 0) = 0x3000000bu;
    *(u32 *)(g_fixed_block_dma_cursor + 4) = (u32)g_fixed_dma_block;
    *(u32 *)(g_fixed_block_dma_cursor + 8) = 0;
    *(u32 *)(g_fixed_block_dma_cursor + 0xC) = 0x5000000bu;
    g_fixed_block_dma_cursor += 16;
}
