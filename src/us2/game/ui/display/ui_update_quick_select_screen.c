#include "common.h"
#include "structs/ui_us2.h"

extern UiState *g_ui;
extern int radial_menu_update_us2(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int ui_update_quick_select_screen_us2(int value) {
    if (g_ui != 0)
        return radial_menu_update_us2(&g_ui->quick_select_screen, value);
    return 0;
}
