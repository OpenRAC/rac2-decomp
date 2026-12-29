#include "common.h"
#include "structs/ui_us2.h"
#include "game/hero.h"

extern UiState *g_ui;
extern void item_list_screen_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void ui_draw_item_list_screen_us2(void) {
    if (g_ui != 0)
        item_list_screen_draw(&g_ui->item_list_screen);
}


/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int ui_update_item_list_screen_us2(int value) {
    if (g_ui != 0)
        return item_list_screen_update(&g_ui->item_list_screen, value);
    return 0;
}
