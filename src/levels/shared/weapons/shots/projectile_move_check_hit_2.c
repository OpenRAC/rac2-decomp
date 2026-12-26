#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/collision.h"

/* The 128-bit integer mode is what reaches retail's lq/sq copies. */

extern float g_hit_check_projectile_speed __attribute__((sda));

/* The level's copy of projectile_move_check_hit: same body, the $gp word is the level's. */
/* Moves the projectile forward and checks if it hit something; if so it switches to its hit state. */
void projectile_l00_move_check_hit_2(void *moby)
{
    Moby *owner = moby;
    void *target = owner->position;
    void *source = owner->pvars;
    VecQuad local;

    vec_copy(&local, target);
    FastVecAdd(target, target, source);
    vec_add_object_direction_scaled(target, source, g_hit_check_projectile_speed * PER_SEC_SQ(0.1f));
    if (CollLine(&local, target, 0x10, owner, 0) != 0)
        owner->state = 8;
}
