#include "common.h"
#include "structs/ui_pal.h"

extern UiState *g_ui_l00 __attribute__((sda));

/* Draws the rows of the bound small list menu (PAL). */
void ui_draw_small_list_menu_l00_pal(void)
{
    UiState *ui = g_ui_l00;

    if (ui != 0)
        small_list_menu_draw_rows(&ui->small_list_menu);
}
