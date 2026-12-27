#include "common.h"
#include "structs/ui_pal.h"

extern UiState *D_L00_001A904C_2 __attribute__((sda));

/* Draws the bound module's menu with button prompts (PAL). */
void level_menu_draw_with_prompts_l00_pal(void)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        popup_draw(&ui->popup);
}

extern int popup_update_position(int, int);

/* Same bound-global dispatch as its neighbours, with its own base offset and handler. */
int ui_update_popup_l00_pal(int argument)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        return popup_update_position(&ui->popup, argument);
    return 0;
}
