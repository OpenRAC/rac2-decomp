#include "common.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"

/* func_PAL_00274928, the PAL copy of func_00274A88: the same C. */
/* func_PAL_00274928 in its own unit (flags in config/cflags.txt: -O2 -G0 -ffunction-sections -frac2-qcopy -frac2-qcopy-barrier). */


void coll_clamp_movement_vector_pal(void *unused, float *output, const VecQuad *input)
{
    VecQuad vector;
    float half_length;
    float low_limit;
    float high_limit;

    vector = *input;
    half_length = FastVecLength(&vector) * 0.5f;
    low_limit = FastSin(0.015707966f);
    high_limit = FastSin(0.031415932f);
    if (low_limit < half_length)
        half_length = low_limit;
    vec_set_direction_with_complement((float *)&vector, (float *)&vector, half_length);
    multiply_quaternions(output, output, &vector);
    if (high_limit < FastVecLength(output))
        vec_set_direction_with_complement(output, output, high_limit);
}
