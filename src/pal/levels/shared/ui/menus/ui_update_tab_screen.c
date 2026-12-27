#include "common.h"
#include "structs/ui_pal.h"

extern UiState *D_L00_001A904C_1 __attribute__((sda));
extern int tab_screen_update(int a, int b);

/* Reads a bound global word; when it is non-zero it calls a helper with that value plus a fixed base offset as the first argument and the function's own argument as the second, otherwise returns 0. */
int ui_update_tab_screen_l00_pal(int argument)
{
    UiState *ui = D_L00_001A904C_1;

    if (ui != 0) {
        return tab_screen_update(&ui->tab_screen, argument);
    }
    return 0;
}
