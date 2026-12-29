#include "common.h"
#include "structs/ui_pal.h"
#include "game/ui.h"

extern UiState *g_ui;
extern void weapon_screen_draw(void *);

/* Draws the item grid menu panel, if the menu system exists. */
void ui_draw_weapon_screen_pal(void) {
    if (g_ui != 0)
        weapon_screen_draw(&g_ui->weapon_screen);
}

extern void gadget_screen_draw(void *);

/* Draws the large screen menu panel, if the menu system exists. */
void ui_draw_gadget_screen_pal(void) {
    if (g_ui != 0)
        gadget_screen_draw(&g_ui->gadget_screen);
}

/* Updates the item grid menu panel and returns its answer; returns 0 if the menu system does not exist. */
int ui_update_weapon_screen_pal(int value) {
    if (g_ui != 0)
        return weapon_screen_update(&g_ui->weapon_screen, value);
    return 0;
}

/* Updates the selection menu panel and returns its answer; returns 0 if the menu system does not exist. */
int ui_update_gadget_screen_pal(int first, int second)
{
    if (g_ui != 0)
        return gadget_screen_update(&g_ui->gadget_screen, first, second);
    return 0;
}

extern int mission_screen_place_parts(void *, int);

/* Updates the mission screen menu panel and returns its answer; returns 0 if the menu system does not exist. */
int ui_update_mission_screen_pal(int value) {
    if (g_ui != 0)
        return mission_screen_place_parts(&g_ui->mission_screen, value);
    return 0;
}

extern void mission_screen_draw_parts(void *);

/* Draws the mission screen menu panel, if the menu system exists. */
void ui_draw_mission_screen_pal(void) {
    if (g_ui != 0)
        mission_screen_draw_parts(&g_ui->mission_screen);
}
