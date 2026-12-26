#include "common.h"
#include "enums/hero_state.h"
#include "game/hero.h"

/* Not attempted: nonmatching/levels/func_L20_002D7730.c holds a map of this
   body (19548 bytes, 4887 instructions, 278 blocks, 238 calls, no loop; the
   dispatch through the level's own jump table jtbl_002B2A40, the join points
   with their predecessor counts, the exits, the callees, the $gp accesses,
   and the -G8 unit it needs). */

extern unsigned char g_hero_load_mode_switch;


/* Picks the variant of the shared loader the current game state selects. */
void hero_load_state_by_game_mode(int flag)
{
    int a1 = (flag != 0) ? 2 : 1;

    switch (g_hero_load_mode_switch) {
    case 0:
        hero_l20_set_move_state(HERO_STATE_IDLE, a1);
        break;
    case 1:
        hero_l20_set_move_state(HERO_STATE_CLANK_IDLE, a1);
        break;
    case 4:
        hero_l20_set_move_state(HERO_STATE_RECEIVER_BOT_IDLE, a1);
        break;
    }
}
