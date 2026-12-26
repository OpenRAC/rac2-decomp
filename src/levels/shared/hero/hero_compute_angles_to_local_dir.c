#include "common.h"
#include "structs/vector.h"


extern float square_root(float);

extern float fast_arc_tan(float, float);

extern void euler_to_matrix(void *, void *);

extern void matrix_from_basis_rows(void *, void *);

extern void transform_vector(void *, void *, void *);

extern void *g_pHeroMoby;

/* Turns a direction into the hero's own frame and gives back two angles (up/down and left/right) toward it. */
void hero_compute_angles_to_local_dir(Vec4f *in, float *out)
{
    Vec4f first[4];
    Vec4f second[4];
    Vec4f vector;
    Vec4f *vp = &vector;

    *(volatile VecQuad *)vp = *(VecQuad *)in;
    euler_to_matrix(first, (char *)g_pHeroMoby + 0xF0);
    matrix_from_basis_rows(second, first);
    transform_vector(vp, vp, second);
    out[0] = fast_arc_tan(square_root(vector.x * vector.x + vector.z * vector.z), vector.y);
    out[1] = -fast_arc_tan(vector.z, vector.x);
}
