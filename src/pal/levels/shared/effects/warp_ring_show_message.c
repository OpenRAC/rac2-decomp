#include "common.h"
#include "enums/text_id_pal.h"
#include "structs/moby.h"
#include "game/gameplay.h"
#include "pvars/warp_ring.h"


/* The hud_show_message_for_state message pick for the five level-13 states. Each case calls on
   its own: with one shared body the five labels would collapse into three ranges and
   the switch would become a compare tree. */
void warp_ring_show_message_pal(Moby *moby) {
    int ring_kind = ((WarpRingVars *)moby->pvars)->unk_10;

    switch (ring_kind) {
    case 0:
        TryClaimNotice(0xB, TEXT_INSOMNIAC_MUSEUM, 1);
        break;
    case 1:
        TryClaimNotice(0xB, TEXT_RETURN_TO_THE_PROMENADE, 1);
        break;
    case 2:
        TryClaimNotice(0xB, TEXT_RETURN_TO_SHIP, 1);
        break;
    case 3:
        TryClaimNotice(0xB, TEXT_RETURN_TO_SHIP, 1);
        break;
    case 4:
        TryClaimNotice(0xB, TEXT_RETURN_TO_SHIP, 1);
        break;
    default:
        TryClaimNotice(0xB, TEXT_RETURN_TO_SHIP, 1);
        break;
    }
}
