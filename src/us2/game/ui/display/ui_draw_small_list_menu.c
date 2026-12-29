#include "common.h"
#include "structs/ui_us2.h"
#include "game/ui.h"

extern UiState *g_ui;

/* Draws a menu panel, if the menu system exists. */
void ui_draw_small_list_menu_us2(void) {
    if (g_ui != 0)
        small_list_menu_draw_rows(&g_ui->small_list_menu);
}
