#include "common.h"
#include "structs/menu.h"
#include "game/gameplay.h"
#include "structs/pad.h"

extern MenuSystem g_menu_system_l00;

/* Guarded callback update: with the pending-input bit set, refreshes the value from its source and reports it (or the fallback's -1), otherwise reports a configured input or runs the setup call. */
int pad_update_input_callback_4_l00_us2(void)
{
    int result = 0;
    int pressed = g_pad_state.pressed_unmasked;

    if (pressed & PAD_TRIANGLE) {
        MenuPage *back = g_menu_system_l00.current->back;
        int close;

        if (back != 0) {
            g_menu_system_l00.next = back;
        } else if (g_menu_system_l00.close_locked == 0) {
            close = -1;
            goto return_value;
        }
        close = 0;
return_value:
        return close;
    }
    if (pressed & 0x900)
        result = 1;
    else
        ui_update_vibration_screen_l00(pressed);
    return result;
}

extern void SetupGifPaging(int a);

/* Run the three measured setup calls with an explicit long zero, then return the defined integer zero. */
int level_run_setup_return_zero_6_l00_us2(void)
{
    SetupGifPaging(0);
    ui_draw_vibration_screen_l00();
    DoGifPaging();
    return 0;
}
