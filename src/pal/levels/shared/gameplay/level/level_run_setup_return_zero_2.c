#include "common.h"
#include "game/gameplay.h"

extern void SetupGifPaging(int a);

/* Draws the quick select page of the menu. */
int quick_select_page_draw_l00_pal(void)
{
    SetupGifPaging(0);
    ui_draw_quick_select_screen_l00();
    DoGifPaging();
    return 0;
}
