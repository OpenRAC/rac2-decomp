#include "common.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"

/* coll_clamp_movement_vector in its own unit (flags in config/cflags.txt: -O2 -G0 -ffunction-sections -frac2-qcopy -frac2-qcopy-barrier). */


/* Limits how far a movement vector can push, clamping its length to small angle-based limits. */
void coll_clamp_movement_vector(void *unused, float *output, const VecQuad *input)
{
    VecQuad vector;
    float halfLength;
    float lowLimit;
    float highLimit;

    vector = *input;
    halfLength = FastVecLength(&vector) * 0.5f;
    lowLimit = FastSin(0.013089971616864204f);
    highLimit = FastSin(0.02617994323372841f);
    if (lowLimit < halfLength)
        halfLength = lowLimit;
    vec_set_direction_with_complement((float *)&vector, (float *)&vector, halfLength);
    multiply_quaternions(output, output, &vector);
    if (highLimit < FastVecLength(output))
        vec_set_direction_with_complement(output, output, highLimit);
}
