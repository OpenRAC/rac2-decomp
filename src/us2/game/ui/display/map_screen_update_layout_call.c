#include "common.h"
#include "structs/ui_us2.h"

extern UiState *g_ui;
extern int map_screen_update_layout(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int map_screen_update_layout_call_us2(int value) {
    if (g_ui != 0)
        return map_screen_update_layout(&g_ui->map_screen, value);
    return 0;
}

extern void planet_screen_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void radial_menu_destroy_call_us2(void) {
    if (g_ui != 0)
        planet_screen_draw(&g_ui->planet_screen);
}
