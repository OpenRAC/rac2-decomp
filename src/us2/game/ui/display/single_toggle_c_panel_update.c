#include "common.h"
#include "structs/ui_us2.h"

extern UiState *g_ui;
extern int vibration_screen_update(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int vibration_screen_panel_update_us2(int value) {
    if (g_ui != 0)
        return vibration_screen_update(&g_ui->vibration_screen, value);
    return 0;
}

extern void vibration_screen_draw(void *);

/* Draws a menu panel, if the menu system exists. */
void vibration_screen_panel_draw_us2(void) {
    if (g_ui != 0)
        vibration_screen_draw(&g_ui->vibration_screen);
}

extern int list_menu_update(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int list_menu_panel_update_us2(int value) {
    if (g_ui != 0)
        return list_menu_update(&g_ui->list_menu, value);
    return 0;
}

extern void menu_draw_if_active(void *);

/* Draws a menu panel, if the menu system exists. */
void list_menu_panel_draw_us2(void) {
    if (g_ui != 0)
        menu_draw_if_active(&g_ui->list_menu);
}

extern int small_list_menu_set_selected(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int list_menu_panel_set_selection_us2(int value) {
    if (g_ui != 0)
        return small_list_menu_set_selected(&g_ui->small_list_menu, value);
    return 0;
}
