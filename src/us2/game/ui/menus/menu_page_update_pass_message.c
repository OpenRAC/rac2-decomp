#include "common.h"
#include "structs/menu.h"
#include "structs/pad.h"

extern PadState g_pad_state;
extern int resident_item_list_screen_update(int);

/* Handles button input for a menu page: reports cancel or accept, and otherwise passes the current message to the page handler. (USA v2.00) */
int item_help_page_update_us2(void)
{
    int flags = (int)g_pad_state.pressed_unmasked;
    int result = 0;
    if (flags & PAD_TRIANGLE) {
        return menu_go_back();
    }
    if (flags & 0x900)
        result = 1;
    else
        resident_item_list_screen_update((int)g_pad_state.held_unmasked);
    return result;
}
