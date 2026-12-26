#include "common.h"
#include "structs/menu.h"
#include "structs/pad.h"

extern int g_menu_input_flags;
extern void weapon_menu_sync_slots(void);
extern int resident_quick_select_screen_update(int);

/* Menu input handler: confirm keeps the current selection, back or cancel closes the menu, anything else is passed to the menu helper. */
int quick_select_page_update_us2(void) {
    int result = 0;
    int flags = g_menu_input_flags;
    if (flags & PAD_TRIANGLE) {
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
