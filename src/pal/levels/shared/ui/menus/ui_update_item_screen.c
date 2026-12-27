#include "common.h"
#include "structs/ui_pal.h"

extern UiState *D_L00_001A904C_1 __attribute__((sda));
extern UiState *D_L00_001A904C_2 __attribute__((sda));
extern int item_screen_update_pal(int, int);
extern void tab_screen_draw(int);

/* ui_update_item_screen_l00_pal, the PAL copy of ui_update_item_screen_l00: the same C, where the offset becomes 0x3A0B0 and the handler item_screen_update_pal. */
int ui_update_item_screen_l00_pal(int argument)
{
    UiState *ui = D_L00_001A904C_1;

    if (ui != 0) {
        return item_screen_update_pal(&ui->item_screen, argument);
    }
    return 0;
}

/* Reads the object base from a shared global and, when it is non-zero, calls the handler at a
 * fixed byte offset in it. */
void ui_draw_tab_screen_l00_pal(void)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        tab_screen_draw(&ui->tab_screen);
}
