#include "common.h"
#include "pvars/siberius_boss.h"
#include "structs/moby.h"

extern void FastVecSub(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern void vec_transform_by_object_or_given(char *, char *, char *, char *);

/* Turns the stored position into one relative to the parent part, or copies it directly when there is no parent. */
void moby_get_pos_rel_parent(Moby *moby, u8 *out_pos)
{
    SiberiusBossVars *vars = moby->pvars;

    if (moby->behavior == 0) {
        matrix_mul_vec3(out_pos, vars->unk_400, ((u8 *)(void *)vars->target) + 0xC0);
        FastVecAdd(out_pos, out_pos, ((u8 *)(void *)vars->target) + 0x10);
        return;
    }
    qcopy(out_pos, vars->unk_400);
}
