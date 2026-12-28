#include "common.h"
#include "structs/map_overlay.h"
#include "structs/ui_kr.h"
#include "structs/gs_packet.h"
#include "globals/scene_playback_state.h"
#include "structs/level_chunks.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/hero.h"
#include "game/ui.h"
#include "game/math.h"
#include "globals/tie_class_entry.h"
#include "structs/disc_table.h"

extern void quick_select_screen_draw_jp(struct UiQuickSelectScreen *self);
extern UiState *g_ui_l00 __attribute__((sda));

                    /* 64 bytes */

extern struct { int a, b, c; char *p; } level_map_menu_state;

/* Calls a handler in the currently loaded module, if a module is loaded. */
void ui_draw_quick_select_screen_l00_jp(void)
{
    UiState *ui = g_ui_l00;

    if (ui != 0)
        quick_select_screen_draw_jp(&ui->quick_select_screen);
}
