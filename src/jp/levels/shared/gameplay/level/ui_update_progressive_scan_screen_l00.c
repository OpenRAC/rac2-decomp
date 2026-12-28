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

extern int progressive_scan_screen_update_jp(struct UiToggleScreen *object, int mask);
extern UiState *g_ui_l00 __attribute__((sda));

                    /* 64 bytes */

extern struct { int a, b, c; char *p; } level_map_menu_state;

/* Same bound-global dispatch as its neighbours, with its own base offset and handler. */
int ui_update_progressive_scan_screen_l00_jp(int argument)
{
    UiState *ui = g_ui_l00;

    if (ui != 0)
        return progressive_scan_screen_update_jp(&ui->progressive_scan_screen, argument);
    return 0;
}
