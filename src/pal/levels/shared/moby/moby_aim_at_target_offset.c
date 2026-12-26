#include "common.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/collision.h"

/* Updates the collision controller with the vector from the moby to the target. */
void moby_aim_at_target_offset_pal(Moby *moby, char *target) {
    int offset[4];

    FastVecSub((float *)offset, (const float *)target, (const float *)(moby->position));
    coll_update_controller(moby, target, offset);
}

