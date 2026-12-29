#include "common.h"
#include "structs/ui_us2.h"
#include "game/ui.h"

extern UiState *g_ui;

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int ui_update_planet_screen_us2(int value) {
    if (g_ui != 0)
        return planet_screen_update(&g_ui->planet_screen, value);
    return 0;
}
