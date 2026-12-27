#include "common.h"
#include "structs/moby.h"
#include "game/collision.h"
/* follower_try_place_at_saved_spot in its own unit (flags in config/cflags.txt: -O2 -G0 -ffunction-sections -frac2-qcopy -frac2-qcopy-barrier). */
#include "structs/vector.h"

extern VecQuad D_001BFFAFA0;


/* Checks if the owner can be placed at its spot; if so, copies the saved position into it and returns 1, else returns 0. */
s64 follower_try_place_at_saved_spot(Moby *owner)
{
    s64 result = 0;
    s32 pos = (int)owner->position;

    if (coll_test_point(pos, 2, (s32)owner, 1.5f) != 0) {
        *(VecQuad *)pos = D_001BFFAFA0;
        result = 1;
    }
    return result;
}
