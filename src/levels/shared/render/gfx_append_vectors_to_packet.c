#include "names.h"
/* func_L08_00389B68: variadic, built with -mastra-quad-saves and -frac2-narrow-saves-below.
   register_precision keeps $ra's save at 64 bits; the narrower save takes the lower slot.
   The packet pointer is reloaded at every store in retail: it is a struct member, and this
   cc1 lets a store through a pointer alias a global only when that global is not a plain
   scalar (alias.c, fixed_scalar_and_varying_struct_p), so no volatile is needed. */
#include "common.h"
typedef struct { u32 *cur; } PacketCursor;
extern PacketCursor g_vif_packet_cursor __attribute__((sda));
extern u32 *g_vif_packet_cursor_address MACRO_ADDR;
extern void mem_copy_aligned(void *, void *, int);
void gfx_append_vectors_to_packet(int count, ...) __attribute__((register_precision(ra, 64)));
/* Adds a block of vector values passed as arguments to the graphics packet and moves the packet write position on. */
void gfx_append_vectors_to_packet(int count, ...) {
    if (count) {
        g_vif_packet_cursor.cur[0] = (count + 1) | 0x10000000;
        g_vif_packet_cursor.cur[1] = 0;
        g_vif_packet_cursor.cur[2] = 0;
        g_vif_packet_cursor.cur[3] = (count + 1) | 0x50000000;
        g_vif_packet_cursor.cur[4] = count + 0x8000;
        g_vif_packet_cursor.cur[5] = 0x10000000;
        g_vif_packet_cursor.cur[6] = 14;
        g_vif_packet_cursor.cur[7] = 0;
        g_vif_packet_cursor_address = (u32 *)(g_vif_packet_cursor.cur + 8);
        mem_copy_aligned(g_vif_packet_cursor_address, (char *)__builtin_next_arg(count) - 0x38, count * 16);
        g_vif_packet_cursor.cur = (u32 *)((char *)g_vif_packet_cursor.cur + count * 16);
    }
}
