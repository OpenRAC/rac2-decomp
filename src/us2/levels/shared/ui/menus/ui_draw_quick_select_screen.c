#include "common.h"
#include "structs/ui_us2.h"

extern UiState *D_L00_001A904C_2 __attribute__((sda));

void ui_draw_quick_select_screen_l00_us2(void)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        quick_select_screen_draw(&ui->quick_select_screen);
}

extern UiState *D_L00_001A904C_7 __attribute__((sda));
extern int func_003387A0_1(int a, int b, int c);

/* Reads a bound global word; when it is zero it returns its first argument, otherwise it calls a helper with that value plus a fixed base offset and both of its arguments. */
int ui_show_help_short_l00_us2(int fallback, int extra)
{
    UiState *ui = D_L00_001A904C_7;

    if (ui == 0) return fallback;
    return func_003387A0_1(&ui->hud, fallback, extra);
}
