#include "common.h"

/* Measured partial layouts; original type and game roles are unknown. */

extern u32 g_small_draw_packet_cursor;

extern u32 g_draw_buffer_packet_base;

/* Adds a draw-list entry that runs the small screen-buffer packet. */
void PutDrawBufferSmall(void)
{
    *(u32 *)g_small_draw_packet_cursor = 0x30000009;
    *(u32 *)(g_small_draw_packet_cursor + 4) =
        (g_draw_buffer_packet_base + 0xc0) & 0x0fffffff;
    *(u32 *)(g_small_draw_packet_cursor + 8) = 0;
    *(u32 *)(g_small_draw_packet_cursor + 0xC) = 0x50000009;
    g_small_draw_packet_cursor += 16;
}
