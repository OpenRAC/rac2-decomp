#include "common.h"
#include "structs/menu.h"
#include "structs/pad.h"

extern int g_menu_input_flags;
extern int resident_helpdesk_screen_update(int);

/* Menu input handler: confirm keeps the selection, back or cancel closes the menu, anything else goes to the page updater. */
int helpdesk_page_update_us2(void) {
    int result = 0;
    int flags = g_menu_input_flags;
    if (flags & PAD_TRIANGLE) {
        return menu_go_back();
    }
    if (flags & 0x900)
        result = 1;
    else
        resident_helpdesk_screen_update(flags);
    return result;
}
