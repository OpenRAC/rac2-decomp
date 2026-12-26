#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"

/* Picks a random spot around the object. The farthest distance depends on the object's size. The result is written to the second argument. */
void moby_pick_random_point_around(Moby *moby, float *out_pos)
{
    float distance = math_random_float_range(0.0f, (moby->scale / moby->pclass->scale) * 6.0f);
    float angle = math_random_float_range(-PI, PI);

    vec_copy(out_pos, moby->position);
    out_pos[0] = out_pos[0] + distance * FastCos(angle);
    out_pos[1] = out_pos[1] + distance * FastSin(angle);
}
