#include "common.h"
#include "structs/ui_pal.h"

extern UiState *D_L00_001A904C_1 __attribute__((sda));
extern UiState *D_L00_001A904C_2 __attribute__((sda));
extern void item_list_screen_draw(int);
extern int tab_screen_update_pal(int, int);
extern int item_list_screen_update_pal(int, int);

/* ui_update_tab_screen_2_l00_pal, the PAL copy of ui_update_tab_screen_2_l00: the same C, where the field offset
 * becomes 0x3C210 and the callee is PAL's own. */
int ui_update_tab_screen_2_l00_pal(int argument)
{
    UiState *ui = D_L00_001A904C_1;

    if (ui != 0) {
        return tab_screen_update_pal(&ui->tab_screen, argument);
    }
    return 0;
}

/* Reads the object base from a shared global and, when it is non-zero, calls the handler at a
 * fixed byte offset in it. */
void ui_draw_item_list_screen_l00_pal(void)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        item_list_screen_draw(&ui->item_list_screen);
}

/* ui_update_item_list_screen_l00_pal, the PAL copy of ui_update_item_list_screen_l00: the same C, where the field offset
 * becomes 0x3C530 and the callee is PAL's own. */
int ui_update_item_list_screen_l00_pal(int argument)
{
    UiState *ui = D_L00_001A904C_1;

    if (ui != 0) {
        return item_list_screen_update_pal(&ui->item_list_screen, argument);
    }
    return 0;
}
