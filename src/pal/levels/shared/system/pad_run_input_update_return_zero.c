#include "common.h"
#include "structs/pad.h"
#include "game/gameplay.h"

/* Passes the menu input flags to a level module handler and returns zero. */
int pad_run_input_update_return_zero_pal(void)
{
    ui_update_help_log_screen_l00(g_pad_state.pressed_unmasked);
    return 0;
}
