#include "common.h"
#include "pvars/siberius_boss.h"
#include "structs/moby.h"

extern void FastVecSub(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern void vec_transform_by_object_or_given(char *, char *, char *, char *);

/* Stores a position for the object, adjusted by its parent part when it has one. */
void moby_store_attached_pos(Moby *moby, u8 *in_pos)
{
    SiberiusBossVars *vars = moby->pvars;

    if (moby->behavior == 0) {
        u8 *result = vars->platform_offset;

        FastVecSub(result, in_pos, vars->target->position);
        vec_transform_by_object_or_given((void *)vars->target, result, result, 0);
        return;
    }
    qcopy(vars->platform_offset, in_pos);
}
