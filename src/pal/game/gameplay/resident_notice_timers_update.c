#include "common.h"
#include "structs/ui_pal.h"

extern UiState *g_ui;
extern int g_notice_owner;

/* If the menu system exists and the game is not paused, updates the record timers and runs the level callbacks. */
void resident_notice_timers_update(void)
{
    extern int g_notice_owner;
    extern int hud_update_record_timers(int);
    extern void level_run_callbacks(void);
    if (g_ui != 0) {
        if (g_notice_owner == 0) {
            hud_update_record_timers(1);
            level_run_callbacks();
        }
    }
}
