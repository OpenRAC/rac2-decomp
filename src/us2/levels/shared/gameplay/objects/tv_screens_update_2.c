#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "game/math.h"

/* tv_screens_update_l07_us2, the USA v2.00 copy of tv_screens_update_l07: the same C with one more
 * test first in case 1. */

extern s32 g_current_game_mode __attribute__((sda));
extern s32 g_current_map_index;

/* Updates the TV screens moby: sets up in state 0, then scrolls the screens, speed depending on a mode value (v2.00). */
void tv_screens_update_l07_us2(Moby *moby) {
    s8 *vars;
    u8 state;

    state = moby->state;
    vars = moby->pvars;
    switch (state) {
    case 0:
        moby_set_state(moby, 1, -1);
        return;
    case 1:
        if (g_current_map_index == 0x33) {
            return;
        }
        if (vars != 0) {
            if (g_current_game_mode == 2) {
                math_store_angle_update_result(moby, vars + 0xC, 0x80AABED2, 0x80466464, DEG_PER_SEC(190));
            } else {
                math_store_angle_update_result(moby, vars + 0xC, 0x8096AAAA, 0x80466464, PER_SEC(DEG(130)));
            }
        }
        break;
    }
}
