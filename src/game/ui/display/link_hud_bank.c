#include "common.h"
/* Carried from rac3-decomp (src/frontbin/38DED0.c, func_00392FD0): the same instructions.
   Gives group N of the table at g_hud_group_size_table its size (rounded up to 16) once: the
   entries of the group in both entry lists (g_hud_group_entries_b, g_hud_group_entries_a) lose their top bit and
   move up by it. hud_unlink_bank_group undoes it. */


typedef struct {
    u8 p0[0x14];
    s32 ends_b[8];
    s32 ends_a[16];
    s32 bank_sizes[1];
} GroupTable;

typedef struct {
    u32 w;
    u32 x;
} GroupEntry;

extern GroupTable *g_hud_group_size_table[];
extern GroupEntry *g_hud_group_entries_a[];
extern GroupEntry *g_hud_group_entries_b[];

/* Gives HUD bank `group` its size, rounded up to 16, if it has none yet: the bank's entries in
   both entry lists lose their top bit and move up by that size. */
void LinkHudBank(s32 group, s32 size) {
    s32 start;
    s32 index;
    s32 end;
    if (g_hud_group_size_table[0]->bank_sizes[group] == 0) {
        size = (size + 0xF) & 0xFFFFFFF0;
        g_hud_group_size_table[0]->bank_sizes[group] = size;
        start = (group != 0) ? g_hud_group_size_table[0]->ends_b[group - 1] : 0;
        end = g_hud_group_size_table[0]->ends_b[group];
        for (index = start; index < end; index++) {
            g_hud_group_entries_b[0][index].w &= 0x7FFFFFFF;
            g_hud_group_entries_b[0][index].w += size;
        }
        start = (group != 0) ? g_hud_group_size_table[0]->ends_a[group - 1] : 0;
        end = g_hud_group_size_table[0]->ends_a[group];
        for (index = start; index < end; index++) {
            g_hud_group_entries_a[0][index].w &= 0x7FFFFFFF;
            g_hud_group_entries_a[0][index].w += size;
        }
    }
}
