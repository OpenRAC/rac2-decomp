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

extern void msg_box_init_localized_kr(struct UiTextBox *object, int text_id, int value, int count);

extern int g_menu_level_choice;

/* Sets a stored level choice to -1, meaning nothing is selected. */
void menu_clear_level_choice_kr(void)
{
    g_menu_level_choice = -1;
}

extern UiState *g_ui;

extern void hud_update_subsystems_kr(void *);

/* Draws a menu panel, if the menu system exists. */
void ui_update_hud_kr(void) {
    if (g_ui != 0)
        hud_update_subsystems_kr(&g_ui->hud);
}

extern void hud_draw_kr(void *);

/* Draws a menu panel, if the menu system exists. */
void ui_draw_hud_kr(void) {
    if (g_ui != 0)
        hud_draw_kr(&g_ui->hud);
}

extern void UpdateBoltCounter_kr(void);

/* Updates the bolt counter, if the menu system exists. */
void resident_update_bolt_counter_kr(void) {
    if (g_ui != 0)
        UpdateBoltCounter_kr();
}

/* Passes three values to the first menu panel, if the menu system exists. */
void msg_box_show_text_id_kr(int first, int second, int third) { if (g_ui != 0) msg_box_init_localized_kr(&g_ui->hud, first, second, third); }

extern void msg_box_init_short_kr(void *, int, int);

/* Passes two values to the first menu panel, if the menu system exists. */
void resident_msg_box_init_short_alt_kr(void *first, int second) {
    if (g_ui != 0)
        msg_box_init_short_kr(&g_ui->hud, first, second);
}
