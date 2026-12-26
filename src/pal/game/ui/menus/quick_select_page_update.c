#include "common.h"
#include "structs/pad.h"
#include "structs/menu.h"

extern MenuSystem g_menu_system;
extern void weapon_menu_sync_slots(void);
extern int resident_quick_select_screen_update(int);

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
        resident_quick_select_screen_update(flags);
    }
    return result;
}
