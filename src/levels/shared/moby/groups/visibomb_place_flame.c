#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "vector_math.h"
#include "game/moby.h"

/* A union keeps the vector field at a fixed stack offset without extending
 * the lifetime of a cast-derived pointer across the matrix helper calls. */
/* Keeps the attached piece in place next to its parent, easing its height and copying the parent's turn. */
void visibomb_place_flame(char *parent, char *context)
{
    VecQuad matrices[12];
    union { VecQuad quad; float f[4]; } offset;
    VecQuad result;
    Moby *child;
    float *height;
    if (*(char **)(context+0x20)==0) return;
    offset.quad=0;
    offset.f[1]=0.11f;
    child=*(char **)(context+0x20);
    height=(float *)(child->pvars+0xC);
    if (*height>0.45f) *height=*height-0.05f;
    else if (*height<0.45f) *height=*height+0.05f;
    child=*(char **)(context+0x20);
    child->rot[2]=-(PI / 2);
    euler_to_matrix(matrices+4, (*(char **)(context+0x20))+0xF0);
    copy_matrix_rotation(matrices+8,parent+0xC0);
    multiply_matrix(matrices,matrices+8,matrices+4);
    copy_matrix3x4((*(char **)(context+0x20))+0xC0,matrices);
    transform_vector(&result,&offset,matrices);
    FastVecAdd((*(char **)(context+0x20))+0x10,&result,parent+0x10);
    refresh_moby_spatial_bounds_from_basis(*(char **)(context+0x20));
}
