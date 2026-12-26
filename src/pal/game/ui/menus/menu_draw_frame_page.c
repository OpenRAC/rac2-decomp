#include "common.h"
#include "structs/ui_pal.h"

extern UiState *g_ui;
extern void help_log_screen_draw(void *);

/* Draws the frame page menu panel, if the menu system exists. (PAL address) */
void menu_draw_frame_page_pal(void) {
    if (g_ui != 0)
        help_log_screen_draw(&g_ui->help_log_screen);
}
