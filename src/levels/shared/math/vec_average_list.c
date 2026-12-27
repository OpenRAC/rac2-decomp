#include "common.h"
#include "structs/vector.h"
#include "vector_math.h"
/* Resets the quad at a0 from g_zero_vector_alt, then, when a1 is set and a2 is not zero, passes
   each of the a2 quads after a1 to FastVecAdd and scales by 1/a2 with FastVecScale. */
extern Vec4 g_zero_vector_alt;
/* Averages count 4-float vectors stored from points +0x10 into result. The sum starts from the
   default quad (probably zero), which is also the result when points is null or count is zero. */
void vec_average_list(unsigned char *average, unsigned char *points, int count) {
    int i;
    qcopy(average, &g_zero_vector_alt);
    if (points == 0) return;
    if (!count) return;
    for (i = 0; i < count; i++) FastVecAdd(average, average, points + 0x10 + i * 0x10);
    FastVecScale(average, average, 1.0f / (float)count);
}
