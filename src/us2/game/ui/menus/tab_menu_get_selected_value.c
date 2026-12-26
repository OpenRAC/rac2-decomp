#include "include_asm.h"

#include "common.h"
#include "structs/ui_us2.h"
extern s8 g_tab_screen_values[];

/* Returns the value of the selected entry of the current tab (USA v2.00). */
s32 tab_screen_get_selected_value_us2(UiTabScreen *menu) {
    s32 tab;
    s32 value;
    s32 tab_base;

    tab = (menu->tab);
    tab_base = (s32)menu + (tab * 4);
    value = *(s32 *)(((s32)g_tab_screen_values) + (s32) (((*(s32 *)((s8 *)(tab_base) + (0x1B8))) * 4) + (tab << 5)));
    if ((tab == 2) && (*(u8 *)0x1A7A12 == 0)) {
        value = ((menu->selected[2]) >= 3) ? 0 : value;
    }
    return value;
}
