#include "common.h"
#include "structs/moby.h"
extern void FastVecSub(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern void vec_transform_by_object_or_given(char *, char *, char *, char *);

/* Stores a position for the object, adjusted by its parent part when it has one. */
void moby_store_attached_pos(Moby *moby, u8 *in_pos)
{
    u8 *vars = moby->pvars;

    if (moby->behavior == 0) {
        u8 *result = vars + 0x400;

        FastVecSub(result, in_pos, *(u8 **)(vars + 0x418) + 0x10);
        vec_transform_by_object_or_given(*(u8 **)(vars + 0x418), result, result, 0);
        return;
    }
    qcopy(vars + 0x400, in_pos);
}
