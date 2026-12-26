#include "include_asm.h"
#include "names.h"

extern int g_menu_input_flags;
extern int resident_map_screen_update_layout(int);

/* Draws a menu page using the current button state. */
int planets_map_update_us2(void) {
    resident_map_screen_update_layout(g_menu_input_flags);
    return 0;
}

