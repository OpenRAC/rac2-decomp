#include "common.h"

/* Cubic interpolation of x, y and z between start (t = 0) and end (t = 1), shaped by the
   neighbouring points before and after. The endpoints are copied exactly; otherwise w is set to
   0. */
void vec_l00_interpolate_cubic_2(float *out, float *start, float *end, float *prev, float *next, float t)
{
    float t2, t3, cubic, quadratic, linear;

    if (t == 0.0f) {
        qcopy(out, start);
        return;
    }
    if (t == 1.0f) {
        qcopy(out, end);
        return;
    }
    t2 = t * t;
    t3 = t2 * t;

    cubic = (next[0] - end[0]) - (prev[0] - start[0]);
    quadratic = (prev[0] - start[0]) - cubic;
    linear = end[0] - prev[0];
    out[0] = cubic * t3 + quadratic * t2 + linear * t + start[0];

    cubic = (next[1] - end[1]) - (prev[1] - start[1]);
    quadratic = (prev[1] - start[1]) - cubic;
    linear = end[1] - prev[1];
    out[1] = cubic * t3 + quadratic * t2 + linear * t + start[1];

    cubic = (next[2] - end[2]) - (prev[2] - start[2]);
    quadratic = (prev[2] - start[2]) - cubic;
    linear = end[2] - prev[2];
    out[2] = cubic * t3 + quadratic * t2 + linear * t + start[2];
    out[3] = 0.0f;
}
