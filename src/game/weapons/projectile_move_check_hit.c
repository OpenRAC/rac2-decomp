#include "common.h"
#include "units.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/collision.h"
/* projectile_move_check_hit - 148 bytes, 1 place (the boot).
 *
 * Boot-only twin of megaturret_update_fall: the bodies are the same instruction for
 * instruction; only the `$gp` word differs (g_projectile_speed here, g_megaturret_speed in
 * the twin).  The old draft was 124 of 148 bytes with -frac2-qcopy alone:
 * the barrier puts the copy before the first call's argument setup, in
 * retail's order.  Matches 1/1 in USA v1.01 and USA v2.00; PAL has no
 * catalogue row.
 */

#include "structs/moby.h"
#include "structs/vector.h"

/* The 128-bit integer mode is what reaches retail's lq/sq copies. */

extern float g_projectile_speed __attribute__((sda));

/* Copies the owner's position, asks the vector unit whether it is inside the
   field, and marks the object when it is. */
void projectile_move_check_hit(void *obj)
{
    Moby *moby = obj;
    void *position = moby->position;
    void *vars = moby->pvars;
    VecQuad local;

    vec_copy(&local, position);
    FastVecAdd(position, position, vars);
    vec_add_object_direction_scaled(position, vars, g_projectile_speed * PER_SEC_SQ(0.1f));
    if (CollLine(&local, position, 0x10, moby, 0) != 0)
        moby->state = 8;
}
