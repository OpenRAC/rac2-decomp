#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "game/moby.h"

extern s32 g_current_game_mode_l01 __attribute__((sda));
extern s32 g_current_map_index __attribute__((sda));

extern void moby_pulse_glow(s8 *, s8 *, f32, s32, s32);

/* Updates a level 1 TV screen moby, turning it with the hero control mode. */
void tv_screens_update_l01_kr(Moby *moby) {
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
                moby_pulse_glow(moby, vars + 0xC, DEG_PER_SEC(190), (s32)0x80AABED2, (s32)0x80466464);
            } else {
                moby_pulse_glow(moby, vars + 0xC, PER_SEC(DEG(130)), (s32)0x8096AAAA, (s32)0x80466464);
            }
        }
        break;
    }
}
