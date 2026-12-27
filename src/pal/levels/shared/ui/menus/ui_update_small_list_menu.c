#include "common.h"
#include "structs/ui_pal.h"

extern UiState *g_ui_l00 __attribute__((sda));
extern int small_list_menu_set_selected_pal(int, int);

/* Sets the list menu selection of the bound module (PAL offsets); returns 0 when none is bound. */
int ui_update_small_list_menu_l00_pal(int argument)
{
    UiState *ui = g_ui_l00;

    if (ui != 0)
        return small_list_menu_set_selected_pal(&ui->small_list_menu, argument);
    return 0;
}
