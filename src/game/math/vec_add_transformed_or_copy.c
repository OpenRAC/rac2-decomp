/* func_003001E0 in its own unit (flags in config/cflags.txt: -O2 -G8 -ffunction-sections -frac2-qcopy). */
#include "common.h"
#include "structs/hero.h"
#include "structs/vector.h"



extern int ref_L00_003001E0_00 __attribute__((sda));


extern int moby_transform_point_by_attachment(void *, void *, void *, void *);

extern void FastVecAdd(void *, void *, void *);

/* Adds a vector to another one, first transforming it when a transform is set, otherwise copies it. */
void vec_add_transformed_or_copy(void *dest, void *source, void *extra)
{
    VecQuad transformed;
    int *state = ref_L00_003001E0_00;

    if (state != 0) {
        moby_transform_point_by_attachment((int)g_hero.moby, state, extra, &transformed);
        FastVecAdd(dest, source, &transformed);
    } else {
        *(VecQuad *)dest = *(VecQuad *)source;
    }
}
