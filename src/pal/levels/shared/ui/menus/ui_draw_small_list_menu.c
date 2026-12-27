#include "common.h"
#include "structs/ui_pal.h"

extern UiState *D_L00_001A904C_2 __attribute__((sda));

/* Draws the rows of the bound small list menu (PAL). */
void ui_draw_small_list_menu_l00_pal(void)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        small_list_menu_draw_rows(&ui->small_list_menu);
}
