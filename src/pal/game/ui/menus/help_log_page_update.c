#include "common.h"
#include "structs/pad.h"
#include "game/ui.h"

/* Passes the menu input buttons on to the page handler. */
int help_log_page_update_pal(void) {
    ui_update_help_log_screen(g_pad_state.pressed_unmasked);
    return 0;
}
