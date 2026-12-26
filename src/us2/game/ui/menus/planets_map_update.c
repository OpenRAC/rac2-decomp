#include "common.h"
#include "structs/pad.h"

extern int resident_map_screen_update_layout(int);

/* Draws a menu page using the current button state. */
int planets_map_update_us2(void) {
    resident_map_screen_update_layout(g_pad_state.pressed_unmasked);
    return 0;
}
