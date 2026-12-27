#include "common.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/particles.h"


/* Family 6eb4f363e5305bed: seed body at part_spawn_object_effect_burst_l00_pal. */
/* Sometimes spawns a bubble effect on the ground under the object. */
void part_spawn_object_effect_burst_l00_pal(Moby *object)
{
    char local[16];
    float base;
    int value = (int)object->pvars;

    if (math_random_int_below(4))
        return;
    base = coll_get_ground_height_at_position(object->position, local);
    FastVecScale(local, value, 0.25f);
    part_spawn_bubble(object->position, local, math_random_float_range(0.05f, 0.1f) * 210000.0f, base);
}
