#include "common.h"
#include "units.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "structs/moby.h"

typedef struct {
    u8 pad00[0x30];
    u8 *target;
} Vars;

extern VecQuad g_default_effect_vector MACRO_ADDR;

extern void ref_L00_003BFC98_00(void *, void *, int);

/* Checks whether the target is turned away from where the object faces by more than the given number of degrees. Returns 1 if there is no target. */
int moby_is_target_outside_turn_limit(Moby *self, float limit) {
    float up[4] __attribute__((aligned(16)));
    float dir[4] __attribute__((aligned(16)));
    float fwd[4] __attribute__((aligned(16)));
    float proj[4] __attribute__((aligned(16)));
    Vars *vars = self->pvars;

    if (vars->target == 0) {
        return 1;
    }
    ref_L00_003BFC98_00(self, fwd, 1);
    qcopy(up, &g_default_effect_vector);
    up[0] = 1.0f;
    matrix_mul_vec3(up, up, (u8 *)self + 0xC0);
    FastVecSub(dir, vars->target + 0x10, (u8 *)self + 0x10);
    vec_scale_to_length(dir, dir, 1.0f);
    vec_scale_to_length(proj, fwd, FastVecDot(fwd, dir));
    FastVecSub(dir, dir, proj);
    vec_scale_to_length(dir, dir, 1.0f);
    return limit * DEG(1) < math_fabs((PI / 2) - FastArcSin(FastVecDot(dir, up)));
}
