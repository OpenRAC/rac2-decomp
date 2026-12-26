#include "common.h"
#include "structs/ui_us2.h"

extern UiState *g_ui;
extern void item_list_screen_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void item_menu_panel_draw_us2(void) {
    if (g_ui != 0)
        item_list_screen_draw(&g_ui->item_list_screen);
}

extern int item_list_screen_update(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int item_menu_panel_update_us2(int value) {
    if (g_ui != 0)
        return item_list_screen_update(&g_ui->item_list_screen, value);
    return 0;
}
