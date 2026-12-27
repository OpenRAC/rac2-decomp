#include "common.h"
#include "moby_classes.h"
#include "structs/moby.h"

/* Builds the object matrix and its inverse, brings the offset into the object frame and
   applies a step to the second vector whose sign follows the offset's first component. The
   step size is one of two resident floats. Every callee is a ref_ name: the retail keeps
   level-resident copies of the helpers. */
extern float g_side_step_distance_a __attribute__((sda));
extern float g_side_step_distance_b __attribute__((sda));
extern void ref_L03_003CA148_01(float *, char *);
extern void ref_L03_003CA148_02(float *, float *);
extern void ref_L03_003CA148_03(float *, float *, char *);
extern void ref_L03_003CA148_00(char *, float *, float *, int);
extern void ref_L03_003CA148_04(float *, float *, float);
extern void ref_L03_003CA148_05(float *, float *, char *);

/* Computes a position a fixed distance to one side of the moby, on whichever side the given
   point lies. Class 3719 mobys use a different distance from the others. */
void mat_compute_side_step_offset(Moby *moby, float *point, float *side_position) {
    float local_point[4] __attribute__((aligned(16)));
    float matrix[16] __attribute__((aligned(16)));
    float inverse[16] __attribute__((aligned(16)));
    float side_distance;

    ref_L03_003CA148_01(matrix, moby->rot);
    ref_L03_003CA148_02(inverse, matrix);
    ref_L03_003CA148_03(local_point, point, moby->position);
    ref_L03_003CA148_00(moby, local_point, local_point, 0);
    if (moby->oclass == MOBY_CLASS_RISING) {
        side_distance = g_side_step_distance_a;
    } else {
        side_distance = g_side_step_distance_b;
    }
    if (local_point[0] < 0.0f) {
        side_distance = -side_distance;
    }
    ref_L03_003CA148_04(side_position, matrix, side_distance);
    ref_L03_003CA148_05(side_position, side_position, moby->position);
}
