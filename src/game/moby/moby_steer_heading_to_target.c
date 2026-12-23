#include "include_asm.h"
#include "names.h"
/* func_00327848: func_00327848 with the turn state in the record (+0x34 flag, +0x38 slack). */
#include "common.h"

typedef int TI128 __attribute__((mode(TI)));

extern char g_camera_basis_matrix[];

extern float FastVecLength(void *);
extern void vec_scale_to_length(void *, void *, float);
extern void matrix_mul_vec3(void *, void *, char *);
extern float FastVecDot(void *, void *);
extern void FastVecScale(void *, void *, float);
extern void FastVecSub(void *, void *, void *);
extern void FastVecAdd(void *, void *, char *);
extern void FastVecCross(void *, void *, void *);
extern float math_fast_angle_helper(float);
extern float math_fast_sin_or_cos_b(float);
extern float math_fast_sin_or_cos_a(float);
extern void quaternion_to_rotation_basis(void *, void *);
extern void multiply_matrix3x3(void *, void *, void *);

/* Steers the object's heading toward the vector stored in its record: builds the aim vector, measures the angle to the current heading and turns the heading by a tenth of the remainder. */
void moby_steer_heading_to_target(char *moby)
{
    float heading[4] __attribute__((aligned(16)));
    float up_part[4] __attribute__((aligned(16)));
    float ahead_point[4] __attribute__((aligned(16)));
    float turn_axis[4] __attribute__((aligned(16)));
    float turn_quat[4] __attribute__((aligned(16)));
    float rotation[12] __attribute__((aligned(16)));
    char *pvars = *(char **)(moby + 0x68);
    char *up, *basis;
    float cosine;

    heading[0] = *(float *)(pvars + 0x10);
    heading[1] = *(float *)(pvars + 0x14);
    heading[2] = 0.0f;
    heading[3] = 0.0f;
    *(s32 *)(pvars + 0x34) = 0;
    *(float *)(pvars + 0x38) = *(float *)(pvars + 0x38) * 0.7f;
    if (FastVecLength(heading) != 0.0f) {
        up = moby + 0xE0;
        basis = moby + 0xC0;
        vec_scale_to_length(heading, heading, 1.0f);
        matrix_mul_vec3(heading, heading, g_camera_basis_matrix);
        cosine = FastVecDot(heading, up);
        FastVecScale(up_part, up, cosine);
        FastVecSub(heading, heading, up_part);
        vec_scale_to_length(heading, heading, 1.0f);
        vec_scale_to_length(ahead_point, heading, 10.0f);
        FastVecAdd(ahead_point, ahead_point, moby + 0x10);
        FastVecCross(turn_axis, basis, heading);
        if (FastVecLength(turn_axis) == 0.0f)
            qcopy(turn_axis, basis);
        cosine = FastVecDot(basis, heading);
        *(float *)(pvars + 0x38) = 1.0f - cosine;
        if (cosine > 0.75f)
            *(s32 *)(pvars + 0x34) = 1;
        cosine = 1.5707964f - math_fast_angle_helper(cosine);
        cosine = cosine * 0.1f;
        FastVecScale(turn_quat, turn_axis, math_fast_sin_or_cos_b(cosine));
        turn_quat[3] = math_fast_sin_or_cos_a(cosine);
        quaternion_to_rotation_basis(turn_quat, rotation);
        multiply_matrix3x3(basis, rotation, basis);
    }
}
