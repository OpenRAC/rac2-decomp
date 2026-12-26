#include "include_asm.h"
#include "common.h"
#include "structs/ui_us2.h"

/* Returns the address of the selected entry of the current tab (USA v2.00). */
s32 tab_screen_get_selected_entry_us2(UiTabScreen *menu) {
    s32 tab;
    s32 table;
    s32 index;
    s32 tab_base;

    tab = (menu->tab);
    if (tab == 0) {
        goto block_2;
    }
    goto block_5;
block_2:
    index = (menu->selected[0]);
    table = ((s32)menu->tab_rows[0]);
block_4:
    return table + (index * 0x14);
block_5:
    if (tab != 1) {
        tab_base = (s32)menu + (tab * 4);
        return ((s32)menu->tab_rows[2]) + ((*(s32 *)((s8 *)(tab_base) + (0x1B8))) * 0x14);
    }
    table = ((s32)menu->tab_rows[1]);
    return table + (((menu->selected[1])) * 0x14);
block_7:
    return ((s32)menu->tab_rows[2]) + ((menu->selected[tab]) * 0x14);
}
