#include "common.h"
#include "structs/ui_pal.h"

extern UiState *g_ui;
extern void hud_update_subsystems(void *);

/* Draws the hud subsystems menu panel, if the menu system exists. */
void menu_draw_hud_subsystems_pal(void) {
    if (g_ui != 0)
        hud_update_subsystems(&g_ui->hud);
}

extern void hud_item_bolt_draw(void *);

/* Draws the hud bolt menu panel, if the menu system exists. */
void menu_draw_hud_bolt_pal(void) {
    if (g_ui != 0)
        hud_item_bolt_draw(&g_ui->hud);
}

extern void choice_list_draw(void *);

/* Draws the centered list menu panel, if the menu system exists. */
void menu_draw_centered_list_pal(void) {
    if (g_ui != 0)
        choice_list_draw(&g_ui->choice_list);
}

extern int choice_list_update(void *, int);

/* Updates the choice list menu panel and returns its answer; returns 0 if the menu system does not exist. */
int menu_update_choice_list_pal(int value) {
    if (g_ui != 0)
        return choice_list_update(&g_ui->choice_list, value);
    return 0;
}
