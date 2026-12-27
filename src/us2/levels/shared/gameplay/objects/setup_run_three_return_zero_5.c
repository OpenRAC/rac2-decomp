#include "common.h"
#include "structs/menu.h"
#include "structs/pad.h"
#include "game/gameplay.h"
#include "game/ui.h"

extern void SetupGifPaging(int a);
extern void level_l00_call_module_handler_7(void);

/* Run the three measured setup calls with an explicit long zero, then return the defined integer zero. */
int setup_l00_run_three_return_zero_5_us2(void)
{
    SetupGifPaging(0);
    level_l00_call_module_handler_7();
    DoGifPaging();
    return 0;
}

extern int D_L00_001A904C_3 __attribute__((sda));
extern MenuSystem g_menu_system_l00;
extern int level_l00_call_module_handler_with_arg_5(int);
extern int list_menu_get_selected_record(int);

/* The same guarded callback update with its own setup call and pending-request reader. */
int input_l00_callback_send_request_2_us2(void)
{
    int result = 0;
    PadState *state = &g_pad_state;
    int flags = state->pressed_unmasked;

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
    else {
        level_l00_call_module_handler_with_arg_5(flags);
        if (((int)state->pressed_unmasked & 0x40) && D_L00_001A904C_3) {
            char *entry = (char *)list_menu_get_selected_record(D_L00_001A904C_3 + 0x3E760);
            struct { short unused; unsigned short id; int value; } request;

            request.id = *(unsigned short *)(entry + 8);
            request.value = *(int *)(entry + 0xC);
            menu_start_action((int)&request);
        }
    }
    return result;
}
