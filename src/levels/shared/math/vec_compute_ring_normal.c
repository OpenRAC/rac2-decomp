#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "vector_math.h"

/* Finds the direction pointing straight out of a small ring around a point. */
void vec_compute_ring_normal(Moby *object, void *position, void *out, float radius)
{
    char local[240];
    float *p;
    float angle;
    float step;
    int i;
    step = IntToFloat(11);
    step = (2 * PI) / step;
    angle = 0.0f;
    p = (float *)local;
    for (i = 1; i >= 0; --i) {
        angle = FastAddRotations(angle, step);
        p[3] = 0.0f;
        p[1] = 0.0f;
        p[0] = FastCos(angle) * radius;
        p[2] = -FastSin(angle) * radius;
        matrix_mul_vec3(p, p, object->rot_rows);
        FastVecAdd(p, p, position);
        p += 4;
    }
    FastVecSub(local + 208, local, position);
    FastVecSub(local + 224, local + 16, position);
    FastVecCross(out, local + 208, local + 224);
    vec_scale_to_length(out, out, 1.0f);
}
