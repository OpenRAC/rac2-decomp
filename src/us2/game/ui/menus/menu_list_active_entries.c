#include "common.h"
#include "globals/menu_active_entry.h"

extern MenuActiveEntry *g_menu_active_entries[] __attribute__((sda));

/* List the live entries: their ids (or display names), a mask of the kind-2 ones and their values. */
int menu_list_active_entries_us2(int *ids, unsigned int *mask, int *values, int names)
{
    MenuActiveEntry *entry = g_menu_active_entries[0];
    int count = 0;
    int all = 1;
    *ids = 0;
    if (mask) *mask = 0;
    if (values) *values = -1;
    if (entry == 0) return 0;
    for (; entry->unk_000 != 0; entry++) {
        if (entry->kind != 2 && !(entry->flags & 2)) all = 0;
        if (entry->flags & 2) continue;
        if (entry->kind == 0) continue;
        if ((entry->flags & 1) && entry->kind == 2) continue;
        ids[count] = entry->unk_000;
        if (names) ids[count] = entry->kind == 2 ? 0x31B9 : entry->names[entry->index];
        if (mask && entry->kind == 2) *mask |= 1 << count;
        if (values) {
            *values = entry->base + entry->index;
            values++;
        }
        count++;
    }
    if (mask && all) *mask |= 0x80000000;
    return count;
}
