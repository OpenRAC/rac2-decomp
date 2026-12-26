#include "common.h"
#include "game/gameplay.h"

extern void SetupGifPaging(long);
extern void module_l00_call_handler_4(void);

/* Run the three measured setup calls with an explicit long zero, then return the defined integer zero. */
int level_l00_run_setup_return_zero_pal(void)
{
  SetupGifPaging(0);
  module_l00_call_handler_4();
  DoGifPaging();
  return 0;
}
