#include "names.h"
/* Carried from rac3-decomp (src/levels/shared/L01_0041C4A0.c, func_L01_0041C4A0): the
   same instructions. Undoes func_0028AE88 for group N: its entries in both lists move
   down by the group's size and get their top bit back, and the size is cleared. Group 0
   also clears the halfword at +4 of every entry of the second list. */

#include "common.h"

typedef struct {
    u8 pad[0x14];
    int ends_b[8];
    int ends_a[16];
    int bank_sizes[8];
} GroupTable;

extern int g_hud_group_size_table[];
extern int g_hud_group_entries_a[];
extern int g_hud_group_entries_b[];

/* Undoes LinkHudBank for `group`: its entries in both lists move down by the bank's size and get
   their top bit back, and the size is cleared. For group 0 it also clears the halfword at +4 of
   each of that group's entries in g_hud_group_entries_a. */
void hud_unlink_bank_group(int group) {
    int group_size = ((GroupTable *)g_hud_group_size_table[0])->bank_sizes[group];
    int i;
    int end;
    int start;
    int entry;

    if (group == 0) {
        for (entry = 0; entry < ((GroupTable *)g_hud_group_size_table[0])->ends_a[0]; entry++) {
            *(s16 *)(entry * 8 + g_hud_group_entries_a[0] + 4) = 0;
        }
    }
    start = group != 0 ? ((GroupTable *)g_hud_group_size_table[0])->ends_b[group - 1] : 0;
    end = ((GroupTable *)g_hud_group_size_table[0])->ends_b[group];
    for (i = start; i < end; i++) {
        *(int *)(i * 8 + g_hud_group_entries_b[0]) -= group_size;
        *(int *)(i * 8 + g_hud_group_entries_b[0]) |= 0x80000000;
    }
    start = group != 0 ? ((GroupTable *)g_hud_group_size_table[0])->ends_a[group - 1] : 0;
    end = ((GroupTable *)g_hud_group_size_table[0])->ends_a[group];
    for (i = start; i < end; i++) {
        *(int *)(i * 8 + g_hud_group_entries_a[0]) -= group_size;
        *(int *)(i * 8 + g_hud_group_entries_a[0]) |= 0x80000000;
    }
    ((GroupTable *)g_hud_group_size_table[0])->bank_sizes[group] = 0;
}
