#include "common.h"
#include "structs/vector.h"
extern float g_platform_half_width __attribute__((sda));
extern float g_platform_half_height __attribute__((sda));
extern void matrix_from_basis_rows(void *,void *);
extern void FastVecSub(void *,void *,void *);
extern void transform_vector(void *,void *,void *);
extern float math_fabs(float);
/* Checks whether a point is just under an object and inside its footprint. Returns 1 if so. */
int platform_is_point_below(u8 *object,Vec4 *point)
{
    Vec4 origin;
    float matrix[16];
    Vec4 transformed,delta;
    origin.q=(VecQuad)point->q;
    matrix_from_basis_rows(matrix,object+0xc0);
    FastVecSub(&delta,&origin,object+0x10);
    transformed.q=(VecQuad)delta.q;
    transform_vector(&transformed,&transformed,matrix);
    if (math_fabs(transformed.f[0])<g_platform_half_width &&
        math_fabs(transformed.f[1])<g_platform_half_height &&
        math_fabs(origin.f[2]-*(float *)(object+0x18))<4.0f)
        if (*(float *)(object+0x18)-origin.f[2]>0.9f) return 1;
    return 0;
}
