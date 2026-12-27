#include "common.h"
#include "game/gameplay.h"

extern void SetupGifPaging(int a);

/* Sets up GIF paging, runs one level module handler, finishes paging and returns zero. */
int level_run_setup_return_zero_3_l00_us2(void)
{
    SetupGifPaging(0);
    ui_draw_help_log_screen_l00();
    DoGifPaging();
    return 0;
}
