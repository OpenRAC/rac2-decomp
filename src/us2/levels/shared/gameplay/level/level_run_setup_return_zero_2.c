#include "common.h"
#include "game/gameplay.h"

extern void SetupGifPaging(int a);
extern void level_l00_call_module_handler_8(void);

/* Sets up GIF paging, runs one level module handler, finishes paging and returns zero. */
int level_l00_run_setup_return_zero_2_us2(void)
{
    SetupGifPaging(0);
    level_l00_call_module_handler_8();
    DoGifPaging();
    return 0;
}

