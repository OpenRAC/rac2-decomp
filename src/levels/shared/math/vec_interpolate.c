#include "common.h"
#include "structs/vector.h"
#include "vector_math.h"


/* Finds the point part-way between two points, at the given amount from 0 to 1. */
void vec_interpolate(float t, Vec4f *result, Vec4f *from, Vec4f *to)
{
    Vec4f offset;

    if (t == 0.0f) {
        vec_copy(result, from);
    } else if (t == 1.0f) {
        vec_copy(result, to);
    } else {
        FastVecSub((char *)&offset, (char *)to, (char *)from);
        FastVecScale((char *)&offset, (char *)&offset, t);
        FastVecAdd((char *)result, (char *)from, (char *)&offset);
    }
}
