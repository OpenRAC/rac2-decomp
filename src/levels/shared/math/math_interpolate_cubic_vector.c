#include "common.h"
#include "pvars/gorn_armed_enemy.h"

/* Cubic interpolation of x, y and z from start (ratio 0) to end (ratio 1), shaped by the points
   before and after them; w is set to 0. At exactly 0 or 1 the endpoint is copied whole. */
void math_l00_interpolate_cubic_vector(float *out, GornArmedEnemyVars *start, float *end, float *previous, float *next, float ratio)
{
    float ratio_squared, ratio_cubed, cubic_coef, quad_coef, linear_coef;

    if (ratio == 0.0f) {
        qcopy(out, start);
        return;
    }
    if (ratio == 1.0f) {
        qcopy(out, end);
        return;
    }
    ratio_squared = ratio * ratio;
    ratio_cubed = ratio_squared * ratio;

    cubic_coef = (next[0] - end[0]) - (previous[0] - start->unk_00[0]);
    quad_coef = (previous[0] - start->unk_00[0]) - cubic_coef;
    linear_coef = end[0] - previous[0];
    out[0] = cubic_coef * ratio_cubed + quad_coef * ratio_squared + linear_coef * ratio + start->unk_00[0];

    cubic_coef = (next[1] - end[1]) - (previous[1] - start->unk_00[1]);
    quad_coef = (previous[1] - start->unk_00[1]) - cubic_coef;
    linear_coef = end[1] - previous[1];
    out[1] = cubic_coef * ratio_cubed + quad_coef * ratio_squared + linear_coef * ratio + start->unk_00[1];

    cubic_coef = (next[2] - end[2]) - (previous[2] - start->unk_00[2]);
    quad_coef = (previous[2] - start->unk_00[2]) - cubic_coef;
    linear_coef = end[2] - previous[2];
    out[2] = cubic_coef * ratio_cubed + quad_coef * ratio_squared + linear_coef * ratio + start->unk_00[2];
    out[3] = 0.0f;
}
