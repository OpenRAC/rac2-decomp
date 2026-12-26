#include "common.h"
#include "game/gameplay.h"

unsigned long long level_l00_run_setup_return_zero_long(void);
extern void SetupGifPaging(long);
extern void module_l00_call_handler_6(void);

/* Run the three measured setup calls with an explicit long zero, then return the defined integer zero. */
unsigned long long level_l00_run_setup_return_zero_long_pal(void)
{
  SetupGifPaging(0);
  module_l00_call_handler_6();
  DoGifPaging();
  return 0;
}
