#include "common.h"
#include "structs/ui_pal.h"

extern UiState *g_ui;
extern int tab_screen_update(void *, int);

/* Updates the tab menu menu panel and returns its answer; returns 0 if the menu system does not exist. (PAL address) */
int menu_update_tab_screen_pal(int value) {
    if (g_ui != 0)
        return tab_screen_update(&g_ui->tab_screen, value);
    return 0;
}
