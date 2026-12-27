#include "common.h"
#include "structs/ui_pal.h"

extern UiState *D_L00_001A904C_2 __attribute__((sda));
extern void tab_screen_draw(int);

/* Reads the object base from a shared global and, when it is non-zero, calls the handler at a
 * fixed byte offset in it. */
void ui_draw_tab_screen_2_l00_pal(void)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        tab_screen_draw(&ui->tab_screen);
}
