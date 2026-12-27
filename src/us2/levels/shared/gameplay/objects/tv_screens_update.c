#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "game/moby.h"


/* tv_screens_update_l01_us2, the USA v2.00 copy of tv_screens_update_l01: the same C with one more
 * test first in case 1. */

extern s32 g_current_game_mode_l01 __attribute__((sda));
extern s32 g_current_map_index __attribute__((sda));

extern void math_store_angle_update_result(s8 *, s8 *, f32, s32, s32);

/* Updates a level 1 TV screen moby, turning it with the hero control mode (USA v2.00, skipped on map 0x33). */
void tv_screens_update_l01_us2(Moby *moby) {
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
            if (g_current_game_mode_l01 == 2) {
                math_store_angle_update_result(moby, vars + 0xC, DEG_PER_SEC(190), (s32)0x80AABED2, (s32)0x80466464);
            } else {
                math_store_angle_update_result(moby, vars + 0xC, PER_SEC(DEG(130)), (s32)0x8096AAAA, (s32)0x80466464);
            }
        }
        break;
    }
}
