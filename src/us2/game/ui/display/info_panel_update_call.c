#include "common.h"
#include "structs/ui_us2.h"

extern UiState *g_ui;
extern int planet_screen_update(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int info_panel_update_call_us2(int value) {
    if (g_ui != 0)
        return planet_screen_update(&g_ui->planet_screen, value);
    return 0;
}
