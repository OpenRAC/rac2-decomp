#include "common.h"
#include "game/gameplay.h"

extern void SetupGifPaging(long);

/* Draws the page with the choice list. */
int choice_list_page_draw_l00_pal(void)
{
  SetupGifPaging(0);
  ui_draw_choice_list_l00();
  DoGifPaging();
  return 0;
}
