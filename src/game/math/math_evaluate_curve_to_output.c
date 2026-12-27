#include "common.h"
#include "game/math.h"
/* Carried from rac3-decomp (src/frontbin/3AA9D8.c, func_003AACC0): the same instructions.
   Writes math_eval_cubic_hermite(t, 0, p[8], p[0xC], 1) to *out. */


typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
} MathEvaluateCurveToOutputCurve;

/* Evaluates a curve at time t using two values stored in the object and saves the result. */
void math_evaluate_curve_to_output(MathEvaluateCurveToOutputCurve *curve, f32 *out, f32 t) {
    *out = math_eval_cubic_hermite(t, 0.0f, curve->unk_08, curve->unk_0C, 1.0f);
}
