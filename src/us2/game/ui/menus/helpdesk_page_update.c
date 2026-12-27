#include "common.h"
#include "structs/menu.h"
#include "structs/pad.h"
#include "game/ui.h"

/* Menu input handler: confirm keeps the selection, back or cancel closes the menu, anything else goes to the page updater. */
int helpdesk_page_update_us2(void) {
    int result = 0;
    int flags = g_pad_state.pressed_unmasked;
    if (flags & PAD_TRIANGLE) {
        return menu_go_back();
    }
    if (flags & 0x900)
        result = 1;
    else
        ui_update_helpdesk_screen(flags);
    return result;
}
