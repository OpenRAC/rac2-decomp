#include "common.h"
#include "structs/hero.h"
#include "enums/hero_state.h"
#include "game/hero.h"

/* Not attempted: nonmatching/levels/func_L20_002D7730.c holds a map of this
   body (19548 bytes, 4887 instructions, 278 blocks, 238 calls, no loop; the
   dispatch through the level's own jump table jtbl_002B2A40, the join points
   with their predecessor counts, the exits, the callees, the $gp accesses,
   and the -G8 unit it needs). */



/* Picks the variant of the shared loader the current game state selects. */
void hero_load_state_by_game_mode(int flag)
{
    int animate = (flag != 0) ? 2 : 1;

    switch (g_hero.vehicle_mode) {
    case 0:
        hero_set_move_state_l20(HERO_STATE_IDLE, animate);
        break;
    case 1:
        hero_set_move_state_l20(HERO_STATE_CLANK_IDLE, animate);
        break;
    case 4:
        hero_set_move_state_l20(HERO_STATE_RECEIVER_BOT_IDLE, animate);
        break;
    }
}
