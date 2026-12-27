#include "common.h"
#include "game/gameplay.h"
#include "structs/pad.h"

extern int ui_update_popup_l00_us2(int);


/* Forwards the menu input flags to a level module handler and returns zero. */
int menu_toggle_option_draw_l00_us2(void) {
    ui_update_popup_l00_us2(g_pad_state.pressed_unmasked);
    return 0;
}


/* Same as the previous function: forwards the menu input flags to a level module handler. */
int menu_toggle_option_draw_2_l00_us2(void) {
    ui_update_popup_l00_us2(g_pad_state.pressed_unmasked);
    return 0;
}


extern void SetupGifPaging(long);
extern void level_call_module_handler_10_l00_us2(void);

/* Sets up GIF paging, runs one level module handler, finishes paging and returns zero. */
int level_run_setup_return_zero_9_l00_us2(void)
{
  SetupGifPaging(0);
  level_call_module_handler_10_l00_us2();
  DoGifPaging();
  return 0;
}
