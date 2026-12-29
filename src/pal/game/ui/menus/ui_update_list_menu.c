#include "common.h"
#include "structs/ui_pal.h"
#include "game/ui.h"

extern UiState *g_ui;
extern int list_menu_update(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int ui_update_list_menu_pal(int value) {
    if (g_ui != 0)
        return list_menu_update(&g_ui->list_menu, value);
    return 0;
}


/* Draws a menu panel, if the menu system exists. */
void ui_draw_list_menu_pal(void) {
    if (g_ui != 0)
        list_menu_draw(&g_ui->list_menu);
}


/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int ui_update_small_list_menu_pal(int value) {
    if (g_ui != 0)
        return small_list_menu_set_selected(&g_ui->small_list_menu, value);
    return 0;
}


/* Draws a menu panel, if the menu system exists. */
void ui_draw_small_list_menu_pal(void) {
    if (g_ui != 0)
        small_list_menu_draw_rows(&g_ui->small_list_menu);
}

extern void UpdateBoltCounter(void);

/* Updates the bolt counter, if the menu system exists. */
void resident_update_bolt_counter_pal(void) {
    if (g_ui != 0)
        UpdateBoltCounter();
}

extern void DrawBoltCounterDeltas(void);

/* Draws the bolt gain and loss numbers, if the menu system exists. */
void resident_draw_bolt_counter_deltas_pal(void) {
    if (g_ui != 0)
        DrawBoltCounterDeltas();
}
