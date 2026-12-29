#include "common.h"
#include "structs/ui_us2.h"

extern UiState *g_ui;
extern void tab_screen_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void ui_draw_tab_screen_us2(void) {
    if (g_ui != 0)
        tab_screen_draw(&g_ui->tab_screen);
}

extern int tab_screen_update(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int ui_update_tab_screen_us2(int value) {
    if (g_ui != 0)
        return tab_screen_update(&g_ui->tab_screen, value);
    return 0;
}

/* Draws a menu panel, if the menu system exists. */
void ui_draw_tab_screen_2_us2(void) {
    if (g_ui != 0)
        tab_screen_draw(&g_ui->tab_screen);
}

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int ui_update_tab_screen_2_us2(int value) {
    if (g_ui != 0)
        return tab_screen_update(&g_ui->tab_screen, value);
    return 0;
}
