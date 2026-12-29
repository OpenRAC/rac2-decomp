#include "common.h"
#include "structs/ui_us2.h"
#include "game/ui.h"
#include "game/text.h"

extern UiState *g_ui;

/* Draws a menu panel, if the menu system exists. */
void ui_draw_quick_select_screen_us2(void) {
    if (g_ui != 0)
        quick_select_screen_draw(&g_ui->quick_select_screen);
}

/* Initializes a localized message box on the menu panel, if the menu system exists. */
void msg_box_show_text_id_us2(int first, int second, int third) { if (g_ui != 0) msg_box_init_localized(&g_ui->hud, first, second, third); }

extern void msg_box_init_short(void *, int, int);

/* Initializes a short message box on the menu panel, if the menu system exists. */
void resident_msg_box_init_short_alt_us2(int first, int second) {
    if (g_ui != 0)
        msg_box_init_short(&g_ui->hud, first, second);
}
