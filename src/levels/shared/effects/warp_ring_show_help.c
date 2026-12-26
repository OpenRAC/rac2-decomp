#include "common.h"
#include "structs/moby.h"
#include "game/gameplay.h"


/* The hud_show_message_for_state message pick for the five level-13 states. Each case calls on
   its own: with one shared body the five labels would collapse into three ranges and
   the switch would become a compare tree. */
/* Shows the help message that matches the warp ring's current state. */
void warp_ring_show_help(Moby *moby) {
    int v = *(int *)(moby->pvars + 0x10);

    switch (v) {
    case 0:
        TryClaimNotice(0xB, 0x2800, 1);
        break;
    case 1:
        TryClaimNotice(0xB, 0x27B9, 1);
        break;
    case 2:
        TryClaimNotice(0xB, 0x2793, 1);
        break;
    case 3:
        TryClaimNotice(0xB, 0x2793, 1);
        break;
    case 4:
        TryClaimNotice(0xB, 0x2793, 1);
        break;
    default:
        TryClaimNotice(0xB, 0x2793, 1);
        break;
    }
}
