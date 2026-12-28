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

extern UiState *g_ui_l00 __attribute__((sda));

extern void progressive_scan_screen_draw_jp(int);

                    /* 64 bytes */

extern struct { int a, b, c; char *p; } level_map_menu_state;

/* Reads the object base from a shared global and, when it is non-zero, calls the handler at a
 * fixed byte offset in it. */
void ui_draw_progressive_scan_screen_l00_jp(void)
{
    UiState *ui = g_ui_l00;

    if (ui != 0)
        progressive_scan_screen_draw_jp(&ui->progressive_scan_screen);
}
