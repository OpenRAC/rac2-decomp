#include "common.h"
#include "structs/menu.h"
#include "game/gameplay.h"
#include "structs/pad.h"

extern MenuSystem g_menu_system_l00;
extern int level_l00_call_module_handler_with_arg_4(int);

/* Guarded callback update: with the pending-input bit set, refreshes the value from its source and reports it (or the fallback's -1), otherwise reports a configured input or runs the setup call. */
int pad_l00_update_input_callback_4_us2(void)
{
    int result = 0;
    int flags = g_pad_state.pressed_unmasked;
    if (flags & 0x10) {
        int value = *(int *)((char *)g_menu_system_l00.current + 0xE0);
        if (value != 0)
            *(int *)&g_menu_system_l00.next = value;
        else if (g_menu_system_l00.close_locked == 0) {
            value = -1;
            goto return_value;
        }
        value = 0;
return_value:
        return value;
    }
    if (flags & 0x900)
        result = 1;
    else
        level_l00_call_module_handler_with_arg_4(flags);
    return result;
}

extern void SetupGifPaging(int a);
extern void level_l00_call_module_handler_5(void);

/* Run the three measured setup calls with an explicit long zero, then return the defined integer zero. */
int level_l00_run_setup_return_zero_6_us2(void)
{
    SetupGifPaging(0);
    level_l00_call_module_handler_5();
    DoGifPaging();
    return 0;
}
