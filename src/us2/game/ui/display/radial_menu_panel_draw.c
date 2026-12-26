#include "common.h"
#include "structs/ui_us2.h"

extern UiState *g_ui;
extern void quick_select_screen_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void radial_menu_panel_draw_us2(void) {
    if (g_ui != 0)
        quick_select_screen_draw(&g_ui->quick_select_screen);
}

extern void msg_box_init_localized(void *, int, int, int);

/* Initializes a localized message box on the menu panel, if the menu system exists. */
void resident_msg_box_init_localized_us2(int first, int second, int third) { if (g_ui != 0) msg_box_init_localized(&g_ui->hud, first, second, third); }

extern void msg_box_init_short(void *, int, int);

/* Initializes a short message box on the menu panel, if the menu system exists. */
void msg_box_panel_init_short_us2(int first, int second) {
    if (g_ui != 0)
        msg_box_init_short(&g_ui->hud, first, second);
}
