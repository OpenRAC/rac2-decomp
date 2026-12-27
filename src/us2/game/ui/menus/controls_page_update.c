#include "common.h"
#include "structs/menu.h"
#include "structs/pad.h"
#include "game/gameplay.h"
#include "game/ui.h"

/* Menu input handler: confirm keeps the selection, back or cancel closes the menu, anything else goes to the page helper. */
int controls_page_update_us2(void) {
    int result = 0;
    int flags = g_pad_state.pressed_unmasked;
    if (flags & PAD_TRIANGLE) {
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

/* Draws a menu page through the paging helper. */
int controls_page_draw_us2(void)
{
    SetupGifPaging(0);
    ui_draw_controls_screen();
    DoGifPaging();
    return 0;
}
