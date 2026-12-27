#include "common.h"
#include "structs/pad.h"
#include "structs/menu.h"
#include "game/weapons.h"
#include "game/ui.h"

/* Handles menu input: back selects the fallback entry, accept returns 1 (PAL). */
int quick_select_page_update_pal(void) {
    int result = 0;
    int flags = g_pad_state.pressed_unmasked;
    if (flags & 0x10) {
        weapon_menu_sync_slots();
        result = menu_go_back();
    } else if (flags & 0x900) {
        weapon_menu_sync_slots();
        result = 1;
    } else {
        ui_update_quick_select_screen(flags);
    }
    return result;
}
