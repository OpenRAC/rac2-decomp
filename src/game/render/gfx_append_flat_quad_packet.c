#include "common.h"
#include "structs/gs_packet.h"
#include "structs/vector.h"

/* Manual retail reconstruction, 2026-10-24. */
/* Two signed 32-bit register words and four complete 64-bit coordinates.
 * Scope refs: boot001B22A8 cursor and boot001AC880 actual16-byte descriptor.
 * The source writes coordinates in the measured0,2,1,3 order, no omitted quad.
 */
/* The real stream cursor has multiple observed pointer/address views.
 * Layout reference: Lombyte GPL-3.0, pin c41bf1c324eecae8006bf82808ad19ed42ee5eb9,
 * include/rnc/rendering/dma_tag.h. Local changes: canonical scoped binding,
 * ordinary C fields, no assembler name/alias/SDA wrapper or SDK dependency.
 */
typedef union { DmaTag *tag; int *words; u8 *bytes; int address; } PacketCursor;
extern PacketCursor g_dma_packet_cursor;
extern VecQuad g_packet_second_quadword;
/* Adds a plain colour quad with four corners to the draw list. */
void gfx_append_flat_quad_packet(const s64 *vertices, const int *registers)
{
    int *tag;
    u64 *packet;
    g_dma_packet_cursor.words[0] = DMA_CNT(5);
    g_dma_packet_cursor.words[1] = 0;
    g_dma_packet_cursor.words[2] = 0;
    g_dma_packet_cursor.words[3] = VIF_DIRECT(5);
    tag = g_dma_packet_cursor.words;
    g_dma_packet_cursor.words = tag + 4;
    *(VecQuad *)(tag + 4) = g_packet_second_quadword;
    packet = (u64 *)(tag + 8);
    g_dma_packet_cursor.words = tag + 8;
    packet[0] = 0x4C;
    packet[1] = (s64)registers[0];
    packet[2] = vertices[0];
    packet[3] = vertices[2];
    packet[4] = (s64)registers[1];
    packet[5] = vertices[1];
    packet[6] = vertices[3];
    packet[7] = 0;
    g_dma_packet_cursor.words += 16;
}
