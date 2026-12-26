#include "common.h"
#include "game/gameplay.h"
#include "structs/pad.h"

extern void SetupGifPaging(int a);
extern void level_l00_call_module_handler_6(void);

/* Run the three measured setup calls with an explicit long zero, then return the defined integer zero. */
int setup_l00_run_three_return_zero_6_us2(void)
{
    SetupGifPaging(0);
    level_l00_call_module_handler_6();
    DoGifPaging();
    return 0;
}

extern int module_l00_call_handler_with_arg_9(int a);

/* Runs an update step using the saved input state and returns zero. */
int input_l00_update_return_zero_3_us2(void)
{
    module_l00_call_handler_with_arg_9(g_pad_state.pressed_unmasked);
    return 0;
}
