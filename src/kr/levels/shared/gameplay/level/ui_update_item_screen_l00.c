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

extern int planet_screen_update_kr(struct UiItemScreen *menu, unsigned int buttons);
extern UiState *g_ui_l00 __attribute__((sda));

                    /* 64 bytes */

extern struct { int a, b, c; char *p; } level_map_menu_state;

/* Reads a bound global word; when it is non-zero it calls a helper with that value plus a fixed base offset as the first argument and the function's own argument as the second, otherwise returns 0. */
int ui_update_item_screen_l00_kr(int argument)
{
    UiState *ui = g_ui_l00;

    if (ui != 0) {
        return planet_screen_update_kr(&ui->planet_screen, argument);
    }
    return 0;
}
