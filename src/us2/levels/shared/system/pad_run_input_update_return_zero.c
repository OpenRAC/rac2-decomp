#include "common.h"
#include "structs/pad.h"
#include "game/gameplay.h"

/* Forwards the menu input flags to a level module handler and returns zero. */
int pad_run_input_update_return_zero_us2(void)
{
    ui_update_help_log_screen_l00(g_pad_state.pressed_unmasked);
    return 0;
}
