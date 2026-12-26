#include "common.h"
#include "globals/menu_active_entry.h"

extern MenuActiveEntry *g_menu_active_entries[] __attribute__((sda));

/* List the live entries: their ids (or display names), a mask of the kind-2 ones and their values. */
int menu_list_active_entries(int *ids, unsigned int *mask, int *values, int names)
{
    MenuActiveEntry *e = g_menu_active_entries[0];
    int n = 0;
    int all = 1;
    *ids = 0;
    if (mask) *mask = 0;
    if (values) *values = -1;
    if (e == 0) return 0;
    for (; e->unk_000 != 0; e++) {
        if (e->kind != 2 && !(e->flags & 2)) all = 0;
        if (e->flags & 2) continue;
        if (e->kind == 0) continue;
        if ((e->flags & 1) && e->kind == 2) continue;
        ids[n] = e->unk_000;
        if (names) ids[n] = e->kind == 2 ? 0x112D : e->names[e->index];
        if (mask && e->kind == 2) *mask |= 1 << n;
        if (values) {
            *values = e->base + e->index;
            values++;
        }
        n++;
    }
    if (mask && all) *mask |= 0x80000000;
    return n;
}
