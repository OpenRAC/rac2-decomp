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

extern int tab_screen_update_jp(void *, int);

/* Same as the other 3BE08 panel update: updates the menu panel and returns its answer. */
int ui_update_tab_screen_2_jp(int value) {
    if (g_ui != 0)
        return tab_screen_update_jp(&g_ui->tab_screen, value);
    return 0;
}
