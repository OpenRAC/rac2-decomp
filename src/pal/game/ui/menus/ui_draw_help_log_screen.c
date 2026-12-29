#include "common.h"
#include "structs/ui_pal.h"
#include "game/ui.h"

extern UiState *g_ui;

/* Draws the frame page menu panel, if the menu system exists. (PAL address) */
void ui_draw_help_log_screen_pal(void) {
    if (g_ui != 0)
        help_log_screen_draw(&g_ui->help_log_screen);
}
