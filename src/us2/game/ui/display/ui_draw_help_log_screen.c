#include "common.h"
#include "structs/ui_us2.h"
#include "game/ui.h"

extern UiState *g_ui;

/* Draws a menu panel, if the menu system exists. */
void ui_draw_help_log_screen_us2(void) {
    if (g_ui != 0)
        help_log_screen_draw(&g_ui->help_log_screen);
}
