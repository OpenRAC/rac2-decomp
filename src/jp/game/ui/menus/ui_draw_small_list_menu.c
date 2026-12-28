#include "common.h"
#include "structs/ui_kr.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/hero.h"
#include "game/ui.h"
#include "game/moby.h"
#include "game/render.h"
#include "game/text.h"
#include "globals/map_marker_entry.h"

extern void small_list_menu_draw_rows_jp(struct UiSmallListMenu *self);
extern UiState *g_ui;

/* Draws a menu panel, if the menu system exists. */
void ui_draw_small_list_menu_jp(void) {
    if (g_ui != 0)
        small_list_menu_draw_rows_jp(&g_ui->small_list_menu);
}
