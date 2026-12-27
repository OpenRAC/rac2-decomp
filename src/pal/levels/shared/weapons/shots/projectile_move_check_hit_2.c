#include "common.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/collision.h"

#include "structs/moby.h"
#include "structs/vector.h"
extern float g_projectile_speed __attribute__((sda));

/* Copies the owner's position, asks the vector unit whether it is inside the
   field, and marks the object when it is. */
void projectile_move_check_hit_2_l00_pal(void *moby)
{
    Moby *owner = moby;
    void *target = owner->position;
    void *source = owner->pvars;
    VecQuad local;

    vec_copy(&local, target);
    FastVecAdd(target, target, source);
    vec_add_object_direction_scaled(target, source, g_projectile_speed * PAL_ACCEL(PER_SEC_SQ(0.1f)));
    if (CollLine(&local, target, 0x10, owner, 0) != 0)
        owner->state = 8;
}
