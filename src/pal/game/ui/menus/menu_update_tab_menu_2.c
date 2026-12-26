#include "common.h"
#include "structs/ui_pal.h"

extern UiState *g_ui;
extern int tab_screen_update(void *, int);

/* Updates the tab menu 2 menu panel and returns its answer; returns 0 if the menu system does not exist. (PAL address) */
int menu_update_tab_screen_2_pal(int value) {
    if (g_ui != 0)
        return tab_screen_update(&g_ui->tab_screen, value);
    return 0;
}

extern void item_list_screen_draw(void *);

/* Draws the item menu menu panel, if the menu system exists. (PAL address) */
void menu_draw_item_menu_pal(void) {
    if (g_ui != 0)
        item_list_screen_draw(&g_ui->item_list_screen);
}

extern int item_list_screen_update(void *, int);

/* Updates the item menu menu panel and returns its answer; returns 0 if the menu system does not exist. (PAL address) */
int menu_update_item_menu_pal(int value) {
    if (g_ui != 0)
        return item_list_screen_update(&g_ui->item_list_screen, value);
    return 0;
}
