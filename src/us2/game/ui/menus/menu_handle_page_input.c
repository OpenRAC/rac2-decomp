#include "common.h"
#include "structs/menu.h"
#include "structs/pad.h"

extern int g_menu_input_flags;
extern int g_menu_input_flags;
extern int resident_controls_screen_update(int);

/* Menu input handler: confirm keeps the selection, back or cancel closes the menu, anything else goes to the page helper. */
int controls_page_update_us2(void) {
    int result = 0;
    int flags = g_menu_input_flags;
    if (flags & PAD_TRIANGLE) {
        return menu_go_back();
    }
    if (flags & 0x900)
        result = 1;
    else
        resident_controls_screen_update(flags);
    return result;
}

extern void SetupGifPaging(long);
extern void DoGifPaging(void);
extern void resident_controls_screen_draw(void);
void SetupGifPaging(long);
void DoGifPaging(void);
extern void SetupGifPaging(long arg0);
extern void SetupGifPaging(long param_1);

/* Draws a menu page through the paging helper. */
int controls_page_draw_us2(void)
{
    SetupGifPaging(0);
    resident_controls_screen_draw();
    DoGifPaging();
    return 0;
}

