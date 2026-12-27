#include "common.h"
#include "game/gameplay.h"
#include "game/ui.h"

extern int D_L00_001A904C_3 __attribute__((sda));

/* Shows the text of the chosen item in the widget. */
int widget_show_selected_item_l00_us2(int *obj)
{
    if (D_L00_001A904C_3 != 0)
        obj[13] = item_screen_get_selected_text(D_L00_001A904C_3 + 0x3A000);
    return 0;
}

extern void SetupGifPaging(long);

/* Draws the items page of the menu. */
long long items_page_draw_l00_us2(void)
{
    SetupGifPaging(0LL);
    ui_draw_item_screen_l00();
    DoGifPaging();
    return 0LL;
}
