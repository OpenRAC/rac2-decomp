#include "common.h"
#include "structs/ui_us2.h"

extern UiState *g_ui;
extern int gadget_screen_update(void *, int, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int selection_menu_update_layout_call_us2(int first, int second)
{
    if (g_ui != 0)
        return gadget_screen_update(&g_ui->gadget_screen, first, second);
    return 0;
}

extern int mission_screen_place_parts(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int mission_screen_place_parts_call_us2(int value) {
    if (g_ui != 0)
        return mission_screen_place_parts(&g_ui->mission_screen, value);
    return 0;
}
