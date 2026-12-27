#include "common.h"
#include "structs/menu.h"
#include "structs/pad.h"
#include "game/ui.h"

/* Handles button input for a menu page: reports cancel or accept, and otherwise passes the buttons to the page handler. (USA v2.00) */
int subtitles_page_update_us2(void) {
    int result = 0;
    int flags = g_pad_state.pressed_unmasked;
    if (flags & PAD_TRIANGLE) {
        return menu_go_back();
    }
    if (flags & 0x900)
        result = 1;
    else
        ui_update_subtitles_screen(flags);
    return result;
}
