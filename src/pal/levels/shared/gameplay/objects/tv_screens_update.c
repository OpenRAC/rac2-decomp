#include "common.h"
#include "game/moby.h"
#include "game/math.h"
/* tv_l01_l01_screens_update_pal, the PAL copy of tv_l01_screens_update: the same C, where both float
 * arguments are scaled by 6/5 and case 1 first leaves when g_current_map_index (the current area) is 0x33. */
#include "structs/moby.h"

extern s32 g_current_map_index MACRO_ADDR;
extern s32 g_hero_l01_control_mode __attribute__((sda));


/* Updates a TV Screens moby: starts it, then keeps its screen effect running (PAL: 6/5 scaled rates). */
void tv_l01_l01_screens_update_pal(Moby *moby) {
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
            break;
        }
        if (vars != 0) {
            if (g_hero_l01_control_mode == 2) {
                math_store_angle_update_result(moby, vars + 0xC, 0x80AABED2, 0x80466464, 0.06632252f);
            } else {
                math_store_angle_update_result(moby, vars + 0xC, 0x8096AAAA, 0x80466464, 0.04537857f);
            }
        }
        break;
    }
}
