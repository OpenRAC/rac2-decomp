#include "common.h"
#include "structs/ui_us2.h"

extern UiState *g_ui;
extern void help_log_screen_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void menu_frame_panel_draw_us2(void) {
    if (g_ui != 0)
        help_log_screen_draw(&g_ui->help_log_screen);
}
