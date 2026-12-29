#include "common.h"
#include "structs/ui_us2.h"
#include "game/ui.h"

extern UiState *g_ui;

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int ui_update_help_log_screen_us2(int value) {
    if (g_ui != 0)
        return help_log_screen_update(&g_ui->help_log_screen, value);
    return 0;
}

extern void controls_screen_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void ui_draw_controls_screen_us2(void) {
    if (g_ui != 0)
        controls_screen_draw(&g_ui->controls_screen);
}


/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int ui_update_controls_screen_us2(int value) {
    if (g_ui != 0)
        return controls_screen_update(&g_ui->controls_screen, value);
    return 0;
}
