#include "common.h"
#include "structs/ui_us2.h"

extern UiState *D_L00_001A904C_2 __attribute__((sda));

/* Calls the menu draw handler (with prompts) in the loaded module, if a module is loaded. */
void level_call_module_handler_10_l00_us2(void)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        popup_draw(&ui->popup);
}

extern int popup_update_position(int, int);

/* Same bound-global dispatch as its neighbours, with its own base offset and handler. */
int ui_update_popup_l00_us2(int argument)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        return popup_update_position(&ui->popup, argument);
    return 0;
}
