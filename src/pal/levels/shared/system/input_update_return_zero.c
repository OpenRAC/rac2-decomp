#include "common.h"
#include "game/gameplay.h"
#include "structs/pad.h"

/* Passes the menu input flags to a level module handler and returns zero. */
int input_update_return_zero_l00_pal(void)
{
    ui_update_popup_l00(g_pad_state.pressed_unmasked);
    return 0;
}

extern void SetupGifPaging(long);
extern void level_menu_draw_with_prompts_l00_pal(void);

/* Brackets a level module handler call with GIF paging setup and flush, then returns zero. */
int level_paging_call_handler_2_l00_pal(void)
{
  SetupGifPaging(0);
  level_menu_draw_with_prompts_l00_pal();
  DoGifPaging();
  return 0;
}
