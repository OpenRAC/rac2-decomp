#include "common.h"
#include "structs/ui_pal.h"

extern UiState *g_ui;
extern void popup_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void resident_popup_draw(void) {
    if (g_ui != 0)
        popup_draw(&g_ui->popup);
}

extern int popup_update_position(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int resident_popup_update_position(int value) {
    if (g_ui != 0)
        return popup_update_position(&g_ui->popup, value);
    return 0;
}
