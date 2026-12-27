#include "common.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "game/math.h"
#include "vector_math.h"

/* Builds the object matrix and its inverse, brings the offset into the object frame and
   applies a step to the second vector whose sign follows the offset's first component. The
   step size is one of two resident floats. Every callee is a ref_ name: the retail keeps
   level-resident copies of the helpers. */
extern float g_side_step_distance_a __attribute__((sda));
extern float g_side_step_distance_b __attribute__((sda));

/* Computes a position a fixed distance to one side of the moby, on whichever side the given
   point lies. Class 3719 mobys use a different distance from the others. */
void mat_compute_side_step_offset(Moby *moby, float *point, float *side_position) {
    float local_point[4] __attribute__((aligned(16)));
    float matrix[16] __attribute__((aligned(16)));
    float inverse[16] __attribute__((aligned(16)));
    float side_distance;

    euler_to_matrix(matrix, moby->rot);
    matrix_from_basis_rows(inverse, matrix);
    FastVecSub(local_point, point, moby->position);
    vec_transform_by_object_or_given(moby, local_point, local_point, 0);
    if (moby->oclass == MOBY_CLASS_RISING) {
        side_distance = g_side_step_distance_a;
    } else {
        side_distance = g_side_step_distance_b;
    }
    if (local_point[0] < 0.0f) {
        side_distance = -side_distance;
    }
    vec_scale_to_length(side_position, matrix, side_distance);
    FastVecAdd(side_position, side_position, moby->position);
}
