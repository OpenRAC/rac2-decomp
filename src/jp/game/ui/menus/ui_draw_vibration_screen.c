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

extern void vibration_screen_draw_jp(struct UiToggleScreen *object);
extern UiState *g_ui;

/* Draws a menu panel, if the menu system exists. */
void ui_draw_vibration_screen_jp(void) {
    if (g_ui != 0)
        vibration_screen_draw_jp(&g_ui->vibration_screen);
}
