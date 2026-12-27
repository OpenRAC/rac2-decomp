#include "common.h"
#include "game/gameplay.h"

extern void SetupGifPaging(long);
extern void ui_draw_camera_screen_l00_pal(void);

/* Brackets a level module handler call with GIF paging setup and flush, then returns zero. */
int level_paging_call_handler_17_l00_pal(void)
{
  SetupGifPaging(0);
  ui_draw_camera_screen_l00_pal();
  DoGifPaging();
  return 0;
}
