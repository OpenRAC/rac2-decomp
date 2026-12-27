#include "common.h"
#include "structs/ui_pal.h"

extern UiState *D_L00_001A904C_2 __attribute__((sda));
extern int small_list_menu_set_selected_pal(int, int);

/* Sets the list menu selection of the bound module (PAL offsets); returns 0 when none is bound. */
int ui_update_small_list_menu_l00_pal(int argument)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        return small_list_menu_set_selected_pal(&ui->small_list_menu, argument);
    return 0;
}
