typedef unsigned int u32;
#include "include_asm.h"
#include "names.h"

/* Measured partial layouts; original type and game roles are unknown. */

extern u32 g_small_draw_packet_cursor;

extern u32 g_draw_buffer_packet_base;

/* Adds a draw-list entry that runs the small screen-buffer packet. */
void PutDrawBufferSmall(void)
{
    *(u32 *)(g_small_draw_packet_cursor + 0) = 0x30000009u;
    *(u32 *)(g_small_draw_packet_cursor + 4) =
        (g_draw_buffer_packet_base + 0xc0u) & 0x0fffffffu;
    *(u32 *)(g_small_draw_packet_cursor + 8) = 0;
    *(u32 *)(g_small_draw_packet_cursor + 0xC) = 0x50000009u;
    g_small_draw_packet_cursor += 16;
}

/* func_00285030 is defined in 00285030-sprite-g8.c. */
