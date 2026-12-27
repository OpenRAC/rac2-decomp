#include "common.h"
#include "units.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "structs/moby.h"

typedef struct {
    u8 pad00[0x30];
    u8 *target;
} MobyTargetOutsideVars;

extern Vec4 g_zero_vector MACRO_ADDR;

extern void coll_compute_surface_direction_any(void *, void *, int);

/* Checks whether the target is turned away from where the object faces by more than the given number of degrees. Returns 1 if there is no target. */
int moby_is_target_outside_turn_limit(Moby *self, float limit) {
    float up[4] __attribute__((aligned(16)));
    float dir[4] __attribute__((aligned(16)));
    float fwd[4] __attribute__((aligned(16)));
    float proj[4] __attribute__((aligned(16)));
    MobyTargetOutsideVars *vars = self->pvars;

    if (vars->target == 0) {
        return 1;
    }
    coll_compute_surface_direction_any(self, fwd, 1);
    qcopy(up, &g_zero_vector);
    up[0] = 1.0f;
    matrix_mul_vec3(up, up, self->rot_rows[0]);
    FastVecSub(dir, vars->target + 0x10, self->position);
    vec_scale_to_length(dir, dir, 1.0f);
    vec_scale_to_length(proj, fwd, FastVecDot(fwd, dir));
    FastVecSub(dir, dir, proj);
    vec_scale_to_length(dir, dir, 1.0f);
    return limit * DEG(1) < math_fabs((PI / 2) - FastArcSin(FastVecDot(dir, up)));
}
