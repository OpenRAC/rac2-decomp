#include "common.h"
#include "game/gameplay.h"

extern void SetupGifPaging(int a);
extern void level_l00_call_module_handler_8(void);

/* Brackets a level module handler call with GIF paging setup and flush, then returns zero. */
int level_l00_run_setup_return_zero_2_pal(void)
{
    SetupGifPaging(0);
    level_l00_call_module_handler_8();
    DoGifPaging();
    return 0;
}

