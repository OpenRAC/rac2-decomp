#include "common.h"
#include "structs/ui_pal.h"

extern UiState *g_ui;
extern void item_screen_draw(void *);

/* Draws the parts screen menu panel, if the menu system exists. */
void menu_draw_parts_screen_pal(void) {
    if (g_ui != 0)
        item_screen_draw(&g_ui->item_screen);
}

extern int item_screen_update(void *, int);

/* Updates the grid menu menu panel and returns its answer; returns 0 if the menu system does not exist. */
int menu_update_grid_menu_pal(int value) {
    if (g_ui != 0)
        return item_screen_update(&g_ui->item_screen, value);
    return 0;
}
