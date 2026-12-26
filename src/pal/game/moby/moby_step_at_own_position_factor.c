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


/* func_002B52A0 is defined in 002B52A0-g8.c. */

/* func_002B5678 is defined in 002B5678-copy.c. */

/* func_002B5828 is matched in 002B5828.c (built with -frac2-qcopy -frac2-qcopy-barrier). */


/* func_002B5E48 is matched in 002B5E48.c (built with -frac2-qcopy -frac2-qcopy-barrier). */

/* func_002B5EF8 is matched in 002B5EF8.c (built with -g). */


/* func_002B60B0 is matched in 002B60B0.c. */

