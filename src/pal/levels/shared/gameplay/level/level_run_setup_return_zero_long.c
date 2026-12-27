#include "common.h"
#include "game/gameplay.h"

unsigned long long level_run_setup_return_zero_long_l00(void);
extern void SetupGifPaging(long);

/* Run the three measured setup calls with an explicit long zero, then return the defined integer zero. */
unsigned long long level_run_setup_return_zero_long_l00_pal(void)
{
  SetupGifPaging(0);
  ui_draw_gadget_screen_l00();
  DoGifPaging();
  return 0;
}
