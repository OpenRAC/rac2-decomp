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

extern UiState *g_ui;

extern void tab_screen_draw_kr(void *);

/* Same as the other 3BE08 panel draw: draws the menu panel if the menu system exists. */
void ui_draw_tab_screen_2_kr(void) {
    if (g_ui != 0)
        tab_screen_draw_kr(&g_ui->tab_screen);
}
