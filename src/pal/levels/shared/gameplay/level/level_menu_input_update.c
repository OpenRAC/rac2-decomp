#include "common.h"
#include "structs/menu.h"
#include "structs/pad.h"
#include "game/gameplay.h"

extern int ui_update_progressive_scan_screen_l00_pal(int);

/* Handles menu input: reports the pause-menu value when the pending bit is set, otherwise reports 1 for a confirm or cancel button, or passes the flags on to a level module handler. */
int level_menu_input_update_l00_pal(void) {
    int result = 0;
    int flags = g_pad_state.pressed_unmasked;
    if (flags & PAD_TRIANGLE) {
        return menu_go_back();
    }
    if (flags & 0x900)
        result = 1;
    else
        ui_update_progressive_scan_screen_l00_pal(flags);
    return result;
}

extern void SetupGifPaging(long);
extern void ui_draw_progressive_scan_screen_l00_pal(void);

/* Brackets a level module handler call with GIF paging setup and flush, then returns zero. */
int level_paging_call_handler_l00_pal(void)
{
  SetupGifPaging(0);
  ui_draw_progressive_scan_screen_l00_pal();
  DoGifPaging();
  return 0;
}
