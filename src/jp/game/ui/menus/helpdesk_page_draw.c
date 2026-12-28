#include "common.h"
#include "structs/pad.h"
#include "structs/menu.h"
#include "game/gameplay.h"
#include "game/ui.h"

extern int ui_update_progressive_scan_screen_jp(int value);

extern int menu_process_request_jp(short, int, int *);

/* Handles button input for a menu page and, when the page handler says so, sends a menu request message. */
int progressive_scan_page_update_jp(void) {
    int result = 0;
    int flags = g_pad_state.pressed_unmasked;
    if (flags & 0x10) {
        return menu_go_back();
    }
    if (flags & 0x900)
        result = 1;
    else
    {
        int request;
        if (ui_update_progressive_scan_screen_jp(flags)) {
            request = 0;
            menu_process_request_jp(13, 0, &request);
        }
    }
    return result;
}
