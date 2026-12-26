#include "common.h"
#include "structs/ui_us2.h"

extern UiState *g_ui;
extern int list_page_update(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int list_page_panel_update_us2(int value) {
    if (g_ui != 0)
        return list_page_update(&g_ui->list_page, value);
    return 0;
}

extern void list_page_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void list_page_panel_draw_us2(void) {
    if (g_ui != 0)
        list_page_draw(&g_ui->list_page);
}
