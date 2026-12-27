#include "common.h"
#include "structs/pad.h"
#include "game/ui.h"

/* Passes the pad button flags to the menu helper. */
int help_log_page_update_us2(void) {
    ui_update_help_log_screen(g_pad_state.pressed_unmasked);
    return 0;
}
