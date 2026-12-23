#include "include_asm.h"
#include "names.h"
/* Cubic Hermite blend of p0, m0, m1, p1 at t (asserted to lie in [0, 1]). */
extern char g_str_hermite_assert_file[];
extern char g_str_hermite_assert_expr[];
extern void assert_fail_abort(char *, int, char *);
/* Returns the cubic Hermite blend at t of two end values and their tangents; asserts that t lies
   in [0, 1]. */
float math_eval_cubic_hermite(float t, float start_value, float start_tangent, float end_tangent, float end_value)
{
    float t2, t3;
    if (!(t >= 0.0f && t <= 1.0f))
        assert_fail_abort(g_str_hermite_assert_file, 0x24, g_str_hermite_assert_expr);
    t2 = t * t;
    t3 = t2 * t;
    start_value *= ((t3 + t3) - (t2 * 3.0f)) + 1.0f;
    start_tangent = start_tangent * ((t3 - (t2 + t2)) + t);
    end_tangent = end_tangent * (t3 - t2);
    end_value = end_value * ((t2 * 3.0f) - (t3 + t3));
    return ((start_value + start_tangent) + end_tangent) + end_value;
}
