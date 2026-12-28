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

extern int mission_screen_place_parts_jp(void *, int);

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int ui_update_mission_screen_jp(int value) {
    if (g_ui != 0)
        return mission_screen_place_parts_jp(&g_ui->mission_screen, value);
    return 0;
}
