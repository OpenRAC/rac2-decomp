#include "common.h"
#include "structs/pad.h"
#include "game/ui.h"

/* Draws a menu page using the current button state. */
int planets_map_update_us2(void) {
    ui_update_map_screen(g_pad_state.pressed_unmasked);
    return 0;
}
