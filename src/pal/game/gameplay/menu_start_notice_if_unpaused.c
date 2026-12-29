#include "common.h"
#include "structs/ui_pal.h"
#include "game/gameplay.h"
#include "game/ui.h"

extern UiState *g_ui;
extern int g_notice_owner;

/* If the menu system exists and the game is not paused, updates the record timers and runs the level callbacks. */
void menu_start_notice_if_unpaused_pal(void)
{
    extern int g_notice_owner;
    if (g_ui != 0) {
        if (g_notice_owner == 0) {
            hud_update_record_timers(1);
            level_run_callbacks();
        }
    }
}
