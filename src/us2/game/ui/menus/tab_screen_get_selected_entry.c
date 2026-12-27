#include "common.h"
#include "structs/ui_us2.h"

/* Returns the address of the selected entry of the current tab (USA v2.00). */
s32 tab_screen_get_selected_entry_us2(UiTabScreen *self) {
    s32 tab;
    s32 table;
    s32 index;
    s32 base;

    tab = self->tab;
    if (tab == 0) {
        index = self->selected[0];
        table = ((s32)self->tab_rows[0]);
        return table + (index * 0x14);
    }
    if (tab != 1) {
        base = (s32)self + (tab * 4);
        return ((s32)self->tab_rows[2]) + ((*(s32 *)((s8 *)base + 0x1B8)) * 0x14);
    }
    table = ((s32)self->tab_rows[1]);
    return table + (self->selected[1] * 0x14);
    return ((s32)self->tab_rows[2]) + (self->selected[tab] * 0x14);
}
