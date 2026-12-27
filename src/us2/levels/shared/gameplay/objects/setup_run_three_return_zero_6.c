#include "common.h"
#include "game/gameplay.h"
#include "structs/pad.h"

extern void SetupGifPaging(int a);

/* Run the three measured setup calls with an explicit long zero, then return the defined integer zero. */
int setup_run_three_return_zero_6_l00_us2(void)
{
    SetupGifPaging(0);
    ui_draw_list_menu_l00();
    DoGifPaging();
    return 0;
}

/* Runs an update step using the saved input state and returns zero. */
int input_update_return_zero_3_l00_us2(void)
{
    ui_update_map_screen_l00(g_pad_state.pressed_unmasked);
    return 0;
}
