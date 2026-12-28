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

extern void mission_screen_draw_parts_kr(void *);

/* Draws a menu panel, if the menu system exists. */
void ui_draw_mission_screen_kr(void) {
    if (g_ui != 0)
        mission_screen_draw_parts_kr(&g_ui->mission_screen);
}
