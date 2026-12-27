#include "common.h"
#include "game/gameplay.h"

extern void SetupGifPaging(int a);

/* Draws the help log page of the menu. */
int help_log_page_draw_l00_pal(void)
{
    SetupGifPaging(0);
    ui_draw_help_log_screen_l00();
    DoGifPaging();
    return 0;
}
