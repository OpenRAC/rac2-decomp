#include "common.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/collision.h"

#include "structs/moby.h"
#include "structs/vector.h"
extern float g_projectile_speed __attribute__((sda));

extern float g_object_direction_scale __attribute__((sda));

/* Copies the owner's position, asks the vector unit whether it is inside the
   field, and marks the object when it is. */
void megaturret_update_fall_pal(void *obj)
{
    Moby *moby = obj;
    void *position = moby->position;
    void *vars = moby->pvars;
    VecQuad local;

    vec_copy(&local, position);
    FastVecAdd(position, position, vars);
    vec_add_object_direction_scaled(position, vars, g_object_direction_scale * PAL_ACCEL(PER_SEC_SQ(0.1f)));
    if (CollLine(&local, position, 0x10, moby, 0) != 0)
        moby->state = 8;
}
