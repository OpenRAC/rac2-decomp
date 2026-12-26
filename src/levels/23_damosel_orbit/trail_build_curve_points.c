#include "common.h"
#include "pvars/ribbon_trail.h"
#include "structs/moby.h"
#include "structs/vector.h"

/* func_L23_00425568 is a unit of its own: it needs the opt-in quadword-copy profile
   (-frac2-qcopy, #262), which gives retail's grouped `lq`/`sq` with register addresses. */

extern void FastVecSub(float *, float *, float *);

extern float FastVecLength(float *);

extern void math_l00_interpolate_cubic_vector(VecQuad *out, float *a, float *b, VecQuad *c, VecQuad *d, float t);

extern void math_compute_curve_control_point(u8 *obj, float *dst, VecQuad *src1, VecQuad *src2, float scale);

/* Blends the object's position toward its target: two control points, then five curve samples
   written to the state's table at +0x30 (the last sample is the target itself).
   Spelling: `out` is set once, before the loops (it is hoisted to $s4 either way, and fewer
   weighted references than the object pointer keep the two in retail's $s3/$s4); each control
   point is copied through a local of its own, so only the sample copies are grouped `lq`/`sq`
   pairs; and the sample is stored once after the if/else, which leaves the `b` slot empty. */
/* Builds the curved path a trail follows from the object to its target, stored as five
   points. */
void trail_build_curve_points(Moby *obj) {
    VecQuad loc[5];
    VecQuad va;
    VecQuad vb;
    VecQuad vc;
    VecQuad vd;
    VecQuad *out;
    VecQuad *p;
    RibbonTrailVars *vars;
    float spread;
    s32 i;
    s32 j;
    s32 next;

    i = 0;
    vars = obj->pvars;
    out = &loc[3];
    do {
        FastVecSub((float *)loc, vars->end_position, obj->position);
        next = i + 1;
        j = 0;
        p = (VecQuad *)((u8 *)vars + 0x30);
        spread = FastVecLength((float *)loc) * vars->curve_scale;
        vb = *(VecQuad *)obj->position;
        va = *((VecQuad *)vars->end_position);
        loc[4] = vb;
        loc[3] = va;
        math_compute_curve_control_point(obj, (float *)&loc[1], &loc[3], &loc[4], spread);
        vc = *(VecQuad *)obj->position;
        loc[3] = vc;
        vd = *((VecQuad *)vars->end_position);
        loc[4] = vd;
        math_compute_curve_control_point(obj, (float *)&loc[2], &loc[3], &loc[4], spread);
        do {
            float f = (float)j * 0.2f;

            if (j == 4) {
                *out = *((VecQuad *)vars->end_position);
            } else {
                math_l00_interpolate_cubic_vector(out, obj->position, vars->end_position, &loc[1], &loc[2], f);
            }
            *p = *out;
            j++;
            p++;
        } while (j < 5);
        i = next;
    } while (i <= 0);
}
