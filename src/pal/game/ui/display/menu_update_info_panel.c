#include "common.h"
#include "structs/ui_pal.h"

extern UiState *g_ui;
extern int planet_screen_update(void *, int);

/* Updates the info panel menu panel and returns its answer; returns 0 if the menu system does not exist. */
int menu_update_info_panel_pal(int value) {
    if (g_ui != 0)
        return planet_screen_update(&g_ui->planet_screen, value);
    return 0;
}
