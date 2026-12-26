#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/collision.h"

/* megaturret_update_fall - 148 bytes, 1 place (the boot); the G8 twin of projectile_move_check_hit.
 * The qcopy barrier reproduces retail's first-call argument setup. */


extern float g_megaturret_speed __attribute__((sda));

/* Lets the Megaturret fall after it hits something. It moves along its speed and goes to the burst state when it lands. */
void megaturret_update_fall(void *obj)
{
    Moby *moby = obj;
    void *posPtr = moby->position;
    void *vars = moby->pvars;
    VecQuad oldPosition;

    vec_copy(&oldPosition, posPtr);
    FastVecAdd(posPtr, posPtr, vars);
    vec_add_object_direction_scaled(posPtr, vars, g_megaturret_speed * PER_SEC_SQ(0.1f));
    if (CollLine(&oldPosition, posPtr, 0x10, moby, 0) != 0)
        moby->state = 8;
}
