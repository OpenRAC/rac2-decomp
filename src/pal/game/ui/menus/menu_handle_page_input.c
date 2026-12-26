#include "common.h"
#include "structs/menu.h"

extern MenuSystem g_menu_system;
extern int g_menu_input_flags;
extern int g_menu_input_flags;
extern int resident_controls_screen_update(int);

/* Handles input on a menu page: closes or refuses on cancel, otherwise passes the buttons on. */
int controls_page_update_pal(void) {
    int result = 0;
    int flags = g_menu_input_flags;
    if (flags & 0x10) {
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

/* Draws a menu page between the GIF paging calls. */
int controls_page_draw_pal(void)
{
    SetupGifPaging(0);
    resident_controls_screen_draw();
    DoGifPaging();
    return 0;
}

