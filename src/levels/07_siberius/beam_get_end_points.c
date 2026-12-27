#include "common.h"
#include "pvars/siberius_beam.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"


/* Gets the world positions of the two ends of the beam, following its support object if it has one. */
void beam_get_end_points(Moby *moby, u8 *start, u8 *end)
{
    SiberiusBeamVars *vars = moby->pvars;

    if (vars->support != 0) {
        matrix_mul_vec3(start, vars, ((void *)vars->support) + 0xC0);
        FastVecAdd(start, start, ((void *)vars->support) + 0x10);
        matrix_mul_vec3(end, vars->end_offset, ((void *)vars->support) + 0xC0);
        FastVecAdd(end, end, ((void *)vars->support) + 0x10);
        return;
    }
    qcopy(start, vars);
    qcopy(end, vars->end_offset);
}
