#include "common.h"
#include "structs/ui_pal.h"

extern UiState *D_L00_001A904C_2 __attribute__((sda));
extern int list_menu_update_pal(char *, int);

/* ui_update_list_menu_l00_pal, the PAL copy of ui_update_list_menu_l00: the same C, where the base offset
 * 0x3E1D8 becomes 0x3E810 and list_menu_update becomes list_menu_update_pal. */
/* Passes the bound module (plus a PAL offset) and an argument to the list menu update; returns 0 when none is bound. */
int ui_update_list_menu_l00_pal(int argument)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        return list_menu_update_pal((char *)(&ui->list_menu), argument);
    return 0;
}

/* Draws the bound module's menu if it is active. */
void ui_draw_list_menu_l00_pal(void)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        list_menu_draw(&ui->list_menu);
}
