#include "common.h"
#include "game/gameplay.h"

extern void SetupGifPaging(int a);

/* Run the three measured setup calls with an explicit long zero, then return the defined integer zero. */
int setup_run_three_return_zero_5_l00_pal(void)
{
    SetupGifPaging(0);
    ui_draw_small_list_menu_l00();
    DoGifPaging();
    return 0;
}
