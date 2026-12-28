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

extern int help_log_screen_update_kr(struct UiHelpLogScreen *object, int flags);
extern UiState *g_ui;

/* Passes a value to a menu panel and returns its answer; returns 0 if the menu system does not exist. */
int ui_update_help_log_screen_kr(int value) {
    if (g_ui != 0)
        return help_log_screen_update_kr(&g_ui->help_log_screen, value);
    return 0;
}
