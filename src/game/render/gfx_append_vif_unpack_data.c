#include "common.h"
#include "game/math.h"

/* A -G0 unit of its own: retail loads g_dma_packet_cursor absolutely (lui/lw) everywhere except the
   store in the call's delay slot, which the assembler turns into the one-instruction $gp form
   for a bare small-data symbol. gfx_wait_for_dma_status_bits.c is -G8 and would load it through $gp too. */
extern unsigned char *g_dma_packet_cursor __attribute__((sda));

/* FastMemCopy is a quadword copy: (destination, source, byte count). */

/* Appends a four-word packet header to the buffer at g_dma_packet_cursor (a tag with the quadword count,
   a zero word, a fixed word, and a word built from a0 and the count), then copies count
   quadwords from source behind it and advances the buffer. */
void gfx_append_vif_unpack_data(unsigned int unpackAddress, void *source, unsigned int count)
{
    *(unsigned int *)(g_dma_packet_cursor + 0) = 0x10000000u | count;
    *(unsigned int *)(g_dma_packet_cursor + 4) = 0;
    *(unsigned int *)(g_dma_packet_cursor + 8) = 0x01000404u;
    *(unsigned int *)(g_dma_packet_cursor + 0xC) = unpackAddress | (count << 16) | 0x6C000000u;
    g_dma_packet_cursor += 16;
    FastMemCopy(g_dma_packet_cursor, source, count << 4);
    g_dma_packet_cursor += count << 4;
}
