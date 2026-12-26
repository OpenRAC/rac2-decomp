#include "common.h"
#include "structs/ui_us2.h"

extern UiState *g_ui;
extern void small_list_menu_draw_rows(void *);

/* Draws a menu panel, if the menu system exists. */
void small_list_menu_panel_draw_rows_us2(void) {
    if (g_ui != 0)
        small_list_menu_draw_rows(&g_ui->small_list_menu);
}
