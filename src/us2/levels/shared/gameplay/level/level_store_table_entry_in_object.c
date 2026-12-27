#include "common.h"
#include "game/gameplay.h"
#include "game/ui.h"

extern int D_L00_001A904C_3 __attribute__((sda));

/* When the global is set, derives a pointer from it plus a fixed offset, runs it through a callee and stores the result into a field of the argument. */
int level_store_table_entry_in_object_l00_us2(int *obj)
{
    if (D_L00_001A904C_3 != 0)
        obj[13] = item_screen_get_selected_text(D_L00_001A904C_3 + 0x3A000);
    return 0;
}

extern void SetupGifPaging(long);

/* Run the three measured setup calls with an explicit long zero, then return the defined integer zero. */
long long level_run_setup_return_zero_long_2_l00_us2(void)
{
    SetupGifPaging(0LL);
    ui_draw_item_screen_l00();
    DoGifPaging();
    return 0LL;
}
