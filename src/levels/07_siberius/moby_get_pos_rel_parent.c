#include "common.h"
#include "pvars/siberius_boss.h"
#include "structs/moby.h"
#include "vector_math.h"

extern void vec_transform_by_object_or_given(char *, char *, char *, char *);

/* Turns the stored position into one relative to the parent part, or copies it directly when there is no parent. */
void moby_get_pos_rel_parent(Moby *moby, u8 *out_pos)
{
    SiberiusBossVars *vars = moby->pvars;

    if (moby->behavior == 0) {
        matrix_mul_vec3(out_pos, vars->platform_offset, vars->target->rot_rows);
        FastVecAdd(out_pos, out_pos, vars->target->position);
        return;
    }
    qcopy(out_pos, vars->platform_offset);
}
