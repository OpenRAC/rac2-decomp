#include "common.h"
#include "structs/vector.h"



extern void FastVecSub(char *local, char *first, char *second);
extern void FastVecScale(char *a, char *b, float value);
extern void FastVecAdd(char *target, char *first, char *local);

/* Finds the point part-way between two points, at the given amount from 0 to 1. */
void vec_interpolate(float t, Vec4f *result, Vec4f *from, Vec4f *to)
{
    Vec4f offset;

    if (t == 0.0f) {
        *(VecQuad *)result = *(VecQuad *)from;
    } else if (t == 1.0f) {
        *(VecQuad *)result = *(VecQuad *)to;
    } else {
        FastVecSub((char *)&offset, (char *)to, (char *)from);
        FastVecScale((char *)&offset, (char *)&offset, t);
        FastVecAdd((char *)result, (char *)from, (char *)&offset);
    }
}
