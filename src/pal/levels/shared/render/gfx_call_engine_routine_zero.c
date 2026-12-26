#include "common.h"

extern void menu_draw_pause_panels(s64);

/* calls the measured callee with zero */
void gfx_call_engine_routine_zero_pal(void) {
 menu_draw_pause_panels(0);
}

