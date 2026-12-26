#include "common.h"
#include "structs/moby.h"
#include "game/moby.h"


/* tv_l12_l01_screens_update_pal, the PAL copy of tv_l01_screens_update in levels 12, 14, 17 and 19: the same C,
 * where both float arguments are scaled by 6/5 and case 1 first leaves when g_current_map_index is 0x33.
 * tv_l07_screens_update_pal is the same function for levels 7, 8, 9 and 26. */

extern s32 g_current_map_index MACRO_ADDR;
extern s32 g_hero_l01_control_mode __attribute__((sda));

extern void math_store_angle_update_result(s8 *, s8 *, f32, s32, s32);

/* Updates a TV screens moby: starts it, then keeps its screen effect running (PAL: 50 Hz rates). */
void tv_l12_l01_screens_update_pal(Moby *moby) {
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
                math_store_angle_update_result(moby, vars + 0xC, 0.06632252f, 0x80AABED2, 0x80466464);
            } else {
                math_store_angle_update_result(moby, vars + 0xC, 0.04537857f, 0x8096AAAA, 0x80466464);
            }
        }
        break;
    }
}
