#include "common.h"
#include "structs/ui_pal.h"

extern UiState *g_ui;
extern void tab_screen_draw(void *);

/* Draws the tab menu 2 menu panel, if the menu system exists. (PAL address) */
void menu_draw_tab_screen_2_pal(void) {
    if (g_ui != 0)
        tab_screen_draw(&g_ui->tab_screen);
}
