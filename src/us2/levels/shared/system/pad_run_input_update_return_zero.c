#include "common.h"
#include "structs/pad.h"

extern int module_l00_call_handler_with_arg_15(int a);

/* Forwards the menu input flags to a level module handler and returns zero. */
int pad_run_input_update_return_zero_us2(void)
{
    module_l00_call_handler_with_arg_15(g_pad_state.pressed_unmasked);
    return 0;
}
