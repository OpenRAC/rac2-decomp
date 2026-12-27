#include "common.h"
#include "structs/ui_us2.h"

extern UiState *D_L00_001A904C_2 __attribute__((sda));
extern void tab_screen_draw(int);

/* Reads the object base from a shared global and, when it is non-zero, calls the handler at a
 * fixed byte offset in it. */
void ui_draw_tab_screen_l00_us2(void)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        tab_screen_draw(&ui->tab_screen);
}

extern UiState *D_L00_001A904C_1 __attribute__((sda));
extern int tab_screen_update(int a, int b);

/* Reads a bound global word; when it is non-zero it calls a helper with that value plus a fixed base offset as the first argument and the function's own argument as the second, otherwise returns 0. */
int ui_update_tab_screen_l00_us2(int argument)
{
    UiState *ui = D_L00_001A904C_1;

    if (ui != 0) {
        return tab_screen_update(&ui->tab_screen, argument);
    }
    return 0;
}

/* Reads the object base from a shared global and, when it is non-zero, calls the handler at a
 * fixed byte offset in it. */
void ui_draw_tab_screen_2_l00_us2(void)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        tab_screen_draw(&ui->tab_screen);
}

/* Reads a bound global word; when it is non-zero it calls a helper with that value plus a fixed base offset as the first argument and the function's own argument as the second, otherwise returns 0. */
int ui_update_tab_screen_2_l00_us2(int argument)
{
    UiState *ui = D_L00_001A904C_1;

    if (ui != 0) {
        return tab_screen_update(&ui->tab_screen, argument);
    }
    return 0;
}
