#include "common.h"
#include "structs/ui_us2.h"
#include "game/ui.h"

extern UiState *D_L00_001A904C_2 __attribute__((sda));

/* Same bound-global dispatch as its neighbours, with its own base offset and handler. */
int ui_update_list_page_l00_us2(int argument)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        return list_page_update(&ui->list_page, argument);
    return 0;
}

/* Calls the list page draw handler in the loaded module, if a module is loaded. */
void ui_draw_list_page_l00_us2(void)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        list_page_draw(&ui->list_page);
}
