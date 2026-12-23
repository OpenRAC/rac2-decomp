#include "names.h"
/* Resets the quad at a0 from D_001A8F20, then, when a1 is set and a2 is not zero, passes
   each of the a2 quads after a1 to func_00282CC0 and scales by 1/a2 with func_00282D30. */
#include "include_asm.h"
#include "common.h"
extern char g_default_quad[];
extern void FastVecAdd(void *, void *, void *);
extern void FastVecScale(void *, void *, float);
/* Averages count 4-float vectors stored from points +0x10 into result. The sum starts from the
   default quad (probably zero), which is also the result when points is null or count is zero. */
void vec_average_list(unsigned char *average, unsigned char *points, int count) {
    int i;
    qcopy(average, g_default_quad);
    if (points == 0) return;
    if (!count) return;
    for (i = 0; i < count; i++) FastVecAdd(average, average, points + 0x10 + i * 0x10);
    FastVecScale(average, average, 1.0f / (float)count);
}
