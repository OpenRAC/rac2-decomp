#include "common.h"
#include "structs/ui_pal.h"

extern UiState *g_ui;
extern void quick_select_screen_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void resident_quick_select_screen_draw(void) {
    if (g_ui != 0)
        quick_select_screen_draw(&g_ui->quick_select_screen);
}

extern void msg_box_init_localized(void *, int, int, int);

/* Passes three values to the first menu panel, if the menu system exists. */
void resident_msg_box_init_localized_pal(int first, int second, int third) { if (g_ui != 0) msg_box_init_localized(&g_ui->hud, first, second, third); }

extern void msg_box_init_short(void *, int, int);

/* Passes two values to the first menu panel, if the menu system exists. */
void resident_msg_box_init_short(int first, int second) {
    if (g_ui != 0)
        msg_box_init_short(&g_ui->hud, first, second);
}
