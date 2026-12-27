#include "common.h"
#include "structs/ui_pal.h"

extern UiState *D_L00_001A904C_2 __attribute__((sda));
extern int radial_menu_update_pal(int, int);

/* ui_update_quick_select_screen_l00_pal, the PAL copy of ui_update_quick_select_screen_l00: the same C, where 0x3A388 becomes 0x3A570
   and the callee is PAL's own radial_menu_update_pal. */
int ui_update_quick_select_screen_l00_pal(int argument)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        return radial_menu_update_pal(&ui->quick_select_screen, argument);
    return 0;
}

void ui_draw_quick_select_screen_l00_pal(void)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        quick_select_screen_draw(&ui->quick_select_screen);
}

extern UiState *D_L00_001A904C_7 __attribute__((sda));
extern void msg_box_init_short_pal(int a, int b, int c);

/* Reads a bound global word; when it is zero it returns its first argument, otherwise it calls a helper with that value plus a fixed base offset and both of its arguments. */
int ui_show_help_short_l00_pal(int fallback, int extra)
{
    UiState *ui = D_L00_001A904C_7;

    if (ui == 0) return fallback;
    msg_box_init_short_pal(&ui->hud, fallback, extra);
}
