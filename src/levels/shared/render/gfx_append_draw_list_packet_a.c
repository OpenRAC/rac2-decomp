#include "common.h"

/* Measured partial layouts; original type and game roles are unknown. */



extern u8 g_draw_list_packet_a[];


extern u8 g_draw_list_packet_b[];

extern u32 g_dma_packet_cursor;

extern u8 g_draw_list_packet_c[];

/* Adds a small fixed graphics packet to the end of the draw list and moves the list pointer forward. */
void gfx_append_draw_list_packet_a(void)
{
    *(u32 *)g_dma_packet_cursor = 0x30000003;
    *(u32 *)(g_dma_packet_cursor + 4) = (u32)g_draw_list_packet_a;
    *(u32 *)(g_dma_packet_cursor + 8) = 0;
    *(u32 *)(g_dma_packet_cursor + 0xC) = 0x50000003;
    g_dma_packet_cursor += 16;
}

/* Adds a small fixed graphics packet to the end of the draw list and moves the list pointer forward. */
void gfx_append_draw_list_packet_b(void)
{
    *(u32 *)g_dma_packet_cursor = 0x30000003;
    *(u32 *)(g_dma_packet_cursor + 4) = (u32)g_draw_list_packet_b;
    *(u32 *)(g_dma_packet_cursor + 8) = 0;
    *(u32 *)(g_dma_packet_cursor + 0xC) = 0x50000003;
    g_dma_packet_cursor += 16;
}

/* Adds a small fixed graphics packet to the end of the draw list and moves the list pointer forward. */
void gfx_append_draw_list_packet_c(void)
{
    *(u32 *)g_dma_packet_cursor = 0x30000003;
    *(u32 *)(g_dma_packet_cursor + 4) = (u32)g_draw_list_packet_c;
    *(u32 *)(g_dma_packet_cursor + 8) = 0;
    *(u32 *)(g_dma_packet_cursor + 0xC) = 0x50000003;
    g_dma_packet_cursor += 16;
}


typedef struct {
    u32 field00, field04;
    int field08;
    u8 gap0c[4];
} KeyOwnerTableEntry;

extern KeyOwnerTableEntry g_owner_key_table[32];

/* Stores a key, an owner and a value in the first free slot of the 32-entry key table. */
void KeyOwnerTableInsert(struct Moby *key, void *owner, int value)
{
    int i = 0;
    KeyOwnerTableEntry *slot;

    if (g_owner_key_table[0].field04 == 0) {
        g_owner_key_table[0].field00 = owner;
        g_owner_key_table[0].field04 = key;
        g_owner_key_table[0].field08 = value;
        return;
    }
loop:
    i++;
    if (i >= 32)
        return;
    if (g_owner_key_table[i].field04 != 0)
        goto loop;
    slot = &g_owner_key_table[i];
    slot->field04 = key;
    slot->field00 = owner;
    slot->field08 = value;
}
