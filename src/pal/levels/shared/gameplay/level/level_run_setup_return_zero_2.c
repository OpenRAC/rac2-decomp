#include "common.h"
#include "game/gameplay.h"

extern void SetupGifPaging(int a);

/* Brackets a level module handler call with GIF paging setup and flush, then returns zero. */
int level_run_setup_return_zero_2_l00_pal(void)
{
    SetupGifPaging(0);
    ui_draw_quick_select_screen_l00();
    DoGifPaging();
    return 0;
}
