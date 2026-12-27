#include "common.h"
#include "structs/pad.h"
#include "structs/menu.h"
#include "game/gameplay.h"
#include "game/ui.h"

/* Handles input on a menu page: closes or refuses on cancel, otherwise passes the buttons on. */
int controls_page_update_pal(void) {
    int result = 0;
    int flags = g_pad_state.pressed_unmasked;
    if (flags & 0x10) {
        return menu_go_back();
    }
    if (flags & 0x900)
        result = 1;
    else
        ui_update_controls_screen(flags);
    return result;
}

extern void SetupGifPaging(long);
void SetupGifPaging(long);
void DoGifPaging(void);
extern void SetupGifPaging(long arg0);
extern void SetupGifPaging(long param_1);

/* Draws a menu page between the GIF paging calls. */
int controls_page_draw_pal(void)
{
    SetupGifPaging(0);
    ui_draw_controls_screen();
    DoGifPaging();
    return 0;
}
