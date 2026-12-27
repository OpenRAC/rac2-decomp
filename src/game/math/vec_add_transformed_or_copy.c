/* vec_add_transformed_or_copy in its own unit (flags in config/cflags.txt: -O2 -G8 -ffunction-sections -frac2-qcopy). */
#include "common.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "vector_math.h"


extern int g_turret_target_moby __attribute__((sda));


/* Adds a vector to another one, first transforming it when a transform is set, otherwise copies it. */
void vec_add_transformed_or_copy(void *dest, void *source, void *extra)
{
    VecQuad transformed;
    int *state = g_turret_target_moby;

    if (state != 0) {
        moby_transform_point_by_attachment((int)g_hero.moby, state, extra, &transformed);
        FastVecAdd(dest, source, &transformed);
    } else {
        vec_copy(dest, source);
    }
}
