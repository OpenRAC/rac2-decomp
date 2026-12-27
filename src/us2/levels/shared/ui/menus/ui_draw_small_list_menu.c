#include "common.h"
#include "structs/ui_us2.h"

extern UiState *D_L00_001A904C_2 __attribute__((sda));

void ui_draw_small_list_menu_l00_us2(void)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        small_list_menu_draw_rows(&ui->small_list_menu);
}
