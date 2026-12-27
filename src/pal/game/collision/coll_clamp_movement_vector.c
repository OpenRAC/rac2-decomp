#include "common.h"
#include "pal_units.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"

/* coll_clamp_movement_vector_pal, the PAL copy of coll_clamp_movement_vector: the same C. */
/* coll_clamp_movement_vector_pal in its own unit (flags in config/cflags.txt: -O2 -G0 -ffunction-sections -frac2-qcopy -frac2-qcopy-barrier). */


void coll_clamp_movement_vector_pal(void *unused, float *output, const VecQuad *input)
{
    VecQuad vector;
    float halfLength;
    float lowLimit;
    float highLimit;

    vector = *input;
    halfLength = FastVecLength(&vector) * 0.5f;
    lowLimit = FastSin(PAL_SPEED(PER_SEC(DEG(45))));
    highLimit = FastSin(PAL_SPEED(PER_SEC(DEG(90))));
    if (lowLimit < halfLength)
        halfLength = lowLimit;
    vec_set_direction_with_complement((float *)&vector, (float *)&vector, halfLength);
    multiply_quaternions(output, output, &vector);
    if (highLimit < FastVecLength(output))
        vec_set_direction_with_complement(output, output, highLimit);
}
