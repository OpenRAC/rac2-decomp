#include "common.h"
#include "pal_units.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/collision.h"

extern float g_projectile_hit_push_scale __attribute__((sda));

/* Copies the object's 16-byte block into the local copy, hands it to the shared
   test and, when the test accepts it, marks the object. */
void projectile_move_check_hit_l00_pal(Moby *owner)
{
    char *target = owner->position;
    char *source = owner->pvars;
    char local[16];

    vec_copy(local, target);
    FastVecAdd(target, target, source);
    vec_add_object_direction_scaled(target, source, g_projectile_hit_push_scale * PAL_ACCEL(PER_SEC_SQ(0.1f)));
    if (CollLine(local, target, 0x10, owner, 0) != 0)
        *&owner->state = 8;
}
