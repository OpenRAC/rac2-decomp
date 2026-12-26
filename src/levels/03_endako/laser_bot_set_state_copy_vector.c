#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/moby.h"


/* path_enemy_start_fall is a unit of its own: it needs the opt-in quadword-copy profile and its
   scheduling barrier (-frac2-qcopy -frac2-qcopy-barrier, config/cflags.txt), which give retail's grouped `lq`/`sq`
   with register addresses and keep the instructions around the copy on their own side of it. */


/* Sets the object's state to 7, then copies the 16-byte vector at A1 into its state at +0xF0. */
/* Same body as path_enemy_start_fall, with this function's own callees. */
void laser_bot_set_state_copy_vector(Moby *moby, char *vector) {
    char *state = moby->pvars;

    moby_set_state(moby, 7, 2);
    *(VecQuad *)(state + 0x1B0) = *(VecQuad *)vector;
}
