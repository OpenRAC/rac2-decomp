#include "common.h"

#include "structs/ui_us2.h"
extern s8 g_tab_screen_values[];

/* Returns the value of the selected entry of the current tab (USA v2.00). */
s32 tab_screen_get_selected_value_us2(UiTabScreen *self) {
    s32 tab;
    s32 result;
    s32 base;

    tab = self->tab;
    base = (s32)self + (tab * 4);
    result = *(s32 *)(((s32)g_tab_screen_values) + (s32) (((*(s32 *)((s8 *)base + 0x1B8)) * 4) + (tab << 5)));
    if ((tab == 2) && (*(u8 *)0x1A7A12 == 0)) {
        result = (self->selected[2] >= 3) ? 0 : result;
    }
    return result;
}
