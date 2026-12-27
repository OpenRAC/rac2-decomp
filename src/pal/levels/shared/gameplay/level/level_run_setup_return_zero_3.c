#include "common.h"
#include "game/gameplay.h"

extern void SetupGifPaging(int a);

/* Brackets a level module handler call with GIF paging setup and flush, then returns zero. */
int level_run_setup_return_zero_3_l00_pal(void)
{
    SetupGifPaging(0);
    ui_draw_help_log_screen_l00();
    DoGifPaging();
    return 0;
}
