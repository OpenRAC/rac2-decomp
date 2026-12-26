#include "common.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/gameplay.h"
/* The default-profile sibling of hero_start_turn_sway_anim.c: this body's two quadword copies
   are a separate lq and sq, not the grouped copy that file's -frac2-qcopy emits. */
#include "structs/vector.h"

extern void level_draw_helper(void *dst, void *a, void *b);

typedef unsigned int Quad __attribute__((mode(TI), aligned(16)));

/* Builds the rotation by angle about axis, I + sin(angle) K + (1 - cos(angle)) K K
   with K the skew matrix of axis, and hands it to mat_get_euler_angles with this
   function's own copy of rotation. Both vectors are copied on entry, the way
   16-byte arguments passed by value arrive. */
/* Turns an object by an angle around an axis. */
/* rac1-decomp src/overlays/l03_kerwan/rotate_point_about_axis.c: axis_angle_rotation_to_euler() */
void mat_build_axis_angle_rotation(Quad *axis, Quad *point, float angle) {
    float axis_v[4] __attribute__((aligned(16)));
    float point_v[4] __attribute__((aligned(16)));
    float skew[4][4] __attribute__((aligned(16)));
    float skew_sq[4][4] __attribute__((aligned(16)));
    float sin_part[4][4] __attribute__((aligned(16)));
    float cos_part[4][4] __attribute__((aligned(16)));
    float rot[4][4] __attribute__((aligned(16)));
    float *point_p = point_v;
    *(Quad *)axis_v = *axis;
    *(Quad *)point_p = *point;
    skew[0][0] = 0.0f;
    skew[1][0] = -axis_v[2];
    skew[2][0] = axis_v[1];
    skew[3][0] = 0.0f;
    skew[0][1] = axis_v[2];
    skew[1][1] = 0.0f;
    skew[2][1] = -axis_v[0];
    skew[3][1] = 0.0f;
    skew[0][2] = -axis_v[1];
    skew[1][2] = axis_v[0];
    skew[2][2] = 0.0f;
    skew[3][2] = 0.0f;
    skew[0][3] = 0.0f;
    skew[1][3] = 0.0f;
    skew[2][3] = 0.0f;
    skew[3][3] = 0.0f;
    multiply_matrix(skew_sq, skew, skew);
    scale_matrix_rows(cos_part, skew_sq, 1.0f - FastCos(angle));
    scale_matrix_rows(sin_part, skew, FastSin(angle));
    level_draw_helper(sin_part, sin_part, cos_part);
    set_identity_matrix(cos_part);
    level_draw_helper(rot, sin_part, cos_part);
    mat_get_euler_angles(rot, point_p);
}
