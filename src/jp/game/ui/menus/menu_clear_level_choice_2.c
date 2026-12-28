#include "common.h"
#include "structs/ui.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/hero.h"
#include "game/ui.h"
#include "game/moby.h"
#include "game/render.h"
#include "game/text.h"
#include "globals/map_marker_entry.h"

extern int g_menu_level_choice;

/* Sets a stored level choice to -1, meaning nothing is selected. */
void menu_clear_level_choice_jp(void)
{
    g_menu_level_choice = -1;
}

extern UiState *g_ui;

extern void hud_update_subsystems_jp(void *);

/* Draws a menu panel, if the menu system exists. */
void ui_update_hud_jp(void) {
    if (g_ui != 0)
        hud_update_subsystems_jp(&g_ui->hud);
}

extern void hud_draw_jp(void *);

/* Draws a menu panel, if the menu system exists. */
void ui_draw_hud_jp(void) {
    if (g_ui != 0)
        hud_draw_jp(&g_ui->hud);
}

extern void UpdateBoltCounter_jp(void);

/* Updates the bolt counter, if the menu system exists. */
void resident_update_bolt_counter_jp(void) {
    if (g_ui != 0)
        UpdateBoltCounter_jp();
}

extern void msg_box_init_short_jp(void *, int, int);

/* Passes two values to the first menu panel, if the menu system exists. */
void resident_msg_box_init_short_alt_jp(void *first, int second) {
    if (g_ui != 0)
        msg_box_init_short_jp(&g_ui->hud, first, second);
}
