#include "common.h"
#include "structs/ui_us2.h"
#include "game/ui.h"

extern UiState *D_L00_001A904C_2 __attribute__((sda));
extern int vibration_screen_update_l00(int, int);

/* Same bound-global dispatch as its neighbours, with its own base offset and handler. */
int ui_update_vibration_screen_l00_us2(int argument)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        return vibration_screen_update_l00(&ui->vibration_screen, argument);
    return 0;
}

void ui_draw_vibration_screen_l00_us2(void)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        vibration_screen_draw(&ui->vibration_screen);
}

extern int list_menu_update(int, int);

/* Same bound-global dispatch as its neighbours, with its own base offset and handler. */
int ui_update_list_menu_l00_us2(int argument)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        return list_menu_update(&ui->list_menu, argument);
    return 0;
}

void ui_draw_list_menu_l00_us2(void)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        list_menu_draw(&ui->list_menu);
}


/* Same bound-global dispatch as its neighbours, with its own base offset and handler. */
int ui_update_small_list_menu_l00_us2(int argument)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        return small_list_menu_set_selected(&ui->small_list_menu, argument);
    return 0;
}
