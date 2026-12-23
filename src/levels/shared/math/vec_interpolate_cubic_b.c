#include "common.h"

/* Cubic interpolation of x, y and z from start to end by t, shaped by the points before and
   after them; sets w to 0, or copies start or end whole when t is exactly 0 or 1. */
void vec_interpolate_cubic_b(float *out, float *start, float *end, float *previous, float *next, float t)
{
    float t_squared, t_cubed, cubic, quadratic, linear;

    if (t == 0.0f) {
        qcopy(out, start);
        return;
    }
    if (t == 1.0f) {
        qcopy(out, end);
        return;
    }
    t_squared = t * t;
    t_cubed = t_squared * t;

    cubic = (next[0] - end[0]) - (previous[0] - start[0]);
    quadratic = (previous[0] - start[0]) - cubic;
    linear = end[0] - previous[0];
    out[0] = cubic * t_cubed + quadratic * t_squared + linear * t + start[0];

    cubic = (next[1] - end[1]) - (previous[1] - start[1]);
    quadratic = (previous[1] - start[1]) - cubic;
    linear = end[1] - previous[1];
    out[1] = cubic * t_cubed + quadratic * t_squared + linear * t + start[1];

    cubic = (next[2] - end[2]) - (previous[2] - start[2]);
    quadratic = (previous[2] - start[2]) - cubic;
    linear = end[2] - previous[2];
    out[2] = cubic * t_cubed + quadratic * t_squared + linear * t + start[2];
    out[3] = 0.0f;
}
