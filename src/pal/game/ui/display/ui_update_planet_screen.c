#include "common.h"
#include "structs/ui_pal.h"
#include "game/ui.h"

extern UiState *g_ui;

/* Updates the info panel menu panel and returns its answer; returns 0 if the menu system does not exist. */
int ui_update_planet_screen_pal(int value) {
    if (g_ui != 0)
        return planet_screen_update(&g_ui->planet_screen, value);
    return 0;
}
