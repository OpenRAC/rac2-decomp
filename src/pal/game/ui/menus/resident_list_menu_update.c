#include "common.h"
#include "structs/ui_pal.h"

extern UiState *g_ui;
extern int list_menu_update(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int resident_list_menu_update(int value) {
    if (g_ui != 0)
        return list_menu_update(&g_ui->list_menu, value);
    return 0;
}

extern void menu_draw_if_active(void *);

/* Draws a menu panel, if the menu system exists. */
void resident_menu_draw_if_active(void) {
    if (g_ui != 0)
        menu_draw_if_active(&g_ui->list_menu);
}

extern int small_list_menu_set_selected(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int resident_list_menu_set_selection(int value) {
    if (g_ui != 0)
        return small_list_menu_set_selected(&g_ui->small_list_menu, value);
    return 0;
}

extern void small_list_menu_draw_rows(void *);

/* Draws a menu panel, if the menu system exists. */
void resident_small_list_menu_draw_rows(void) {
    if (g_ui != 0)
        small_list_menu_draw_rows(&g_ui->small_list_menu);
}

extern void UpdateBoltCounter(void);

/* Updates the bolt counter, if the menu system exists. */
void resident_bolt_counter_update(void) {
    if (g_ui != 0)
        UpdateBoltCounter();
}

extern void DrawBoltCounterDeltas(void);

/* Draws the bolt gain and loss numbers, if the menu system exists. */
void resident_bolt_counter_deltas_draw(void) {
    if (g_ui != 0)
        DrawBoltCounterDeltas();
}
