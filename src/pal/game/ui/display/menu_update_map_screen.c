#include "common.h"
#include "structs/ui_pal.h"

extern UiState *g_ui;
extern int map_screen_update_layout(void *, int);

/* Updates the map screen menu panel and returns its answer; returns 0 if the menu system does not exist. */
int menu_update_map_screen_pal(int value) {
    if (g_ui != 0)
        return map_screen_update_layout(&g_ui->map_screen, value);
    return 0;
}

extern void planet_screen_draw(void *);

/* Tears down the radial menu menu panel, if the menu system exists. */
void menu_radial_menu_destroy_pal(void) {
    if (g_ui != 0)
        planet_screen_draw(&g_ui->planet_screen);
}
