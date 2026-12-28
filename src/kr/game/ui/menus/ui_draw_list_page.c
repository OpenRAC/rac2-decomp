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

extern void list_page_draw_kr(struct UiListPage *object);
extern UiState *g_ui;

/* Draws a menu panel, if the menu system exists. */
void ui_draw_list_page_kr(void) {
    if (g_ui != 0)
        list_page_draw_kr(&g_ui->list_page);
}
