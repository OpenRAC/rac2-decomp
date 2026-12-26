#include "names.h"
typedef struct { float x, y, z, w; } Vec4;

typedef int Quadword __attribute__((mode(TI)));

extern float square_root(float);

extern float fast_arc_tan(float, float);

extern void euler_to_matrix(void *, void *);

extern void matrix_from_basis_rows(void *, void *);

extern void transform_vector(void *, void *, void *);

extern void *g_pHeroMoby;

/* Turns a direction into the hero's own frame and gives back two angles (up/down and left/right) toward it. */
void hero_compute_angles_to_local_dir(Vec4 *in, float *out)
{
    Vec4 first[4];
    Vec4 second[4];
    Vec4 vector;
    Vec4 *vp = &vector;

    *(volatile Quadword *)vp = *(Quadword *)in;
    euler_to_matrix(first, (char *)g_pHeroMoby + 0xF0);
    matrix_from_basis_rows(second, first);
    transform_vector(vp, vp, second);
    out[0] = fast_arc_tan(square_root(vector.x * vector.x + vector.z * vector.z), vector.y);
    out[1] = -fast_arc_tan(vector.z, vector.x);
}
