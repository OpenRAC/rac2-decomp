#include "common.h"
#include "pvars/siberius_beam.h"
#include "structs/moby.h"

extern void FastVecSub(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern void vec_transform_by_object_or_given(char *, char *, char *, char *);

/* Gets the world positions of the two ends of the beam, following its support object if it has one. */
void beam_get_end_points(Moby *moby, u8 *start, u8 *end)
{
    SiberiusBeamVars *vars = moby->pvars;

    if (vars->support != 0) {
        matrix_mul_vec3(start, vars, ((u8 *)vars->support) + 0xC0);
        FastVecAdd(start, start, ((u8 *)vars->support) + 0x10);
        matrix_mul_vec3(end, vars->end_offset, ((u8 *)vars->support) + 0xC0);
        FastVecAdd(end, end, ((u8 *)vars->support) + 0x10);
        return;
    }
    qcopy(start, vars);
    qcopy(end, vars->end_offset);
}
