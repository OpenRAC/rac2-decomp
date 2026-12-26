#include "common.h"
#include "structs/moby.h"
#include "structs/moby_blocks.h"
#include "structs/vector.h"
#include "game/moby.h"

/* Measured partial C views; original types and object ownership are unknown. */


/* Runs the movement step on an object using its own position and the given factor. */
int moby_step_at_own_position_factor_pal(Moby *owner, float factor)
{
    return moby_step_controller(owner, owner->position, factor);
}
