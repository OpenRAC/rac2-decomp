#include "common.h"
#include "game/gameplay.h"

extern void SetupGifPaging(long);

/* Run the three measured setup calls with an explicit long zero, then return the defined integer zero. */
int level_run_setup_return_zero_l00_pal(void)
{
  SetupGifPaging(0);
  ui_draw_choice_list_l00();
  DoGifPaging();
  return 0;
}
