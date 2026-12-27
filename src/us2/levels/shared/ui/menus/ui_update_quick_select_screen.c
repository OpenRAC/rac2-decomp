#include "common.h"
#include "structs/ui_us2.h"

extern UiState *D_L00_001A904C_2 __attribute__((sda));
extern int radial_menu_update_us2(int, int);

/* Same bound-global dispatch as its neighbours, with its own base offset and handler. */
int ui_update_quick_select_screen_l00_us2(int argument)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        return radial_menu_update_us2(&ui->quick_select_screen, argument);
    return 0;
}
